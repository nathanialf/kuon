/*
 * sbuf.c: the ring buffers the streams are read into, one block in flight each.
 * The image has no debug record of this file: its name, its types, their members and its macros are derived.
 */
#include "sbuf.h"
#include "sce/eekernel.h"

typedef struct {
    short sFree;
    short sFreeNum;
    short sUsed;
    short sUsedNum;
    unsigned int bInit : 1;
} STRMBUFFMNG __attribute__((aligned(16)));

static STRMBUFFINFO s_StrmBuffInfo[SBUF_MAX];
static int s_SemaID[SBUF_MAX];
static STRMBUFFMNG s_StrmBuffMng = {0, SBUF_MAX, -1, 0, 0};

static STRMBUFFINFO *_sbuf_GetStrmBufInfo(void)
{
    STRMBUFFINFO *pInfo;
    int iIndex;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (s_StrmBuffMng.sFreeNum == 0) {
        return 0;
    }
    iIndex = s_StrmBuffMng.sFree;
    pInfo = &s_StrmBuffInfo[iIndex];
    s_StrmBuffMng.sFree = pInfo->sNext;
    if (s_StrmBuffMng.sFree != -1) {
        s_StrmBuffInfo[s_StrmBuffMng.sFree].sPrev = pInfo->sPrev;
    }
    s_StrmBuffMng.sFreeNum--;
    if (s_StrmBuffMng.sUsed != -1) {
        s_StrmBuffInfo[s_StrmBuffMng.sUsed].sPrev = iIndex;
    }
    pInfo->sNext = s_StrmBuffMng.sUsed;
    s_StrmBuffMng.sUsed = iIndex;
    s_StrmBuffMng.sUsedNum++;
    return pInfo;
}

static void _sbuf_ReleaseStrmBufInfo(STRMBUFFINFO *pInfo)
{
    if (!s_StrmBuffMng.bInit) {
        return;
    }
    if (pInfo == 0) {
        return;
    }
    if (pInfo->sPrev != -1) {
        s_StrmBuffInfo[pInfo->sPrev].sNext = pInfo->sNext;
    }
    if (pInfo->sNext != -1) {
        s_StrmBuffInfo[pInfo->sNext].sPrev = pInfo->sPrev;
    }
    if (pInfo->sIndex == s_StrmBuffMng.sUsed) {
        s_StrmBuffMng.sUsed = pInfo->sNext;
    }
    s_StrmBuffMng.sUsedNum--;
    if (s_StrmBuffMng.sFree != -1) {
        s_StrmBuffInfo[s_StrmBuffMng.sFree].sPrev = pInfo->sIndex;
    }
    pInfo->sNext = s_StrmBuffMng.sFree;
    pInfo->sPrev = -1;
    s_StrmBuffMng.sFree = pInfo->sIndex;
    s_StrmBuffMng.sFreeNum++;
}

void sbuf_Init(void)
{
    int i;

    if (s_StrmBuffMng.bInit) {
        return;
    }
    for (i = 0; i < SBUF_MAX; i++) {
        s_StrmBuffInfo[i].pTop = 0;
        s_StrmBuffInfo[i].pRead = 0;
        s_StrmBuffInfo[i].pWrite = 0;
        s_StrmBuffInfo[i].iSize = 0;
        s_StrmBuffInfo[i].iFill = 0;
        s_StrmBuffInfo[i].pReserve = 0;
        s_StrmBuffInfo[i].sNext = i + 1;
        s_StrmBuffInfo[i].sPrev = i - 1;
        s_StrmBuffInfo[i].sIndex = i;
        s_SemaID[i] = -1;
    }
    s_StrmBuffInfo[SBUF_MAX - 1].sNext = -1;
    s_StrmBuffMng.sFree = 0;
    s_StrmBuffMng.sFreeNum = SBUF_MAX;
    s_StrmBuffMng.sUsed = -1;
    s_StrmBuffMng.sUsedNum = 0;
    s_StrmBuffMng.bInit = 1;
}

void *sbuf_AllocStreamBuffer(unsigned char *pAddr, int iSize)
{
    struct SemaParam sema;
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    pBuf = _sbuf_GetStrmBufInfo();
    if (pBuf) {
        pBuf->pTop = pBuf->pRead = pBuf->pWrite = pAddr;
        pBuf->iSize = iSize;
        pBuf->iFill = 0;
        pBuf->pReserve = pBuf->pTop;
        sema.initCount = 1;
        sema.maxCount = 1;
        s_SemaID[pBuf->sIndex] = CreateSema(&sema);
        if (s_SemaID[pBuf->sIndex] < 0) {
            _sbuf_ReleaseStrmBufInfo(pBuf);
            return 0;
        }
        return &s_StrmBuffInfo[pBuf->sIndex];
    }
    return 0;
}

void sbuf_FreeStreamBuffer(void *pHandle)
{
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return;
    }
    if (pHandle == 0) {
        return;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    WaitSema(s_SemaID[pBuf->sIndex]);
    DeleteSema(s_SemaID[pBuf->sIndex]);
    pBuf->pTop = pBuf->pRead = pBuf->pWrite = 0;
    pBuf->iSize = 0;
    pBuf->iFill = 0;
    pBuf->pReserve = 0;
    _sbuf_ReleaseStrmBufInfo(pBuf);
}

unsigned char *sbuf_AllocReadBlock(void *pHandle, READBLOCK *pBlock)
{
    STRMBUFFINFO *pBuf;
    int iSize;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (pBlock == 0) {
        return 0;
    }
    if (pHandle == 0) {
        return 0;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return 0;
    }
    if (pBuf->pWrite != pBuf->pReserve) {
        return 0;
    }
    WaitSema(s_SemaID[pBuf->sIndex]);
    if (pBuf->pWrite > pBuf->pRead) {
        iSize = pBuf->iSize - (pBuf->pWrite - pBuf->pTop);
    } else if (pBuf->pWrite < pBuf->pRead) {
        iSize = pBuf->pRead - pBuf->pWrite;
    } else {
        iSize = pBuf->iSize - (pBuf->pRead - pBuf->pTop);
    }
    if (iSize > pBuf->iSize - pBuf->iFill) {
        iSize = pBuf->iSize - pBuf->iFill;
    }
    if (iSize == 0) {
        SignalSema(s_SemaID[pBuf->sIndex]);
        return 0;
    }
    pBlock->iSize = (pBlock->iSize + 15) & ~15;
    if (pBlock->iSize > iSize) {
        pBlock->iSize = iSize;
    }
    pBlock->pAddr = pBuf->pWrite;
    pBuf->pReserve = pBuf->pWrite + pBlock->iSize;
    if (pBuf->iSize <= pBuf->pReserve - pBuf->pTop) {
        pBuf->pReserve = pBuf->pTop;
    }
    return pBlock->pAddr;
}

int sbuf_FreeReadBlock(void *pHandle)
{
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (pHandle == 0) {
        return 0;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return 0;
    }
    if (pBuf->pReserve == 0) {
        return 0;
    }
    pBuf->pWrite = pBuf->pReserve;
    if (pBuf->pWrite > pBuf->pRead) {
        pBuf->iFill = pBuf->pWrite - pBuf->pRead;
    } else if (pBuf->pWrite < pBuf->pRead) {
        pBuf->iFill = pBuf->iSize - (pBuf->pRead - pBuf->pWrite);
    } else {
        pBuf->iFill = pBuf->iSize;
    }
    SignalSema(s_SemaID[pBuf->sIndex]);
    return 1;
}

int sbuf_CancelReadBlock(void *pHandle)
{
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (pHandle == 0) {
        return 0;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return 0;
    }
    if (pBuf->pReserve == 0) {
        return 0;
    }
    pBuf->pReserve = pBuf->pWrite;
    SignalSema(s_SemaID[pBuf->sIndex]);
    return 1;
}

int sbuf_SyncReadBlock(void *pHandle, int iIsWait)
{
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (pHandle == 0) {
        return 0;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return 0;
    }
    if (pBuf->pReserve == 0) {
        return 0;
    }
    if (iIsWait) {
        WaitSema(s_SemaID[pBuf->sIndex]);
        SignalSema(s_SemaID[pBuf->sIndex]);
        return 0;
    }
    if (PollSema(s_SemaID[pBuf->sIndex]) < 0) {
        return 1;
    }
    SignalSema(s_SemaID[pBuf->sIndex]);
    return 0;
}

int sbuf_ClearData(void *pHandle)
{
    STRMBUFFINFO *pBuf;
    int iFill;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (pHandle == 0) {
        return 0;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return 0;
    }
    iFill = pBuf->iFill;
    pBuf->pRead = pBuf->pWrite = pBuf->pTop;
    pBuf->iFill = 0;
    pBuf->pReserve = pBuf->pTop;
    return iFill;
}

int sbuf_RequiredRead(void *pHandle)
{
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return 0;
    }
    if (pHandle == 0) {
        return 0;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return 0;
    }
    return pBuf->iFill < pBuf->iSize;
}

int sbuf_GetBufferSize(void *pHandle)
{
    STRMBUFFINFO *pBuf;

    if (!s_StrmBuffMng.bInit) {
        return -1;
    }
    if (pHandle == 0) {
        return -1;
    }
    pBuf = (STRMBUFFINFO *)pHandle;
    if (pBuf->pTop == 0) {
        return -1;
    }
    return pBuf->iSize;
}
