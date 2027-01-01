/*
 * mstrm.c: the table of streams, each with its IOP stream and its buffer, and the
 * thread that reads the next block of every stream.
 * The image has no debug record of this file: its name, its types, their members and its macros are derived.
 */
#include "mstrm.h"
#include "fsmfstrm.h"
#include "sbuf.h"
#include "sce/eekernel.h"

extern int _gp;

MSTRMINFO s_StrmInfo[MSTRM_MAX];
static MSTRMMNG s_StrmMng;
static int s_SemaID = -1;
static int s_iThreadID = -1;
static int s_iSyncSema = -1;
/* set by the RPC thread, read and reset by the stream thread */
volatile int s_iEndReadFlag = -1;
static void (*s_ReadErrCB)(int, int);
static void (*s_ReadEndCB)(int);

static short _mstrm_GetInfo(void)
{
    MSTRMINFO *pInfo;
    int iIndex;
    int iUsed;
    short sRet;

    if (s_StrmMng.sFreeNum == 0) {
        return -1;
    }
    iIndex = s_StrmMng.sFree;
    pInfo = &s_StrmInfo[iIndex];
    s_StrmMng.sFree = pInfo->sNext;
    s_StrmMng.sFreeNum--;
    if (pInfo->sNext != -1) {
        s_StrmInfo[pInfo->sNext].sPrev = -1;
    }
    iUsed = s_StrmMng.sUsed;
    if (iUsed != -1) {
        s_StrmInfo[iUsed].sPrev = iIndex;
    }
    pInfo->sNext = iUsed;
    s_StrmMng.sUsed = iIndex;
    s_StrmMng.sUsedNum++;
    sRet = iIndex;
    return sRet;
}

static void _mstrm_ReleaseInfo(short sIndex)
{
    MSTRMINFO *pInfo;

    if (sIndex < 0 || sIndex >= MSTRM_MAX) {
        return;
    }
    pInfo = &s_StrmInfo[sIndex];
    if (pInfo->sPrev != -1) {
        s_StrmInfo[pInfo->sPrev].sNext = pInfo->sNext;
    }
    if (pInfo->sNext != -1) {
        s_StrmInfo[pInfo->sNext].sPrev = pInfo->sPrev;
    }
    if (s_StrmMng.sUsed == sIndex) {
        s_StrmMng.sUsed = pInfo->sNext;
    }
    s_StrmMng.sUsedNum--;
    if (s_StrmMng.sFree != -1) {
        s_StrmInfo[s_StrmMng.sFree].sPrev = sIndex;
    }
    pInfo->sNext = s_StrmMng.sFree;
    pInfo->sPrev = -1;
    s_StrmMng.sFree = sIndex;
    s_StrmMng.sFreeNum++;
}

static void _mstrm_Thread(void *pArg)
{
    MSTRMINFO *pInfo;
    int iIndex;

    while (1) {
        WaitSema(s_iSyncSema);
        if (s_ReadEndCB && s_iEndReadFlag >= 0) {
            s_ReadEndCB(s_iEndReadFlag);
            s_iEndReadFlag = -1;
        }
        WaitSema(s_SemaID);
        for (iIndex = s_StrmMng.sUsed; iIndex != -1; iIndex = pInfo->sNext) {
            pInfo = &s_StrmInfo[iIndex];
            if (pInfo->u.bit.bAutoRead && pInfo->strm.u.bit.bOpen &&
                (pInfo->strm.iStat == STRM_STAT_READY || pInfo->strm.iStat == STRM_STAT_WAIT) &&
                strm_RequiredReading(&pInfo->strm)) {
                strm_Read(&pInfo->strm, sbuf_GetBufferSize(pInfo->strm.pBuffer));
            }
        }
        SignalSema(s_SemaID);
    }
}

void mstrm_Init(void)
{
    struct SemaParam sema;
    int i;

    if (s_StrmMng.u.bit.bInit) {
        return;
    }
    for (i = 0; i < MSTRM_MAX; i++) {
        strm_InitInfo(&s_StrmInfo[i].strm);
        s_StrmInfo[i].sNext = i + 1;
        s_StrmInfo[i].sPrev = i - 1;
        s_StrmInfo[i].u.bit.bAutoRead = 1;
        s_StrmInfo[i].u.bit.bAutoFree = 0;
    }
    s_StrmInfo[MSTRM_MAX - 1].sNext = -1;
    s_StrmMng.u.uiFlag = 0;
    s_StrmMng.iReserve = 0;
    s_StrmMng.sUsedNum = 0;
    s_StrmMng.sUsed = -1;
    s_StrmMng.sFreeNum = MSTRM_MAX;
    s_StrmMng.sFree = 0;
    sbuf_Init();
    sema.initCount = 1;
    sema.maxCount = 1;
    s_SemaID = CreateSema(&sema);
    if (s_SemaID < 0) {
        return;
    }
    s_StrmMng.u.bit.bInit = 1;
}

int mstrm_ThreadInit(void *pStack, int iStackSize, int iPriority)
{
    struct SemaParam sema;
    struct ThreadParam thread;

    if (!s_StrmMng.u.bit.bInit) {
        return 0;
    }
    sema.initCount = 1;
    sema.maxCount = 1;
    s_iSyncSema = CreateSema(&sema);
    if (s_iSyncSema < 0) {
        return 0;
    }
    thread.entry = _mstrm_Thread;
    thread.stack = pStack;
    thread.stackSize = iStackSize;
    thread.gpReg = &_gp;
    thread.initPriority = iPriority;
    thread.option = 0;
    s_iThreadID = CreateThread(&thread);
    if (s_iThreadID < 0) {
        return 0;
    }
    StartThread(s_iThreadID, 0);
    return 1;
}

int mstrm_CreateStream(void)
{
    short sIndex;

    WaitSema(s_SemaID);
    sIndex = _mstrm_GetInfo();
    SignalSema(s_SemaID);
    return sIndex;
}

int mstrm_AllocIopStream(int iIndex, int iSize)
{
    MSTRMINFO *pInfo;
    int iRet = 1;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    if (iSize <= 0) {
        return 0;
    }
    WaitSema(s_SemaID);
    iSize = (iSize + 2047) & ~2047;
    pInfo = &s_StrmInfo[iIndex];
    pInfo->strm.iIopIndex = fsmfstrm_CallRpcStruct(0x1000, 1, sizeof(iSize), sizeof(int), &iSize);
    if (pInfo->strm.iIopIndex < 0) {
        iRet = 0;
    }
    SignalSema(s_SemaID);
    return iRet;
}

int mstrm_AllocStreamBuffer(int iIndex, void *pBuffer, int iSize, int iIsAutoRead)
{
    MSTRMINFO *pInfo;
    void *pStrmBuffer;

    if (iSize <= 0) {
        return 0;
    }
    WaitSema(s_SemaID);
    pInfo = &s_StrmInfo[iIndex];
    sbuf_FreeStreamBuffer(pInfo->strm.pBuffer);
    strm_DetachStreamBuffer(&pInfo->strm);
    pStrmBuffer = sbuf_AllocStreamBuffer(pBuffer, iSize & ~15);
    if (pStrmBuffer == 0) {
        SignalSema(s_SemaID);
        return 0;
    }
    strm_AttachStreamBuffer(&pInfo->strm, pStrmBuffer);
    pInfo->u.bit.bAutoRead = iIsAutoRead;
    pInfo->u.bit.bAutoFree = 0;
    SignalSema(s_SemaID);
    SignalSema(s_iSyncSema);
    return 1;
}

/* derived name: every call is expanded in place */
static void _mstrm_FreeIopStream(int iIndex)
{
    MSTRMINFO *pInfo;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return;
    }
    WaitSema(s_SemaID);
    pInfo = &s_StrmInfo[iIndex];
    if (fsmfstrm_CallRpcStruct(0x1000, 1, sizeof(int), sizeof(int), &pInfo->strm.iIopIndex)) {
        pInfo->strm.iIopIndex = -1;
    }
    SignalSema(s_SemaID);
}

int mstrm_DeleteStream(int iIndex)
{
    MSTRMINFO *pInfo;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    pInfo = &s_StrmInfo[iIndex];
    if (pInfo->strm.iIopIndex != -1) {
        _mstrm_FreeIopStream(iIndex);
    }
    WaitSema(s_SemaID);
    sbuf_FreeStreamBuffer(pInfo->strm.pBuffer);
    strm_DetachStreamBuffer(&pInfo->strm);
    _mstrm_ReleaseInfo(iIndex);
    SignalSema(s_SemaID);
    return 1;
}

int mstrm_FreeStreamBuffer(int iIndex)
{
    MSTRMINFO *pInfo;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    WaitSema(s_SemaID);
    pInfo = &s_StrmInfo[iIndex];
    sbuf_FreeStreamBuffer(pInfo->strm.pBuffer);
    strm_DetachStreamBuffer(&pInfo->strm);
    SignalSema(s_SemaID);
    return 1;
}

int mstrm_AttachSector(int iIndex, int iSector, int iSize, unsigned short usAttr)
{
    int iRet;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    WaitSema(s_SemaID);
    iRet = strm_OpenSector(&s_StrmInfo[iIndex].strm, iSector, iSize, usAttr);
    SignalSema(s_SemaID);
    SignalSema(s_iSyncSema);
    return iRet;
}

int mstrm_DetachFileSector(int iIndex)
{
    int iRet;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    WaitSema(s_SemaID);
    iRet = strm_Close(&s_StrmInfo[iIndex].strm);
    SignalSema(s_SemaID);
    return iRet;
}

int mstrm_SetReloadSize(int iIndex, int iSize)
{
    int iRet;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return -1;
    }
    WaitSema(s_SemaID);
    iRet = strm_SetReloadSize(&s_StrmInfo[iIndex].strm, iSize);
    SignalSema(s_SemaID);
    return iRet;
}

int mstrm_SetReadStart(int iIndex, int iIsStart)
{
    int iRet;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return -1;
    }
    WaitSema(s_SemaID);
    iRet = strm_SetReadStart(&s_StrmInfo[iIndex].strm, iIsStart);
    SignalSema(s_SemaID);
    if (iIsStart) {
        SignalSema(s_iSyncSema);
    }
    return iRet;
}

void mstrm_EndReading(int iIopIndex)
{
    int i;

    WaitSema(s_SemaID);
    for (i = 0; i < MSTRM_MAX; i++) {
        if (iIopIndex == s_StrmInfo[i].strm.iIopIndex) {
            strm_EndReading(&s_StrmInfo[i].strm);
            if (s_iThreadID >= 0) {
                SignalSema(s_SemaID);
                s_iEndReadFlag = i;
                SignalSema(s_iSyncSema);
            } else if (s_StrmInfo[i].strm.iStat == STRM_STAT_END && s_ReadEndCB) {
                SignalSema(s_SemaID);
                if (s_StrmInfo[iIopIndex].u.bit.bAutoFree) {
                    mstrm_FreeStreamBuffer(i);
                }
                s_ReadEndCB(i);
            } else {
                SignalSema(s_SemaID);
            }
            return;
        }
    }
    SignalSema(s_SemaID);
}

void mstrm_CheckReadError(int iIopIndex, int iError)
{
    if (s_ReadErrCB) {
        s_ReadErrCB(iIopIndex, iError);
    }
}

int mstrm_ReadSync(int iIndex, int iIsWait)
{
    MSTRMINFO *pInfo;
    int iRet;

    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    if (iIsWait) {
        pInfo = &s_StrmInfo[iIndex];
        iRet = strm_ReadSync(&pInfo->strm, iIsWait);
        if (iRet == 0 && pInfo->u.bit.bAutoFree) {
            mstrm_FreeStreamBuffer(iIndex);
        }
    } else {
        WaitSema(s_SemaID);
        pInfo = &s_StrmInfo[iIndex];
        iRet = strm_ReadSync(&pInfo->strm, iIsWait);
        if (iRet == 0 && pInfo->u.bit.bAutoFree) {
            SignalSema(s_SemaID);
            mstrm_FreeStreamBuffer(iIndex);
        } else {
            SignalSema(s_SemaID);
        }
    }
    SignalSema(s_iSyncSema);
    return iRet;
}

int mstrm_GetIopIndex(int iIndex)
{
    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return -1;
    }
    return s_StrmInfo[iIndex].strm.iIopIndex;
}

void *mfstrm_SetReadEndCallBack(void (*pFunc)(int))
{
    void *pOld;

    pOld = s_ReadEndCB;
    s_ReadEndCB = pFunc;
    return pOld;
}

void *mfstrm_SetReadErrorCallBack(void (*pFunc)(int, int))
{
    void *pOld;

    pOld = s_ReadErrCB;
    s_ReadErrCB = pFunc;
    return pOld;
}
