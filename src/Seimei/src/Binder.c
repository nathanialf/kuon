#include "Binder.h"
#include "Cdvd.h"
#include "File.h"
#include "Memory.h"
#include "String.h"
#include "sce/eekernel.h"
#include "sce/libcdvd.h"
#include "sce/string.h"

#define ALLBIND_MAX 3200 /* derived name */

/* An entry of the bind file that holds all the files. */
typedef struct {
    unsigned short fileID;   /* 0 */
    unsigned short groupID;  /* 2 */
    unsigned int dataoffset; /* 4 */
    unsigned int filesize;   /* 8 */
    unsigned int nameoffset; /* 12 */
} ALLBINDOFFSET;             /* derived name */

typedef struct {
    char filename[128]; /* 0 */
    unsigned int lsn;   /* 128 */
    unsigned int size;  /* 132 */
    unsigned int hash;  /* 136 */
} ALLBINDINFO;          /* derived name */

static unsigned int AllBindDataNum;
static CDVDREAD CdvdAllBind __attribute__((aligned(128)));
static CDVDREAD *lpCdvd = &CdvdAllBind;
static ALLBINDINFO AllBindInfo[ALLBIND_MAX];

static unsigned int CalcHash(char *fname);

void ReadBinderFile(char *filename, void **lplpBuf, int dataindex, int filetype)
{
    FileRead(filename, -1, (unsigned char **)lplpBuf, 0, dataindex, filetype, 0);
}

void RemapBinderFile(void *lpBuf)
{
    unsigned int i;
    BINDHEAD *lpBindHead;
    BINDOFFSET *lpOffset;

    if (lpBuf == NULL) {
        return;
    }

    lpBindHead = lpBuf;
    lpOffset = (BINDOFFSET *)(lpBindHead + 1);
    for (i = 0; i < lpBindHead->filenum; i++, lpOffset++) {
        lpOffset->dataoffset += (unsigned int)lpBindHead;
        lpOffset->nameoffset += (unsigned int)lpBindHead;
    }
}

unsigned int GetBindOffsetByIndex(BINDHEAD *lpBindHead, unsigned short Index)
{
    unsigned int i;
    BINDOFFSET *lpOffset;

    if (lpBindHead == NULL) {
        return 0;
    }

    lpOffset = (BINDOFFSET *)(lpBindHead + 1);
    for (i = 0; i < lpBindHead->filenum; i++, lpOffset++) {
        if (lpOffset->fileID == Index) {
            return lpOffset->dataoffset;
        }
    }
    return 0;
}

unsigned int GetBindOffsetByName(BINDHEAD *lpBindHead, char *fname)
{
    unsigned int i;
    BINDOFFSET *lpOffset;

    if (lpBindHead == NULL) {
        return 0;
    }

    lpOffset = (BINDOFFSET *)(lpBindHead + 1);
    for (i = 0; i < lpBindHead->filenum; i++, lpOffset++) {
        if (strcmp((char *)lpOffset->nameoffset, fname) == 0) {
            return lpOffset->dataoffset;
        }
    }
    return 0;
}

unsigned int GetBindNum(BINDHEAD *lpBindHead)
{
    return lpBindHead->filenum;
}

void SetAllBindInfo(void)
{
    int i;
    BINDHEAD *lpBindHead;
    ALLBINDOFFSET *lpOffset;
    ALLBINDINFO *lpAllBindInfo = AllBindInfo;
    CdRMode CdRMode = {0, 1, 0, 0};

    MakeCdvdReadPath(lpCdvd->fname, (char *)GetRootPath(), "All.bnd");
    MakeCdvdSearchPath(lpCdvd->sname, "All.bnd");

    StringCorrectPath4Disc(lpCdvd->fname, 1);
    StringCorrectPath4Disc(lpCdvd->sname, 1);

    lpCdvd->size = 98304;
    lpCdvd->sector = CDVD_SECTOR(lpCdvd->size);

    lpCdvd->lpDmyData = MemAllocAlign(lpCdvd->sector << 11, 2048);
    if (lpCdvd->lpDmyData == NULL) {
        while (1) {}
    }

    while (sceCdSearchFile(&lpCdvd->cdlfile, lpCdvd->sname) == 0) {}
    FlushCache(0);

    while (sceCdRead(lpCdvd->cdlfile.lsn, lpCdvd->sector, lpCdvd->lpDmyData, &CdRMode) == 0) {}
    sceCdSync(0);

    memset(AllBindInfo, 0, sizeof(AllBindInfo));

    lpBindHead = (BINDHEAD *)lpCdvd->lpDmyData;
    lpOffset = (ALLBINDOFFSET *)(lpBindHead + 1);
    if (lpBindHead->filenum > ALLBIND_MAX) {
        while (1) {}
    }

    AllBindDataNum = lpBindHead->filenum;
    for (i = 0; i < lpBindHead->filenum; i++, lpOffset++, lpAllBindInfo++) {
        /* Of the bind file's own names, the place on the disc, the size and the hash are kept. */
        lpOffset->nameoffset += (unsigned int)lpBindHead;
        strcpy(lpAllBindInfo->filename, (char *)lpOffset->nameoffset);
        lpAllBindInfo->lsn = (lpOffset->dataoffset >> 11) + lpCdvd->cdlfile.lsn;
        lpAllBindInfo->size = lpOffset->filesize;
        lpAllBindInfo->hash = CalcHash(lpAllBindInfo->filename);
    }

    MemFree(lpCdvd->lpDmyData);
}

void GetAllBindInfo(char *fname, unsigned int *lsn, unsigned int *size)
{
    int i;
    unsigned int hash;

    hash = CalcHash(fname);
    *lsn = 0;
    *size = 0;
    for (i = 0; i < AllBindDataNum; i++) {
        if (hash == AllBindInfo[i].hash) {
            *lsn = AllBindInfo[i].lsn;
            *size = AllBindInfo[i].size;
            return;
        }
    }
}

/* Never emitted: expanded in SetAllBindInfo and GetAllBindInfo.  Derived name. */
static unsigned int CalcHash(char *fname)
{
    unsigned int hash = 0;
    unsigned int i = 0;
    int prime0[32] = {
#include "Binder/SetAllBindInfo.prime0.inc"
    };
    int prime1[32] = {
#include "Binder/SetAllBindInfo.prime1.inc"
    };

    while (*fname) {
        i++;
        if (i >= 32) {
            while (1) {}
        }
        hash += *fname * (prime1[i] * prime0[i]);
        fname++;
    }
    return hash;
}
