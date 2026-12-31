/*
 * src/fslib/fsmpg/strFile.h
 *
 * The stream file, on the disc or on the host.  The type and field names are
 * derived.
 */

#ifndef STRFILE_H
#define STRFILE_H

#include "sce/libcdvd.h"

typedef struct StrFile {
    int isOnCD;                /* 0x00 */
    int size;                  /* 0x04 */
    sceCdlFILE fp;             /* 0x08 */
    unsigned int lsn;          /* 0x2C, the next sector to read */
    int iopBuf;                /* 0x30 */
    int fd;                    /* 0x34 */
    int isInit;                /* 0x38 */
    void (*waitFunc)(int cnt); /* 0x3C, called while the tray is open */
} StrFile;

int strFileInit(StrFile *file);
int strFileOpen(StrFile *file, char *filename);
int strFileClose(StrFile *file);
int strFileRead(StrFile *file, void *buff, int size);

#endif /* STRFILE_H */
