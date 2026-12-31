/*
 * Cdvd.h (header name derived: the image names only Cdvd.c)
 *
 * Reading of files from the disc, at once or queued.
 */
#ifndef SEIMEI_CDVD_H
#define SEIMEI_CDVD_H

#include "sce/libcdvd.h"

typedef struct {
    sceCdlFILE cdlfile;       /* 0 */
    char fname[128];          /* 36 */
    char sname[128];          /* 164 */
    int state;                /* 292 */
    int fileType;             /* 296 */
    int index;                /* 300 */
    int fhd;                  /* 304 */
    int size;                 /* 308 */
    int sector;               /* 312 */
    unsigned int align;       /* 316 */
    unsigned char retry;      /* 320 */
    unsigned char unused[3];  /* 321 */
    unsigned char **lplpAddr; /* 324 */
    unsigned char *lpDmyData; /* 328 */
} CDVDREAD;                   /* derived name */

/* The sectors that hold size bytes. */
#define CDVD_SECTOR(size) (((size) + 2047) / 2048) /* derived name */

void InitCdvdRead(void);
void MakeCdvdReadPath(char *full, char *root, char *fname);
void MakeCdvdSearchPath(char *full, char *fname);
int CdvdRead(char *filename, int size, unsigned char **lpBuf, unsigned char bSynch, int index,
             int filetype, unsigned int align);
unsigned int CdvdAsyncProc(int bDraw);
void CdvdBackReadProc(void);
int CdvdCheckAsyncBusy(void);

/* Of the multi-file stream driver, declared here until its header declares them. */
void fsmfstrm_SetReadStart(int StmIndex, int bStart);
int fsmfstrm_AttachSector(int StmIndex, unsigned int lsn, int Size, int Mode);
void fsmfstrm_AllocStreamBuffer(int StmIndex, void *lpBuf, int Size, int Num);
int fsmfstrm_DmaReadSyncBlock(int StmIndex, int bBlock);

/* Of Sound/Snd.c: Snd.h and File.h declare SND_LoadSecFromFileInMemory differently. */
void SND_ReleaseBunk(void);

#endif /* SEIMEI_CDVD_H */
