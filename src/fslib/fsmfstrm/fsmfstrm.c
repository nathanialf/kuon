/*
 * fsmfstrm.c: the EE side of the IOP multi-file stream driver: its RPC client, the
 * thread that serves the driver's calls back, and the entry points the game calls.
 * The image has no debug record of this file: its name, its types, their members and its macros are derived.
 */
#include "fsmfstrm.h"
#include "mstrm.h"
#include "stdarg.h"
#include "sce/eekernel.h"
#include "sce/sifrpc.h"

#define RPC_BUFF_SIZE 256
#define RPC_STACK_SIZE 8192
#define RPC_WAIT_COUNT 10000000

/* the IOP's requests */
#define RPC_ITOE_END_READING 0x10000100
#define RPC_ITOE_READ_ERROR 0x10000200

extern int _gp;

unsigned char g_ucItoE_RpcBuff[RPC_BUFF_SIZE];
unsigned char g_ucEtoI_RpcBuff[RPC_BUFF_SIZE];
unsigned char g_ucRet_RpcBuff[RPC_BUFF_SIZE];
static sceSifRpcClientData s_scdRpc;
static unsigned char s_stack[RPC_STACK_SIZE];
static sceSifQueueData s_qdIopToEeRpc;
static sceSifServeData s_sdIopToEeRpc;
static int s_iInited;
static int s_iRpcThrdID = -1;

/* The driver's IOP half (FSMFSTRM.IRX, not stripped) has the same static function under this name.
   Every call is expanded in place. */
static int _CallRpcSyncWait(void)
{
    int iCount = RPC_WAIT_COUNT;

    while (sceSifCheckStatRpc(&s_scdRpc) == 1) {
        if (iCount < 0) {
            return 0;
        }
        iCount--;
    }
    return 1;
}

static void *_ItoE_RpcDispatch(unsigned int uiFno, void *pData, int iSize);

static void _ItoE_RpcThread(void *pArg)
{
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&s_qdIopToEeRpc, GetThreadId());
    sceSifRegisterRpc(&s_sdIopToEeRpc, 0x4020, _ItoE_RpcDispatch, g_ucItoE_RpcBuff, 0, 0,
                      &s_qdIopToEeRpc);
    sceSifRpcLoop(&s_qdIopToEeRpc);
}

static void *_ItoE_RpcDispatch(unsigned int uiFno, void *pData, int iSize)
{
    int *piData = (int *)pData;

    switch (uiFno) {
    case RPC_ITOE_END_READING:
        mstrm_EndReading(piData[0]);
        break;
    case RPC_ITOE_READ_ERROR:
        mstrm_CheckReadError(piData[0], piData[1]);
        break;
    }
    return g_ucRet_RpcBuff;
}

static int _CallRpc(int iCmd, int iIsBlock, int iSend, int iRecv)
{
    int iMode;
    unsigned char *pBuff;
    int iRet;

    if (iIsBlock) {
        iMode = 0;
    } else {
        iMode = 1;
    }
    pBuff = g_ucEtoI_RpcBuff;
    iSend = (iSend + 15) & ~15;
    if (iSend > RPC_BUFF_SIZE) {
        iSend = RPC_BUFF_SIZE;
    }
    iRecv = (iRecv + 15) & ~15;
    if (iRecv > RPC_BUFF_SIZE) {
        iRecv = RPC_BUFF_SIZE;
    }
    FlushCache(0);
    sceSifCallRpc(&s_scdRpc, iCmd, iMode, pBuff, iSend, pBuff, iRecv, 0, 0);
    FlushCache(0);
    iRet = *(int *)pBuff;
    return iRet;
}

int fsmfstrm_CallRpcStruct(int iCmd, int iIsBlock, int iSend, int iRecv, void *pStruct)
{
    int i;

    if (!_CallRpcSyncWait()) {
        return -1;
    }
    if (pStruct) {
        if (iSend >= RPC_BUFF_SIZE) {
            iSend = RPC_BUFF_SIZE;
        }
        for (i = 0; i < iSend; i++) {
            g_ucEtoI_RpcBuff[i] = ((unsigned char *)pStruct)[i];
        }
    }
    return _CallRpc(iCmd, iIsBlock, iSend, iRecv);
}

int fsmfstrm_CallRpc(int iCmd, int iIsBlock, ...)
{
    unsigned int *puiRpcBuff = (unsigned int *)g_ucEtoI_RpcBuff;
    va_list vl;
    int i;

    if (!_CallRpcSyncWait()) {
        return -1;
    }
    va_start(vl, iCmd);
    for (i = 0; i < 8; i++) {
        puiRpcBuff[i] = va_arg(vl, unsigned int);
    }
    va_end(vl);
    return _CallRpc(iCmd, iIsBlock, sizeof(unsigned int) * 8, sizeof(int));
}

void fsmfstrm_Init(void)
{
    struct ThreadParam thread;

    if (s_iInited) {
        return;
    }
    do {
        sceSifBindRpc(&s_scdRpc, 0x4010, 0);
    } while (s_scdRpc.serve == 0);
    _CallRpc(0x100, 1, 0, 0);
    thread.entry = _ItoE_RpcThread;
    thread.initPriority = 40;
    thread.stackSize = RPC_STACK_SIZE;
    thread.stack = s_stack;
    thread.gpReg = &_gp;
    s_iRpcThrdID = CreateThread(&thread);
    if (s_iRpcThrdID > 0) {
        StartThread(s_iRpcThrdID, 0);
    }
    _CallRpc(0x300, 1, 0, 0);
    mstrm_Init();
    s_iInited = 1;
}

int fsmfstrm_ThreadInit(void *pStack, int iStackSize, int iPriority)
{
    return mstrm_ThreadInit(pStack, iStackSize, iPriority);
}

void fsmfstrm_DmaInit(void)
{
    if (!_CallRpcSyncWait()) {
        return;
    }
    _CallRpc(0x400, 1, 0, 0);
}

int fsmfstrm_AllocDmaBuffer(int iSize)
{
    return fsmfstrm_CallRpcStruct(0x600, 1, sizeof(iSize), sizeof(int), &iSize);
}

int fsmfstrm_AllocStream(int iSize)
{
    int iIndex;

    iIndex = mstrm_CreateStream();
    if (iIndex < 0) {
        return iIndex;
    }
    if (!mstrm_AllocIopStream(iIndex, iSize)) {
        mstrm_DeleteStream(iIndex);
        return -1;
    }
    return iIndex;
}

int fsmfstrm_AllocStreamBuffer(int iIndex, void *pBuffer, int iSize, int iIsAutoRead)
{
    return mstrm_AllocStreamBuffer(iIndex, pBuffer, iSize, iIsAutoRead);
}

int fsmfstrm_FreeStreamBuffer(int iIndex)
{
    return mstrm_FreeStreamBuffer(iIndex);
}

int fsmfstrm_AttachSector(int iIndex, int iSector, int iSize, unsigned short usAttr)
{
    return mstrm_AttachSector(iIndex, iSector, iSize, usAttr);
}

int fsmfstrm_DetachFileSector(int iIndex)
{
    return mstrm_DetachFileSector(iIndex);
}

int fsmfstrm_SetReloadSize(int iIndex, int iSize)
{
    return mstrm_SetReloadSize(iIndex, iSize);
}

int fsmfstrm_SetReadStart(int iIndex, int iIsStart)
{
    return mstrm_SetReadStart(iIndex, iIsStart);
}

int fsmfstrm_SetReadPacketSize(int iSize)
{
    return fsmfstrm_CallRpc(0x11000, 0, iSize);
}

int fsmfstrm_SetCdRMode(int iIndex, CdRMode *pMode)
{
    struct {
        int iIndex;
        CdRMode mode;
    } param = {0};

    param.iIndex = iIndex;
    param.mode = *pMode;
    if (0 > iIndex || iIndex >= MSTRM_MAX) {
        return 0;
    }
    if (pMode == 0) {
        return 0;
    }
    return fsmfstrm_CallRpcStruct(0xf000, 1, sizeof(param), sizeof(int), &param);
}

int fsmfstrm_DmaReadSyncBlock(int iIndex, int iIsWait)
{
    return mstrm_ReadSync(iIndex, iIsWait);
}

int fsmfstrm_GetIopIndex(int iIndex)
{
    return mstrm_GetIopIndex(iIndex);
}

void *fsmfstrm_SetReadEndCallBack(void (*pFunc)(int))
{
    return mfstrm_SetReadEndCallBack(pFunc);
}

void *fsmfstrm_SetReadErrorCallBack(void (*pFunc)(int, int))
{
    return mfstrm_SetReadErrorCallBack(pFunc);
}
