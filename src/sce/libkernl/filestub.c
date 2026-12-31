/* libkernl.a(filestub.o), first part: the descriptors, the locks and the
 * reply interrupt */
#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <string.h>
#include <libkernl_internal.h>
#include <filestub_internal.h>

/* the async requests: the semaphores _sceFs_Rcv_Intr matches a reply against,
   -1 for a free slot, read and written under _fs_fsq_semid.  The interrupt
   writes it, so every access is volatile. */
volatile int _sceFs_q[32] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

/* which of the two reply buffers the IOP filled last */
int ee_retbuf_sel = 0;

int _fs_init = 0;

/* whether the IOP module uses both reply buffers */
int _fs_rcv_bufdbl = 0;

int _fs_semid = -1;

int _fs_iob_semid = -1;

int _fs_fsq_semid = -1;

void _sceFsIobSemaMK(void)
{
    struct SemaParam args;
    if (_fs_iob_semid == -1) {
        args.option = 0;
        args.initCount = 1;
        args.maxCount = 1;
        _fs_iob_semid = CreateSema(&args);
        _fs_fsq_semid = CreateSema(&args);
    }
}

void *new_iob(void)
{
    SceIob *p;
    SceIob *end;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    p = _iob;
    end = p + 32;
    while (p < end) {
        if (p->inuse == 0) {
            p->inuse = 0x10000000;
            SignalSema(_fs_iob_semid);
            return p;
        }
        p++;
    }
    SignalSema(_fs_iob_semid);
    return 0;
}

void *get_iob(unsigned int i)
{
    SceIob *p;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    if (i < 32) {
        goto ok;
    }
    SignalSema(_fs_iob_semid);
    return 0;
ok:
    p = &_iob[i];
    SignalSema(_fs_iob_semid);
    return p;
}

/* the FS reply packet the IOP leaves in _rcv_data_cmd; the handler reads it
   through the uncached accelerated window, so every record copy below is a
   byte-array assignment and gcc expands each one inline with the unaligned
   pairs the window forces. */
/* the readdir reply record and the 0x40-byte stat record */
typedef struct { /* field names derived */
    char v[0x144];
} SceFsDirent; /* derived name */

typedef struct { /* field names derived */
    char v[0x40];
} SceFsStatRec; /* derived name */

/* The SIF command handler for the FS reply.  Each reply word is its own
   local (the header's request id, command, buffer and size, then a
   command's destination and length), filled by a four-byte record copy
   through the uncached window. */
void _sceFs_Rcv_Intr(void *pkt, void *arg)
{
    int id;
    int cmd;
    int buf;
    int size;
    int addr;
    int len;
    char *rcv;
    int *q;
    char *dst;
    char *udst;
    int i;
    int k;

    ee_retbuf_sel = _fs_rcv_bufdbl != 0 ? ((SifCmdHeader *)pkt)->opt : 0;
    rcv = (char *)((int)&_rcv_data_cmd[ee_retbuf_sel] | 0x20000000);
    *(SceFsVersion *)&id = *(SceFsVersion *)(rcv + 0x0);
    *(SceFsVersion *)&cmd = *(SceFsVersion *)(rcv + 0x4);
    *(SceFsVersion *)&buf = *(SceFsVersion *)(rcv + 0x8);
    *(SceFsVersion *)&size = *(SceFsVersion *)(rcv + 0xC);
    if (id >= 0) {
        memcpy((void *)buf, rcv + 0x10, size);
    }
    switch (cmd) {
    case 2:
        q = (int *)(rcv + 0x14);
        if (q[0] > 0) {
            dst = (char *)q[2];
            udst = (char *)((int)dst | 0x20000000);

            for (i = 0; i < q[0]; i++) {
                char *src = (char *)q + 0x10;

                dst[i] = udst[i] = src[i];
            }
        }
        if (q[1] > 0) {
            dst = (char *)q[3];
            udst = (char *)((int)dst | 0x20000000);

            for (i = 0; i < q[1]; i++) {
                char *src = (char *)q + 0x50;

                dst[i] = udst[i] = src[i];
            }
        }
        break;
    case 11:
        if (*(int *)buf > 0) {
            *(SceFsVersion *)&addr = *(SceFsVersion *)(rcv + 0x14);
            *(SceFsDirent *)addr = *(SceFsDirent *)(rcv + 0x18);
        }
        break;
    case 12:
        *(SceFsVersion *)&addr = *(SceFsVersion *)(rcv + 0x14);
        *(SceFsStatRec *)addr = *(SceFsStatRec *)(rcv + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        *(SceFsVersion *)&addr = *(SceFsVersion *)(rcv + 0x14);
        *(SceFsVersion *)&len = *(SceFsVersion *)(rcv + 0x18);
        k = len;
        if (1024 < (unsigned int)k) {
            len = 1024;
            k = 1024;
        }
        memcpy((void *)addr, rcv + 0x1C, k);
        break;
    }
    if (id < 0) {
        id = -id;
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == id) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(id);
    }
}

void _sceFsSemInit(void)
{
    struct SemaParam self;
    if (_fs_semid == -1) {
        self.initCount = 1;
        self.maxCount = 1;
        self.option = 0;
        _fs_semid = CreateSema(&self);
    }
}

int _sceFsWaitS(int arg)
{
    _sceFsSemInit();
    WaitSema(_fs_semid);
    return 0;
}

void _sceFsSigSema(void)
{
    SignalSema(_fs_semid);
}
