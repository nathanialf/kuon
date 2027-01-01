/*
 * Binder.h (header name derived: the image names only Binder.c)
 *
 * Bind files: several files in one, with a table of their numbers and names.
 */
#ifndef SEIMEI_BINDER_H
#define SEIMEI_BINDER_H

#include "FileType.h"

typedef struct {
    unsigned short fileID;   /* 0 */
    unsigned short groupID;  /* 2 */
    unsigned int dataoffset; /* 4 */
    unsigned int nameoffset; /* 8 */
} BINDOFFSET;                /* derived name */

typedef struct {
    char appname[4];       /* 0 */
    unsigned int version;  /* 4 */
    unsigned int filesize; /* 8 */
    unsigned int filenum;  /* 12 */
} BINDHEAD;                /* derived name */

void ReadBinderFile(char *filename, void **lplpBuf, int dataindex, int filetype);
void RemapBinderFile(void *lpBuf);
unsigned int GetBindOffsetByIndex(BINDHEAD *lpBindHead, unsigned short Index);
unsigned int GetBindOffsetByName(BINDHEAD *lpBindHead, char *fname);
unsigned int GetBindNum(BINDHEAD *lpBindHead);
void SetAllBindInfo(void);
void GetAllBindInfo(char *fname, unsigned int *lsn, unsigned int *size);

#endif /* SEIMEI_BINDER_H */
