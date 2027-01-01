/*
 * strFile.c: the stream file, streamed from the disc or read from the host.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros, _waitDisk) is derived.
 */
#include "strFile.h"

#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/sifdev.h"
#include "sce/sifrpc.h"
#include "sce/stdio.h"
#include "sce/string.h"
#include "mpg.h"

/* newlib's function, not the macro its ctype.h puts over it */
int toupper(int c);

#define CD_SECTOR 2048

/* the streaming ring on the IOP: its sectors and its partitions */
#define RING_SECTORS 80
#define RING_PARTS 5
#define IOP_BUF_SIZE (RING_SECTORS * CD_SECTOR + 16)

int strFileInit(StrFile *file)
{
    file->isInit = 0;
    file->iopBuf = 0;
    return 1;
}

int strFileOpen(StrFile *file, char *filename)
{
    CdRMode mode;
    char path[256];
    char device[64];
    char *body;
    int i;
    int len;

    body = index(filename, ':');
    if (body) {
        strncpy(device, filename, body - filename);
        device[body - filename] = 0;
        body++;
        if (strcmp(device, "cdrom0") == 0) {
            len = strlen(body);
            file->isOnCD = 1;
            for (i = 0; i < len; i++) {
                if (body[i] == '/') {
                    body[i] = '\\';
                }
                body[i] = toupper(body[i]);
            }
            sprintf(path, "%s%s", body, index(filename, ';') ? "" : ";1");
        } else {
            file->isOnCD = 0;
            sprintf(path, "%s:%s", device, body);
        }
    } else {
        strcpy(device, "host0");
        file->isOnCD = 0;
        sprintf(path, "%s:%s", device, filename);
    }

    if (file->isOnCD) {
        if (!file->isInit) {
            sceCdDiskReady(0);
            file->iopBuf = sceSifAllocSysMemory(0, IOP_BUF_SIZE, 0);
            if (!file->iopBuf) {
                return 0;
            }
            sceCdStInit(RING_SECTORS, RING_PARTS, (void *)((file->iopBuf + 15) & ~15));
            file->isInit = 1;
        }
        if (!sceCdSearchFile(&file->fp, path)) {
            return 0;
        }
        file->size = file->fp.size;
        file->lsn = file->fp.lsn;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = SCECdSecS2048;
        sceCdStStart(file->fp.lsn, &mode);
    } else {
        if (!file->isInit) {
            file->iopBuf = sceSifAllocSysMemory(0, IOP_BUF_SIZE, 0);
            if (!file->iopBuf) {
                return 0;
            }
            file->isInit = 1;
        }
        file->fd = sceOpen(path, 1);
        if (file->fd < 0) {
            return 0;
        }
        file->size = sceLseek(file->fd, 0, 2);
        if (file->size < 0) {
            sceClose(file->fd);
            return 0;
        }
        if (sceLseek(file->fd, 0, 0) < 0) {
            sceClose(file->fd);
            return 0;
        }
    }
    return 1;
}

int strFileClose(StrFile *file)
{
    if (file->isOnCD) {
        sceCdStStop();
    } else {
        sceClose(file->fd);
    }
    if (file->iopBuf) {
        sceSifFreeIopHeap(file->iopBuf);
        file->iopBuf = 0;
    }
    return 1;
}

/* keep the screen and the caller going until the drive has a disc again */
static void _waitDisk(StrFile *file)
{
    unsigned int cnt = 0;

    do {
        if (file->waitFunc && cnt >= 15) {
            file->waitFunc(g_mpg_vblankCount >> 1);
        }
        cnt++;
        while (sceGsSyncV(0)) {}
        if (!g_mpg_oddeven) {
            mpg_ChangeDrawEnv(g_mpg_vblankCount >> 1);
        }
    } while (sceCdDiskReady(1) == SCECdNotReady);
    while (!sceCdStSeekF(file->lsn)) {}
}

int strFileRead(StrFile *file, void *buff, int size)
{
    int count;
    int sectors;
    int err;
    int traychk;
    CdRMode mode;

    if (file->isOnCD) {
        sectors = size >> 11;
        do {
            count = sceCdStRead(sectors, buff, 1, &err);
            if (err) {
                switch (err) {
                case SCECdErIPI:
                    err = 0;
                    count = 0;
                    break;
                case SCECdErTRMOPN:
                    _waitDisk(file);
                    break;
                case SCECdErREADCF:
                case SCECdErREADCFR:
                    traychk = 0;
                    sceCdTrayReq(SCECdTrayCheck, &traychk);
                    if (traychk) {
                        _waitDisk(file);
                    }
                    break;
                default:
                    if (err == SCECdErABRT) {
                        while (!sceCdStStop()) {}
                        mode.trycount = 0;
                        mode.spindlctrl = 0;
                        mode.datapattern = SCECdSecS2048;
                        while (!sceCdStStart(file->lsn, &mode)) {}
                    } else {
                        sceCdDiskReady(1);
                        while (!sceCdStSeekF(file->lsn)) {}
                    }
                    break;
                }
            }
        } while (err);
        file->lsn += count;
        count <<= 11;
    } else {
        count = sceRead(file->fd, buff, size);
    }
    return count;
}
