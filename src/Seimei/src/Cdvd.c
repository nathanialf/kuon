#include "Cdvd.h"
#include "Binder.h"
#include "Draw.h"
#include "File.h"
#include "Font.h"
#include "Memory.h"
#include "SndSq.h"
#include "String.h"
#include "fslibsdsynth.h"
#include "libaio.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/stdio.h"
#include "sce/string.h"

#define CDVDREAD_MAX 256 /* derived name */

/* The state of a queued read.  Derived names. */
#define CDVD_STATE_NONE 0
#define CDVD_STATE_BIND 1
#define CDVD_STATE_SEARCH 2
#define CDVD_STATE_SEARCHWAIT 3
#define CDVD_STATE_READ 4
#define CDVD_STATE_READWAIT 5
#define CDVD_STATE_SOUNDWAIT 6

/* Files of the types below it are read into a block of their own. */
#define FILETYPE_FIXBUF 128 /* derived name */

static CDVDREAD CdvdReadSt[CDVDREAD_MAX] __attribute__((aligned(128)));
static CDVDREAD *lpSetCdvd = CdvdReadSt;
static CDVDREAD *lpLastCdvd = CdvdReadSt;
static CDVDREAD *lpCdvdRead = CdvdReadSt;

void InitCdvdRead(void)
{
    memset(CdvdReadSt, 0, sizeof(CdvdReadSt));

    lpSetCdvd = CdvdReadSt;
    lpLastCdvd = CdvdReadSt;
    lpCdvdRead = CdvdReadSt;

    AioInit(20);
}

void MakeCdvdReadPath(char *full, char *root, char *fname)
{
    sprintf(full, "%s%s;1", root, fname);
}

void MakeCdvdSearchPath(char *full, char *fname)
{
    sprintf(full, "\\%s;1", fname);
}

int CdvdRead(char *filename, int size, unsigned char **lpBuf, unsigned char bSynch, int index,
             int filetype, unsigned int align)
{
    char TmpStr[128];

    if (lpSetCdvd->state != CDVD_STATE_NONE) {
        return -1;
    }

    strcpy(TmpStr, filename);
    StringCorrectPath4Disc(TmpStr, 0);
    strcpy(lpSetCdvd->fname, SearchFileName(TmpStr));

    lpSetCdvd->lplpAddr = lpBuf;
    lpSetCdvd->size = size;
    lpSetCdvd->index = index;
    lpSetCdvd->fileType = filetype;
    lpSetCdvd->align = align;
    lpSetCdvd->retry = 0;
    lpSetCdvd->lpDmyData = NULL;
    if (lpSetCdvd->fileType < FILETYPE_FIXBUF) {
        *lpSetCdvd->lplpAddr = NULL;
    }
    if (lpSetCdvd->align == 0) {
        lpSetCdvd->align = 16;
    }

    if (bSynch) {
        GetAllBindInfo(lpSetCdvd->fname, &lpSetCdvd->cdlfile.lsn, &lpSetCdvd->cdlfile.size);
        if (lpSetCdvd->cdlfile.size == 0) {
            return 0;
        }

        if (lpSetCdvd->size <= 0) {
            lpSetCdvd->size = lpSetCdvd->cdlfile.size;
        }
        lpSetCdvd->sector = CDVD_SECTOR(lpSetCdvd->size);

        if (lpSetCdvd->fileType < FILETYPE_FIXBUF) {
            *lpSetCdvd->lplpAddr = MemAllocAlign(lpSetCdvd->sector << 11, 64);
        }

        fsmfstrm_SetReadStart(0, 0);
        if (!fsmfstrm_AttachSector(0, lpSetCdvd->cdlfile.lsn, lpSetCdvd->size, 48)) {
            MemFree(*lpSetCdvd->lplpAddr);
            return 0;
        }
        fsmfstrm_AllocStreamBuffer(0, *lpSetCdvd->lplpAddr, lpSetCdvd->sector << 11, 1);

        fsmfstrm_SetReadStart(0, 1);
        fsmfstrm_DmaReadSyncBlock(0, 1);

        FlushCache(0);
        return lpSetCdvd->size;
    }

    lpSetCdvd->state = CDVD_STATE_BIND;
    lpLastCdvd = lpSetCdvd;
    if (lpSetCdvd < &CdvdReadSt[CDVDREAD_MAX - 1])
        lpSetCdvd++;
    else
        lpSetCdvd = CdvdReadSt;
    return 1;
}

static unsigned int CdvdAsync(void);

unsigned int CdvdAsyncProc(int bDraw)
{
    GlobalLoadTimer = 0;

    while (1) {
        if (lpLastCdvd->state == CDVD_STATE_NONE)
            break;

        if (bDraw) {
            FontDrawBegin(1);
            FontPrintXY(350.0f, 430.0f, "Now Loading...[%d]\n", GlobalLoadTimer++);
            FontDrawEnd();

            while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}
            DrawSynch();
            FlushCache(0);
        }
        CdvdAsync();
    }
    return 0;
}

void CdvdBackReadProc(void)
{
    CdvdAsync();
}

static unsigned int CdvdAsync(void)
{
    int aiocmd = 0;
    int aiores = 0;

    if (lpCdvdRead == lpSetCdvd) {
        return 0;
    }

    switch (lpCdvdRead->state) {
    case CDVD_STATE_BIND:
        if (lpCdvdRead->size <= 0) {
            GetAllBindInfo(lpCdvdRead->fname, &lpCdvdRead->cdlfile.lsn, &lpCdvdRead->cdlfile.size);
            if (lpCdvdRead->cdlfile.size == 0)
                break;
            lpCdvdRead->size = lpCdvdRead->cdlfile.size;
            lpCdvdRead->sector = CDVD_SECTOR(lpCdvdRead->size);
            lpCdvdRead->state = CDVD_STATE_READ;
        } else {
            lpCdvdRead->sector = CDVD_SECTOR(lpCdvdRead->size);
            lpCdvdRead->state = CDVD_STATE_READ;
        }
        return 1;
    case CDVD_STATE_SEARCH:
        if (AioCdSearchFile(lpCdvdRead->sname, &lpCdvdRead->cdlfile)) {
            break;
        }
        lpCdvdRead->state = CDVD_STATE_SEARCHWAIT;
        return 0;
    case CDVD_STATE_SEARCHWAIT:
        if (AioCmdSync(1, &aiocmd, &aiores)) {
            if (aiores < 0) {
                break;
            }
            lpCdvdRead->size = lpCdvdRead->cdlfile.size;
            lpCdvdRead->sector = CDVD_SECTOR(lpCdvdRead->size);
            lpCdvdRead->state = CDVD_STATE_READ;
            return 1;
        }
        return 0;
    case CDVD_STATE_READ:
        if (lpCdvdRead->fileType < FILETYPE_FIXBUF) {
            *lpCdvdRead->lplpAddr = MemAllocAlign(lpCdvdRead->sector << 11, 64);
        }

        fsmfstrm_SetReadStart(0, 0);
        if (!fsmfstrm_AttachSector(0, lpCdvdRead->cdlfile.lsn, lpCdvdRead->size, 48)) {
            MemFree(*lpCdvdRead->lplpAddr);
            break;
        }
        fsmfstrm_AllocStreamBuffer(0, *lpCdvdRead->lplpAddr, lpCdvdRead->sector << 11, 1);
        fsmfstrm_SetReadStart(0, 1);
        lpCdvdRead->state = CDVD_STATE_READWAIT;
        return 0;
    case CDVD_STATE_READWAIT:
        if (!fsmfstrm_DmaReadSyncBlock(0, 0)) {
            AfterFileReadFunc(*lpCdvdRead->lplpAddr, lpCdvdRead->index, lpCdvdRead->fileType,
                              lpCdvdRead->size);
            if (SND_SqPrepareStatus() == 1 ||
                fssdsynthTransBankStatus() == FSSD_SYNTH_TRANSBANK_EXECUTE) {
                lpCdvdRead->state = CDVD_STATE_SOUNDWAIT;
                return 0;
            }
            lpCdvdRead->state = CDVD_STATE_NONE;
            if (lpCdvdRead < &CdvdReadSt[CDVDREAD_MAX - 1])
                lpCdvdRead++;
            else
                lpCdvdRead = CdvdReadSt;
            FlushCache(0);
        }
        return 0;
    case CDVD_STATE_SOUNDWAIT:
        if (!SND_SqPrepareStatus() && fssdsynthTransBankStatus() != FSSD_SYNTH_TRANSBANK_EXECUTE) {
            lpCdvdRead->state = CDVD_STATE_NONE;
            if (lpCdvdRead < &CdvdReadSt[CDVDREAD_MAX - 1])
                lpCdvdRead++;
            else
                lpCdvdRead = CdvdReadSt;
            FlushCache(0);
            SND_ReleaseBunk();
        }
        return 0;
    }

    lpCdvdRead->state = CDVD_STATE_NONE;
    if (lpCdvdRead < &CdvdReadSt[CDVDREAD_MAX - 1])
        lpCdvdRead++;
    else
        lpCdvdRead = CdvdReadSt;
    return 0;
}

int CdvdCheckAsyncBusy(void)
{
    return lpLastCdvd->state != CDVD_STATE_NONE;
}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. That one stood
 * after CdvdAsync is read from the pool of literals: "\\%s;1", which only MakeCdvdSearchPath uses,
 * is numbered before the strings of CdvdAsync, so a later function had MakeCdvdSearchPath expanded
 * in it. The path goes to sname, which CdvdAsync searches for in a state that nothing left in the
 * image sets. The debug information has a second char[128] without a user: a copy of the name, as in
 * CdvdRead. Its other text is not known.
 */
static void SetCdvdSearchPath(char *filename) /* derived name */
{
    char TmpStr[128];

    strcpy(TmpStr, filename);
    StringCorrectPath4Disc(TmpStr, 0);
    MakeCdvdSearchPath(lpSetCdvd->sname, TmpStr);

    lpSetCdvd->state = CDVD_STATE_SEARCH;
}
