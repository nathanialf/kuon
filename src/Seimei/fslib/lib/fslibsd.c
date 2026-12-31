#include "stdarg.h"
#include "sce/eekernel.h"
#include "sce/sifrpc.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "fslibsd.h"

#define FSSD_RPC_ID 0x101A           /* derived name */
#define FSSD_RPC_IOP_TO_EE_ID 0x102A /* derived name */
#define FSSD_RPC_STACK_SIZE 4096     /* derived name */
#define FSSD_RPC_BUFF_SIZE 512       /* derived name */

/* a request number: the module in the top four bits, the command below */
#define FSSD_FNO(module, cmd)                                                                      \
    (((module) << 28 & 0xF0000000) | ((cmd) & 0x0FFFFFFF)) /* derived name */
#define FSSD_FNO_MODULE(fno) (((fno) & 0xF0000000) >> 28)  /* derived name */
#define FSSD_FNO_CMD(fno) ((fno) & 0x0FFFFFFF)             /* derived name */

extern void *_gp;

static void *IopToEeRpcDispatch(unsigned int uiFno, void *pData, int iSize);

static sceSifRpcClientData s_scdRpc;
static unsigned char s_ucRpcStack[FSSD_RPC_STACK_SIZE];
static void *(*s_psrcFunc[16])(unsigned int, void *, int, int *);
static sceSifQueueData s_qdIopToEeRpc;
static sceSifServeData s_sdIopToEeRpc;
unsigned char g_ucEeToIopRpcBuff[FSSD_RPC_BUFF_SIZE] __attribute__((aligned(64)));
unsigned char g_ucIopToEeRpcBuff[FSSD_RPC_BUFF_SIZE] __attribute__((aligned(64)));
/* volatile: the SIF DMA reads the answer while the IOP waits for it */
volatile unsigned char g_ucErrBuf[256] __attribute__((aligned(64)));
static int s_iIsInit = 0;
static int s_iIsMakeIopToEeRpc = 0;
static int s_iIopToEeRpcThreadId = -1;

/* The library's IOP half (FSSD.IRX, not stripped) has the same static function under this name. */
static void MemCopy(void *pDst, void *pSrc, int iSize)
{
    int i;

    for (i = 0; i < iSize; i++)
    {
        ((char *)pDst)[i] = ((char *)pSrc)[i];
    }
}









































































































static void IopToEeRpcThread(void *pParam)
{
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&s_qdIopToEeRpc, GetThreadId());
    sceSifRegisterRpc(&s_sdIopToEeRpc, FSSD_RPC_IOP_TO_EE_ID, IopToEeRpcDispatch, g_ucIopToEeRpcBuff, NULL, NULL, &s_qdIopToEeRpc);
    sceSifRpcLoop(&s_qdIopToEeRpc);
}







static void *IopToEeRpcDispatch(unsigned int uiFno, void *pData, int iSize)
{
    int iModId = FSSD_FNO_MODULE(uiFno);

    *(int *)g_ucErrBuf = 0;



    if (iModId == 0)
    {
        /* fssd's own requests: the EE takes none */
    }




    else
    {
        if (s_psrcFunc[iModId]) {
            int iRetSize = 0;
            void *pRet;
            pRet = s_psrcFunc[iModId](FSSD_FNO_CMD(uiFno), pData, iSize, &iRetSize);
            MemCopy((void *)g_ucErrBuf, pRet, iRetSize);
        }
    }

    return (void *)g_ucErrBuf;
}

/* waits until the client's last request is answered; -1 when it never is */
static int CallRpcSyncWait(void)
{
    int iWait = 10000000;

    while (sceSifCheckStatRpc(&s_scdRpc) == 1)
    {
        if (iWait < 0)
        {
            printf("<CallRpcSyncWait> sceSifCheckStatRpc() == 1\n");
            return -1;
        }
        iWait--;
    }

    return 1;
}

static void BindEeToIopRpc(void) /* derived name */
{
    do
    {
        sceSifBindRpc(&s_scdRpc, FSSD_RPC_ID, 0);
    } while (s_scdRpc.serve == 0);
}

/* rounds a transfer up to blocks of 16 bytes, no more than the buffer holds */
static int RoundRpcSize(int iSize) /* derived name */
{
    iSize = (iSize + 15) & ~15;
    if (iSize > FSSD_RPC_BUFF_SIZE)
        iSize = FSSD_RPC_BUFF_SIZE;
    return iSize;
}

static int CallRpc(int iModule, int iIsBlock, int iSend, int iRecv, int iCmd) /* derived name */
{
    int *piRpcBuff = (int *)g_ucEeToIopRpcBuff;

    sceSifCallRpc(&s_scdRpc, FSSD_FNO(iModule, iCmd), iIsBlock ? 0 : 1, piRpcBuff,
                  RoundRpcSize(iSend), piRpcBuff, RoundRpcSize(iRecv), NULL, NULL);
    return *piRpcBuff;
}

static int MakeIopToEeRpcThread(void) /* derived name */
{
    struct ThreadParam tpThread;
    int iThreadId;

    tpThread.entry = IopToEeRpcThread;
    tpThread.initPriority = 48;
    tpThread.stack = s_ucRpcStack;
    tpThread.stackSize = FSSD_RPC_STACK_SIZE;
    tpThread.gpReg = &_gp;

    iThreadId = CreateThread(&tpThread);
    if (iThreadId >= 0)
    {
        s_iIopToEeRpcThreadId = iThreadId;
        StartThread(iThreadId, NULL);
        return 1;
    }

    return 0;
}












int fssdInit(void)
{

    if (s_iIsInit == 1)
    {

        return 0;
    }


    s_iIsMakeIopToEeRpc = 0;


    BindEeToIopRpc();


    fssdCallRpcVoid(0, 1, 0x10000);


    s_iIsInit = 1;

    return 1;
}








int fssdCleanup(void)
{
    if (s_iIsInit)
    {

        if (s_iIsMakeIopToEeRpc)
        {
            TerminateThread(s_iIopToEeRpcThreadId);
            DeleteThread(s_iIopToEeRpcThreadId);
            sceSifRemoveRpc(&s_sdIopToEeRpc, &s_qdIopToEeRpc);
            sceSifRemoveRpcQueue(&s_qdIopToEeRpc);
        }
    }

    s_iIsInit = 0;
    s_iIsMakeIopToEeRpc = 0;

    return 1;
}






int fssdIsInited(void)
{
    return s_iIsInit;
}









int fssdSetMasterVolume(int iCore, unsigned short usLeftVol, unsigned short usRightVol)
{
    return fssdCallRpc(0, 1, 0x40000, iCore, usLeftVol, usRightVol);
}





int fssdCallRpc(int iModule, int iIsBlock, int iCmd, ...)
{

    unsigned int *puiRpcBuff = (unsigned int *)g_ucEeToIopRpcBuff;
    va_list vl;
    int i;
    if (CallRpcSyncWait() < 0) return -1;



    va_start(vl, iCmd);



    for (i = 0; i < 8; i++)
        puiRpcBuff[i] = va_arg(vl, unsigned int);

    va_end(vl);



    return CallRpc(iModule, iIsBlock, 32, 4, iCmd);
}





int fssdCallRpcVoid(int iModule, int iIsBlock, int iCmd)
{

    if (CallRpcSyncWait() < 0) return -1;

    return CallRpc(iModule, iIsBlock, 0, 4, iCmd);
}





int fssdCallRpcInt(int iModule, int iIsBlock, int iCmd, int iParam)
{

    if (CallRpcSyncWait() < 0) return -1;


    *(int *)g_ucEeToIopRpcBuff = iParam;

    return CallRpc(iModule, iIsBlock, 4, 4, iCmd);
}





int fssdCallRpcStruct(int iModule, int iIsBlock, int iSend, int iRecv, int iCmd, void *pStruct)
{

    if (CallRpcSyncWait() < 0) return -1;


    if (pStruct)
    {
        int i;


        for (i = 0; i < iSend; i++)
        {
            g_ucEeToIopRpcBuff[i] = ((unsigned char *)pStruct)[i];
        }
    }

    return CallRpc(iModule, iIsBlock, iSend, iRecv, iCmd);
}














unsigned int *fssdGetCalledRpcResult(void)
{
    return (unsigned int *)g_ucEeToIopRpcBuff;
}











void fssdRegister(int iSdModuleId, void *(*psrcFunc)(unsigned int, void *, int, int *))
{
    s_psrcFunc[iSdModuleId] = psrcFunc;
}




int fssdRequireIopToEeRpc(void)
{
    if (!s_iIsMakeIopToEeRpc)
    {
        if (MakeIopToEeRpcThread())
        {
            fssdCallRpcVoid(0, 1, 0x20000);

            s_iIsMakeIopToEeRpc = 1;
        }

        return 1;
    }


    return 0;

}
