/* libcdvd.a(cdvd047): the stream entry points and the IOP stream helper. */
#include <eekernel.h>
#include <sifrpc.h>
#include <libcdvd.h>
#include <libcdvd_internal.h>

/* The member's own .data word: set by sceCdStStart and sceCdStResume, cleared
 * by sceCdStInit, sceCdStStop and sceCdStPause, and tested by sceCdStRead
 * (explicit zero initialiser, so it stays in .data). */
static int stm_status = 0;

/* The member's own .bss: the mode record every call but sceCdStStart passes. */
static CdRMode dum_mode;

int sceCdStInit(int bufmax, int bankmax, void *buf)
{
    stm_status = 0;
    return sceCdStream(bufmax, bankmax, buf, 5, &dum_mode);
}

int sceCdStStart(int lsn, CdRMode *mode)
{
    stm_status = 1;
    return sceCdStream(lsn, 0, 0, 1, mode);
}

int sceCdStSeekF(int lsn)
{
    return sceCdStream(lsn, 0, 0, 9, &dum_mode);
}

int sceCdStSeek(int lsn)
{
    return sceCdStream(lsn, 0, 0, 4, &dum_mode);
}

int sceCdStStop(void)
{
    stm_status = 0;
    return sceCdStream(0, 0, 0, 3, &dum_mode);
}

int sceCdStRead(int sectors, void *buf, int mode, int *err)
{
    int got;
    unsigned int r;
    unsigned int n;
    int e;
    int rerr;

    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStRead call read size= %d mode= %d\n", sectors);
    }
    if (stm_status == 0) {
        return 0;
    }
    rerr = 0;
    got = 0;
    sceSifWriteBackDCache(buf, sectors << 11);
    if (mode != 0) {
        do {
            r = sceCdStream(0, sectors - got, (char *)buf + (got << 11), 2, &dum_mode);
            n = r & 0xFFFF;
            e = r >> 16;
            got += n;
            if (e != 0) {
                rerr = e;
                if (SCE_CD_debug > 0) {
                    scePrintf(
                        "sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n",
                        got, n, sectors, e);
                }
            } else if (n == 0) {
                DelayThread(600);
            }
        } while (got != sectors && (e == 0 || n != 0));
        if (SCE_CD_debug > 0) {
            scePrintf("sceCdStRead BLK Read Ended\n");
        }
        *err = rerr;
    } else {
        r = sceCdStream(0, sectors, buf, 2, &dum_mode);
        e = r >> 16;
        got = r & 0xFFFF;
        *err = e;
    }
    return got;
}

int sceCdStPause(void)
{
    stm_status = 0;
    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStPause call\n");
    }
    return sceCdStream(0, 0, 0, 7, &dum_mode);
}

int sceCdStResume(void)
{
    stm_status = 1;
    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStResume call\n");
    }
    return sceCdStream(0, 0, 0, 8, &dum_mode);
}

int sceCdStStat(void)
{
    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStStat call\n");
    }
    return sceCdStream(0, 0, 0, 6, &dum_mode);
}

typedef struct { /* field names derived */
    int lsn;     /* 0x0, the sector, or the buffer size for the init command */
    int sectors; /* 0x4, the count, or the bank count for the init command */
    void *buf;   /* 0x8 */
    int cmd;     /* 0xC */
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} CdStreamCmd; /* derived name */

int sceCdStream(int lsn, int sectors, void *buf, int cmd, CdRMode *mode)
{
    CdStreamCmd *sd = (CdStreamCmd *)_sceCd_ncmdsdata;
    int *p;
    int v;

    if (_sceCd_ncmd_prechk(15) == 0) {
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("call cdreadstm call\n");
    }
    sd->lsn = lsn;
    sd->sectors = sectors;
    sd->buf = buf;
    sd->cmd = cmd;
    if (mode != 0) {
        sd->trycount = mode->trycount;
        sd->spindlctrl = mode->spindlctrl;
        sd->datapattern = mode->datapattern;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("call cdreadstm cmd\n");
    }
    sceSifWriteBackDCache(sd, 20);
    p = _sceCd_ncmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 9, 0, sd, 20, p, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("cdread end\n");
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return v;
}
