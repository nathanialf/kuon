/*
 * fslibmc.c
 *
 * The memory card: each request fills __MCMNG and fsmc_FuncCheck() advances it, one step a call.
 * A step that fails is tried three times.
 */
#include "fslibmc.h"
#include "sce/sifdev.h"
#include "sce/stddef.h"
#include "sce/string.h"

#define MC_PORT_MAX 2  /* derived name */
#define MC_SLOT_MAX 4  /* derived name */
#define MC_RETRY_MAX 2 /* derived name: how often a request is tried again */
#define MC_TRANS_ERROR                                                                             \
    100 /* derived name: __MCMNG.transno of the step that closes after an error */

/* how sceMcOpen() opens a file (derived names) */
#define MC_OPEN_READ 1
#define MC_OPEN_READWRITE 3
#define MC_OPEN_CREATE 0x200

/* the kinds of card sceMcGetInfo() tells (derived names) */
#define MC_TYPE_PS2 2
#define MC_TYPE_PDA 3

/* each kilobyte of a file holds 1023 bytes of data and one of checksum; the first starts with the
 * four bytes of the size (derived names) */
#define MC_BLOCK_MAX 1023
#define MC_FIRST_MAX 1019
#define ALIGN32(n) (((n) + 31) & ~31) /* derived name */

/* __MCMNG.funcno: the request in progress (derived names) */
enum {
    MC_FUNC_NONE,
    MC_FUNC_FILEINFO = 3,
    MC_FUNC_GETDIR,
    MC_FUNC_DATAWRITE,
    MC_FUNC_DATAREAD,
    MC_FUNC_ICONWRITE,
    MC_FUNC_ICONWRITEFILE,
    MC_FUNC_FORMAT,
    MC_FUNC_CHDIR,
    MC_FUNC_MKDIR,
    MC_FUNC_ICONREAD,
    MC_FUNC_FILECHK,
    MC_FUNC_UNFORMAT
};

typedef struct {
    int type[MC_PORT_MAX][MC_SLOT_MAX];
    int free[MC_PORT_MAX][MC_SLOT_MAX];
    int format[MC_PORT_MAX][MC_SLOT_MAX];
    int result[MC_PORT_MAX][MC_SLOT_MAX];
    int portno;
    int slotno;
    int funcno;
    int transno;
    int errorno;
    int getdir;
    int messno;
    int count;
    char *name;
    char *name2;
    unsigned int dataui;
    unsigned int dataui2;
    sceMcTblGetDir *table;
    void *datahd;
    void *datahdc;
} MCMNG; /* derived name */

static MCMNG __MCMNG;
static unsigned char rddata[1056] __attribute__((aligned(64)));
static sceMcTblGetDir flchk __attribute__((aligned(64)));
static int fd;

static unsigned int s_WriteNum = 0;
static unsigned int s_ReadNum = 0;
static unsigned char *s_pWkBuff = NULL;
static unsigned int s_WkKByte = 0;



















static int _fsmc_GetInfo(int port, int slot, int *type, int *free, int *format, int prno)
{
    int result;

    switch (prno)
    {
    case 0:
    case 2:
    case 4:
        if (sceMcGetInfo(port, slot, type, free, format))
        {

            if (prno == 4)
                return -100;
            prno += 2;
        }
        else {
            prno++; }
        break;
    case 1:
    case 3:
        if (sceMcSync(1, 0, &result))
        {
            if (result == 0) prno++;
            else return result;
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.result[port][slot] = result;
            return result == 0 ? 0 : result;
        }
        break;
    }

    return prno;
}

static int _fsmc_InfoErrMess(int result)
{
    int port;
    int slot;




    port = __MCMNG.portno;
    slot = __MCMNG.slotno;

    if (result >= 0)
    {

        if (__MCMNG.format[port][slot] == 0)
        {





            return __MCMNG.type[port][slot] == MC_TYPE_PDA ? 1 : MC_MSG_NO_FORMAT;




        }





        else
        {
            return __MCMNG.type[port][slot] == MC_TYPE_PDA;
        }
    }





    else if (result == -1)
    {






        return __MCMNG.type[port][slot] == MC_TYPE_PDA ? 1 : MC_MSG_CHANGED;
    }




    else if (result == -2)
    {





        return __MCMNG.type[port][slot] == MC_TYPE_PDA ? 1 : MC_MSG_NO_FORMAT_2;
    }







    else if (result < -10 || result == -5)
    {

        return 1; }
    else
    {
        return 100; }
}








static void _fsmc_OpenErrMess(int result)
{
    if (result >= 0)
        __MCMNG.messno = MC_MSG_NONE;
    else if (result == -2)
        __MCMNG.messno = MC_MSG_NO_FORMAT;
    else if (result == -3)
        __MCMNG.messno = 30;
    else if (result == -4)
        __MCMNG.messno = 100;
    else if (result == -5)
        __MCMNG.messno = 100;
    else if (result == -7)
        __MCMNG.messno = 100;
    else if (result < -10)
        __MCMNG.messno = 1;
    else
        __MCMNG.messno = 100;

}








































static unsigned int _fsmc_SetWriteData(unsigned int *pwtofs)
{ int remain; int wsiz; int wtsiz; unsigned char chk; unsigned char *pbuff; unsigned int buffsize;
    unsigned int wtofs;
    int i;
    int j;
    int num;
    int total;
    total = 0;

    if (s_pWkBuff)
    {
        pbuff = s_pWkBuff;
        buffsize = s_WkKByte * 1024;
        /* the last kilobyte is left for the end mark */ num = s_WkKByte - 1;
    }
    else
    {
        pbuff = rddata;
        buffsize = sizeof(rddata);
        num = 1;
    }
    memset(pbuff, 0, buffsize);
    wtofs = *pwtofs;


    for (i = 0; i < num; i++)
    {
        remain = __MCMNG.dataui - wtofs;

        if (wtofs == 0)
        {
            if (remain >= MC_FIRST_MAX) remain = MC_FIRST_MAX;
            *(unsigned int *)pbuff = __MCMNG.dataui;
            wtsiz = 4;
        }

        else
        {
            if (remain >= MC_BLOCK_MAX) remain = MC_BLOCK_MAX;
            wtsiz = 0;
        }
        wsiz = remain + wtsiz;

        chk = 0;
        if (remain != 0)
        {
            memcpy(pbuff + wtsiz, (unsigned char *)__MCMNG.datahdc + wtofs, remain);
            for (j = 0; j < remain; j++)
            {
                chk += (unsigned char)~pbuff[wtsiz + j];
            }
            pbuff[wsiz++] = chk;
        }


        if (wtofs == 0)
        {
            if (remain < MC_FIRST_MAX)
            {
                pbuff[wsiz++] = 1;
                wtofs++;
                i = num;
            }
        }

        else
        {
            if (remain < MC_BLOCK_MAX)
            {
                pbuff[wsiz++] = 1;
                wtofs++;
                i = num;
            }
        }

        wtofs += remain;
        if (wsiz & 31)
        {
            wsiz = (wsiz & ~31) + 32;
        }


        total += wsiz;

        pbuff += wsiz;
    }
    *pwtofs = wtofs;

    return total;
}















static int _fsmc_GetReadData(int *prdofs, int datasize)
{
    unsigned char chk;
    int remain;
    int readmax;
    unsigned char *pbuff;
    int i;
    int j;
    int num;
    int rdofs;
    if (s_pWkBuff)
    {
        pbuff = s_pWkBuff;

        num = s_WkKByte;
    }
    else
    {
        pbuff = rddata;

        num = 1;
    }
    rdofs = *prdofs;


    for (i = 0; i < num; i++)
    {
        readmax = MC_BLOCK_MAX;

        if (rdofs == 0) readmax -= 4;
        remain = datasize - rdofs;

        if (remain > readmax) remain = readmax;


        if (remain != 0)
        {

            chk = 0;
            for (j = 0; j < remain; j++)
            {
                chk += (unsigned char)~pbuff[j];
            }

            if (chk != pbuff[remain])
            {
                return -1;
            }


            if (datasize > __MCMNG.dataui) {
                remain = __MCMNG.dataui - rdofs; }
            else
            { remain = datasize - rdofs; }
            if (remain > readmax) remain = readmax;

            memcpy((unsigned char *)__MCMNG.datahd + rdofs, pbuff, remain);


            if (remain < readmax)
            {
                return 1;
            }
        }
        rdofs += remain;
        pbuff += remain + 1;
    }
    *prdofs = rdofs;

    return 0;
}

static unsigned int _fsmc_GetFileSize(unsigned int size) /* derived name */
{
    unsigned int total = size + 6;
    int remain = size;

    remain -= MC_FIRST_MAX;
    if (remain > 0)
        total += (remain + MC_BLOCK_MAX - 1) / MC_BLOCK_MAX;

    return total;
}

/* the same, in the units of 32 bytes the file is written in */
static unsigned int _fsmc_GetAlignSize(unsigned int size) /* derived name */
{
    return ALIGN32(_fsmc_GetFileSize(size));
}


static int fsmc_GetFileInfoFunc(void)
{ int result; int port;
    int slot;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;

    switch (__MCMNG.transno)
    {

    case 0:
        __MCMNG.count = 0;
        __MCMNG.transno++;
        /* fall through */

    case 1:

        if (sceMcGetInfo(port, slot, &__MCMNG.type[port][slot], &__MCMNG.free[port][slot],
                         &__MCMNG.format[port][slot]))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 100;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.result[port][slot] = result;

            if (result < 0)
            {

                if (result >= -10 || __MCMNG.count == MC_RETRY_MAX) {
                    __MCMNG.messno = _fsmc_InfoErrMess(result);
                    return -10;
                }
            }
            else
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = _fsmc_InfoErrMess(result);


                return __MCMNG.messno == MC_MSG_NONE ? 1 : -10;





            }
            __MCMNG.count++;
            __MCMNG.transno--; }
        break;

    default:
        if (sceMcSync(1, 0, &result)) {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 100;
            return -10; }
        break; }
    return 0;
}











static int fsmc_GetDirFunc(void)
{
    int result;
    int port;
    int slot;




    port = __MCMNG.portno;
    slot = __MCMNG.slotno;


    switch (__MCMNG.transno)
    {

    case 0:
        __MCMNG.count = 0;
        __MCMNG.transno++;
        break;

    case 1:
        if (sceMcGetDir(port, slot, __MCMNG.name, __MCMNG.dataui, __MCMNG.dataui2, __MCMNG.table))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 100;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result)) {
            if (result >= 0)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = MC_MSG_NONE;
                __MCMNG.getdir = result;
                return 1;
            }



            if (__MCMNG.count == MC_RETRY_MAX)
            {
                if (result == -2)
                    __MCMNG.messno = MC_MSG_NO_FORMAT;


                else
                    __MCMNG.messno = 100;
                return result;
            }

            __MCMNG.transno--;
            __MCMNG.count++; }
        break;

    default:
        if (sceMcSync(1, 0, &result)) {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 100;
            return -1; }
        break; }
    return 0;
}













static int fsmc_DataWriteFunc(void)
{ int result; int port; int slot; int flag; int frsize; int size; int wsiz;
    int entry;            /* derived name */
    unsigned char *pbuff; /* derived name */
    unsigned int num;     /* derived name */
    static unsigned int allsize;
    static int wtofs;
    static int wsize;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;






    switch (__MCMNG.transno)
    {

    case 0:
        s_WriteNum = 0;

        fd = 0;
        wtofs = 0;
        __MCMNG.transno++;
        __MCMNG.count = 0;
        wsize = 0;
        break;


    case 1:
        __MCMNG.errorno = _fsmc_GetInfo(port, slot, &__MCMNG.type[port][slot], &__MCMNG.free[port][slot], &__MCMNG.format[port][slot], __MCMNG.errorno);
        if (__MCMNG.errorno <= 0)
        {

            __MCMNG.messno = _fsmc_InfoErrMess(__MCMNG.errorno);
            if (__MCMNG.messno != MC_MSG_NONE) {
                __MCMNG.funcno = MC_FUNC_NONE;
                return -1;
            }
            __MCMNG.transno++; }
        break;


    case 2:
        if (__MCMNG.type[port][slot] != MC_TYPE_PS2)
        {








            __MCMNG.messno = 1;

            __MCMNG.funcno = MC_FUNC_NONE;
            return -4;
        }
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;


    case 3:
        if (sceMcGetDir(port, slot, __MCMNG.name, 0, 1, &flchk))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 100;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 4:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    if (result == -2)
                        __MCMNG.messno = MC_MSG_NO_FORMAT;
                    else if (result == -4)
                    {

                        flchk.FileSizeByte = 0;
                        __MCMNG.transno++;
                        break;
                    }
                    else
                        __MCMNG.messno = 100;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            if (result == 0)
            {
                flchk.FileSizeByte = 0;
            }
            __MCMNG.transno++; }
        break;




    case 5:
        frsize = (flchk.FileSizeByte + 1023) / 1024 + __MCMNG.free[port][slot];











        if (flchk.FileSizeByte == 0) {
            if (frsize < 3)
            {
                __MCMNG.messno = MC_MSG_LACKING;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -6;
            }
        }




        allsize = _fsmc_GetAlignSize(__MCMNG.dataui);














        size = (allsize + 1023) / 1024;
        if (flchk.FileSizeByte == 0)
            entry = 2;
        else
            entry = 0;







        if (frsize - entry < size)
        {
            __MCMNG.messno = MC_MSG_LACKING;
            __MCMNG.funcno = MC_FUNC_NONE;
            return -6;
        }


        __MCMNG.transno = 9;
        break;

    case 9:
        __MCMNG.count = 0;
        __MCMNG.transno++;
        /* fall through */

    case 10:
        flag = MC_OPEN_READWRITE;




        if (flchk.FileSizeByte == 0)
            flag |= MC_OPEN_CREATE;

        if (sceMcOpen(port, slot, __MCMNG.name, flag))
        {


            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 61;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 11:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    _fsmc_OpenErrMess(result);
                    if (__MCMNG.messno == 100)
                        __MCMNG.messno = 61;
                    __MCMNG.funcno = MC_FUNC_NONE;
                    return -5;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            fd = result;
            __MCMNG.count = 0;
            __MCMNG.transno++; }
        break;

    case 12:



        if (sceMcSeek(fd, allsize - 32, 0))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 61;

                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 13:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 61;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.transno++; }
        break;

    case 14:
        __MCMNG.count = 0;
        memset(rddata, 0, 32);
        __MCMNG.transno++;
        /* fall through */

    case 15:
        if (sceMcWrite(fd, rddata, 32))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 61;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 16:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX || result == -8)
                {
                    __MCMNG.messno = 61;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.transno++;
            __MCMNG.count = 0; }
        break;



    case 17:
        if (sceMcSeek(fd, 0, 0))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 61;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 18:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 61;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }

            __MCMNG.transno = 20;
        }


        break;


    case 19:
        if (!sceMcSync(1, 0, &result)) {
            break; }
        if (result < 0)
        {

            if (__MCMNG.count == MC_RETRY_MAX || result == -8)
            {

                __MCMNG.messno = 61;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            __MCMNG.transno = 21;
            break;
        }
        s_WriteNum += result;

        __MCMNG.count = 0;

        __MCMNG.transno++;
        /* fall through */
    case 20:
        if (__MCMNG.dataui >= wtofs)
        {
            wsiz = _fsmc_SetWriteData((unsigned int *)&wtofs);
            __MCMNG.transno++;
            __MCMNG.count = 0;
            wsize = wsiz;
        }

        else
        {
            __MCMNG.transno = 22;
            break;
        }
        /* fall through */

    case 21:
        if (s_pWkBuff)
            pbuff = s_pWkBuff;
        else
            pbuff = rddata;
        num = wsize;
        if (sceMcWrite(fd, pbuff, num))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 61;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno = 19;

        break;











































































































    case 22:
        if (sceMcClose(fd))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.messno = 61;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 23:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 61;
                    return -8;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.messno = MC_MSG_SAVE_OK;
            return 1;
        }
        break;

    case MC_TRANS_ERROR:

        if (sceMcSync(1, 0, &result))
        {
            if (fd < 0)
            {
                __MCMNG.messno = 61;
                __MCMNG.funcno = MC_FUNC_NONE;
                return __MCMNG.errorno < 0 ? __MCMNG.errorno : -999;
            }

            __MCMNG.transno++;
            __MCMNG.count = 0; }
        break;

    case 101:
        if (sceMcClose(fd))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.messno = 61;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -999;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 102:
        if (sceMcSync(1, 0, &result))
        {

            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return __MCMNG.errorno < 0 ? __MCMNG.errorno : -999; }
        break;
    }

    return 0;
}











static int fsmc_DataReadFunc(void)
{ int result; int port; int slot; int ret;
    unsigned char *pbuff;
    int size;
    static int rdofs;
    static int datasize;
    static int wtchk;
    static int allsize;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;





    switch (__MCMNG.transno)
    {

    case 0:
        s_ReadNum = 0;

        fd = -1;
        __MCMNG.transno++;
        __MCMNG.count = 0;
        rdofs = 0;
        /* fall through */

    case 1:
        __MCMNG.errorno = _fsmc_GetInfo(port, slot, &__MCMNG.type[port][slot], &__MCMNG.free[port][slot], &__MCMNG.format[port][slot], __MCMNG.errorno);
        if (__MCMNG.errorno <= 0)
        {

            __MCMNG.messno = _fsmc_InfoErrMess(__MCMNG.errorno);
            if (__MCMNG.messno != MC_MSG_NONE) {
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }

            if (__MCMNG.type[port][slot] != MC_TYPE_PS2)
            {







                __MCMNG.messno = 1;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }
            __MCMNG.transno++;
            __MCMNG.count = 0; }
        break;

    case 2:
        if (sceMcOpen(port, slot, __MCMNG.name, MC_OPEN_READ))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 71;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 3:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    _fsmc_OpenErrMess(result);
                    if (__MCMNG.messno == 100)
                        __MCMNG.messno = 71;
                    __MCMNG.funcno = MC_FUNC_NONE;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            fd = result;
            __MCMNG.transno++;
            __MCMNG.count = 0; }
        break;


    case 4:
        if (sceMcRead(fd, &datasize, 4))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 71;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 5:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 71;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.transno--;
                __MCMNG.count++;
                break;
            }
            __MCMNG.transno++; }
        break;





    case 6:
        allsize = _fsmc_GetFileSize(datasize);










        wtchk = allsize - 1;

        allsize = ALIGN32(allsize);
        wtchk -= allsize - 32;

        __MCMNG.count = 0;
        __MCMNG.transno++;
        break;


    case 7:

        if (sceMcSeek(fd, allsize - 32, 0))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 71;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 8:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 71;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.transno++;
            __MCMNG.count = 0; }
        break;


    case 9:
        if (sceMcRead(fd, rddata, 32))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 71;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 10:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 71;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            if (rddata[wtchk] != 1)
            {
                __MCMNG.messno = 71;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.transno++;
            __MCMNG.count = 0; }
        break;





    case 11:
        if (sceMcSeek(fd, 4, 0))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 71;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 12:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 71;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }

            __MCMNG.transno = 14;



            memset(rddata, 0, 1024);
            __MCMNG.count = 0; }
        break;



    case 13:
        if (!sceMcSync(1, 0, &result)) { break; }
        if (result < 0)
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                if (result == -2)
                    __MCMNG.messno = MC_MSG_NO_FORMAT;
                else if (result < -10)
                    __MCMNG.messno = 1;
                else
                    __MCMNG.messno = 71;
                __MCMNG.errorno = result;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            __MCMNG.transno++;
            break;
        }
        s_ReadNum += result;




        ret = _fsmc_GetReadData(&rdofs, datasize);

        if (ret < 0)
        {
            __MCMNG.errorno = -399;
            __MCMNG.messno = 71;
            __MCMNG.transno = MC_TRANS_ERROR;
            break;
        }

        if (ret > 0)
        {
            __MCMNG.transno = 15;
            break;
        }

        __MCMNG.transno++;
        __MCMNG.count = 0;
        /* fall through */

    case 14:




        if (s_pWkBuff)
        {
            pbuff = s_pWkBuff;
            size = s_WkKByte * 1024;
        }
        else
        {
            pbuff = rddata;
            size = 1024;
        }

        memset(pbuff, 0, size);

        if (rdofs == 0) size -= 4;

        if (sceMcRead(fd, pbuff, size))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 71;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }

        __MCMNG.transno = 13;
        break;







































































































    case 15:
        __MCMNG.count = 0;
        __MCMNG.transno++;
        break;

    case 16:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 71;
                return -100;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 17:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.funcno = MC_FUNC_NONE;
                    __MCMNG.messno = 71;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = MC_MSG_LOAD_OK;
            return 1;
        }
        break;
    case MC_TRANS_ERROR:
        if (fd < 0)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            return -100;
        }
        __MCMNG.count = 0;
        __MCMNG.transno++;
        break;

    case 101:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.messno = 71;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 102:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.funcno = MC_FUNC_NONE;

            return -200; }
        break; }

    return 0;
}













static int fsmc_IconWriteFunc(void)
{ int result; int port;
    int slot;
    int flag;
    int frsize;
    int entry; /* derived name: kilobytes a new file takes in the directory */
    static int wtofs;
    static int wtsize;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;





    switch (__MCMNG.transno)
    {

    case 0:
        s_WriteNum = 0;

        fd = 0;
        wtofs = 0;
        __MCMNG.transno++;
        break;

    case 1:
        __MCMNG.errorno = _fsmc_GetInfo(port, slot, &__MCMNG.type[port][slot], &__MCMNG.free[port][slot], &__MCMNG.format[port][slot], __MCMNG.errorno);
        if (__MCMNG.errorno <= 0)
        {

            __MCMNG.messno = _fsmc_InfoErrMess(__MCMNG.errorno);
            if (__MCMNG.messno != MC_MSG_NONE)
            {
                if (__MCMNG.messno == 100)
                    __MCMNG.messno = 61;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }

            __MCMNG.transno++; }
        break;


    case 2:
        if (__MCMNG.type[port][slot] != MC_TYPE_PS2)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return -4;
        }
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;


    case 3:
        if (sceMcGetDir(port, slot, __MCMNG.name, 0, 1, &flchk))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 100;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 4:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    if (result == -2)
                        __MCMNG.messno = MC_MSG_NO_FORMAT;
                    else if (result == -4)
                    {

                        flchk.FileSizeByte = 0;
                        __MCMNG.transno++;
                        break;
                    }
                    else
                        __MCMNG.messno = 100;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            if (result == 0)
            {
                flchk.FileSizeByte = 0;
            }
            __MCMNG.transno++; }
        break;




    case 5:
        frsize = (flchk.FileSizeByte + 1023) / 1024 + __MCMNG.free[port][slot];










        if (flchk.FileSizeByte == 0) {
            if (frsize < 3)
            {
                __MCMNG.messno = MC_MSG_LACKING;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -6;
            }
        }









        if (flchk.FileSizeByte == 0)
            entry = 2;
        else
            entry = 0;
        if (frsize - entry < (__MCMNG.dataui + 1023) / 1024)
        {
            __MCMNG.messno = 61;
            __MCMNG.funcno = MC_FUNC_NONE;
            return -101;
        }


        __MCMNG.count = 0;
        __MCMNG.transno = 8;
        break;





    case 8:
        flag = MC_OPEN_READWRITE;
        if (flchk.FileSizeByte == 0)
            flag |= MC_OPEN_CREATE;

        if (sceMcOpen(port, slot, __MCMNG.name, flag))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 61;
                return -11;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 9:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    _fsmc_OpenErrMess(result);
                    if (__MCMNG.messno == 100)
                        __MCMNG.messno = 61;
                    __MCMNG.errorno = -1;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            fd = result;
            __MCMNG.transno++; }
        break;

    case 10:


        wtsize = __MCMNG.dataui - wtofs;





        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 11:
        if (sceMcWrite(fd, (unsigned char *)__MCMNG.datahdc + wtofs, wtsize))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.errorno = -1;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 12:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX || result == -8)
                {
                    __MCMNG.errorno = -1;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            s_WriteNum += result;

            wtofs += result;
            __MCMNG.count = 0;
            if (wtofs >= __MCMNG.dataui)
                __MCMNG.transno++;
            else
                __MCMNG.transno = 10; }
        break;

    case 13:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.errorno = -1;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 14:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 61;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.messno = MC_MSG_SAVE_OK;
            return 1;
        }
        break;
    case MC_TRANS_ERROR:

        if (fd < 0)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return -999;
        }
        __MCMNG.count = 0;
        __MCMNG.transno++;
        break;


    case 101:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 61;
                return -999;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 102:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return -999; }
        break;
    }
    return 0;
}














static int fsmc_IconWriteFileFunc(void)
{ int result; int port; int slot; int flag;
    int frsize;
    unsigned char hostName[64];
    static int src;
    static int size;
    static int allsize;
    static int wtsize;
    int entry; /* derived name: kilobytes a new file takes in the directory */
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;






    switch (__MCMNG.transno)
    {
    case 0:

        fd = 0;
        allsize = 0;
        wtsize = 0;
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 1:
        __MCMNG.errorno = _fsmc_GetInfo(port, slot, &__MCMNG.type[port][slot], &__MCMNG.free[port][slot], &__MCMNG.format[port][slot], __MCMNG.errorno);
        if (__MCMNG.errorno <= 0)
        {

            __MCMNG.messno = _fsmc_InfoErrMess(__MCMNG.errorno);
            if (__MCMNG.messno != MC_MSG_NONE)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }
            __MCMNG.transno++; }
        break;


    case 2:
        if (__MCMNG.type[port][slot] != MC_TYPE_PS2)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return -4;
        }
        __MCMNG.transno++;
        break;


    case 3:
        if (sceMcGetDir(port, slot, __MCMNG.name, 0, 1, &flchk))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 100;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 4:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    if (result == -2)
                        __MCMNG.messno = MC_MSG_NO_FORMAT;
                    else if (result == -4)
                    {

                        flchk.FileSizeByte = 0;
                        __MCMNG.transno++;
                        break;
                    }
                    else
                        __MCMNG.messno = 100;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            if (result == 0)
            {
                flchk.FileSizeByte = 0;
            }
            __MCMNG.transno++; }
        break;




    case 5:
        frsize = (flchk.FileSizeByte + 1023) / 1024 + __MCMNG.free[port][slot];











        if (flchk.FileSizeByte == 0) {
            if (frsize < 3)
            {
                __MCMNG.messno = MC_MSG_LACKING;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -6;
            }
        }



        strcpy((char *)hostName, __MCMNG.name2);
        src = sceOpen((char *)hostName, 1);
        if (src < 0)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return src;
        }

        if (__MCMNG.dataui2) {
            allsize = __MCMNG.dataui2; }
        else
        {
            allsize = sceLseek(src, 0, 2);


            sceLseek(src, 0, 0);
        }







        if (flchk.FileSizeByte == 0)
            entry = 2;
        else
            entry = 0;
        if (frsize - entry < (allsize + 1023) / 1024)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return -101;
        }


        __MCMNG.count = 0;
        __MCMNG.transno = 8;
        break;





    case 8:
        flag = MC_OPEN_READWRITE;
        if (flchk.FileSizeByte == 0)
            flag |= MC_OPEN_CREATE;

        if (sceMcOpen(port, slot, __MCMNG.name, flag))
        {

            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 61;
                return -11;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 9:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    _fsmc_OpenErrMess(result);
                    if (__MCMNG.messno == 100)
                        __MCMNG.messno = 61;
                    __MCMNG.errorno = -1;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.transno--;
                __MCMNG.count++;
                break;
            }
            fd = result;
            __MCMNG.transno++; }
        break;

    case 10:
        size = sceRead(src, rddata, 1024);
        if (size <= 0)
        {
            __MCMNG.transno = 13;
            break;
        }
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 11:
        if (sceMcWrite(fd, rddata, size))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.errorno = -1;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 12:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {

                if (__MCMNG.count == MC_RETRY_MAX || result == -8)
                {
                    __MCMNG.errorno = -1;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            wtsize += size;
            __MCMNG.count = 0;
            if (allsize > wtsize)
                __MCMNG.transno -= 2;
            else
                __MCMNG.transno++; }
        break;

    case 13:
        sceClose(src);
        __MCMNG.transno++;
        break;

    case 14:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.errorno = -1;
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 15:
        if (sceMcSync(1, 0, &result))
        {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.funcno = MC_FUNC_NONE;
                    __MCMNG.messno = 61;
                    return result;
                }
                __MCMNG.transno--;
                __MCMNG.count++;
                break;
            }
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = MC_MSG_SAVE_OK;
            return 1;
        }
        break;
    case MC_TRANS_ERROR:

        if (src)
            sceClose(src);
        if (fd < 0)
        {
            __MCMNG.messno = 61;
            __MCMNG.funcno = MC_FUNC_NONE;
            return -999;
        }
        __MCMNG.count = 0;
        break;

    case 101:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.messno = 61;
                __MCMNG.funcno = MC_FUNC_NONE;
                return -999;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 102:
        if (sceMcSync(1, 0, &result))
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 61;
            return -999; }
        break; }
    return 0;
}














static int fsmc_IconReadFunc(void)
{
    int result;
    int port;
    int slot;
    static int rdofs;

    port = __MCMNG.portno;
    slot = __MCMNG.slotno;


    switch (__MCMNG.transno)
    {
    case 0:
        s_ReadNum = 0;

        fd = 0;
        rdofs = 0;
        __MCMNG.transno++;
        __MCMNG.count = 0;
        /* fall through */


    case 1:
        __MCMNG.errorno = _fsmc_GetInfo(port, slot, &__MCMNG.type[port][slot], &__MCMNG.free[port][slot], &__MCMNG.format[port][slot], __MCMNG.errorno);
        if (__MCMNG.errorno <= 0)
        {

            __MCMNG.messno = _fsmc_InfoErrMess(__MCMNG.errorno);
            if (__MCMNG.messno != MC_MSG_NONE) {
                __MCMNG.funcno = MC_FUNC_NONE;
                return -10;
            }


            if (__MCMNG.type[port][slot] != MC_TYPE_PS2) {
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.transno++; }
        break;

    case 2:
        if (sceMcOpen(port, slot, __MCMNG.name, MC_OPEN_READ))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;


    case 3:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {

                    _fsmc_OpenErrMess(result);
                    if (__MCMNG.messno == 100)
                        __MCMNG.messno = 71;
                    __MCMNG.errorno = -1;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    __MCMNG.funcno = MC_FUNC_NONE;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            fd = result;
            __MCMNG.transno++; }
        break;



    case 4:
        __MCMNG.count = 0;
        __MCMNG.transno++;
        break;

    case 5:
        if (sceMcRead(fd, (unsigned char *)__MCMNG.datahd + rdofs, __MCMNG.dataui - rdofs))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.transno = MC_TRANS_ERROR;
                break;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 6:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.errorno = result;
                    __MCMNG.transno = MC_TRANS_ERROR;
                    break;
                }
                __MCMNG.transno--;
                __MCMNG.count++;
                break;
            }
            s_ReadNum += result;

            rdofs += result;
            __MCMNG.count = 0;
            if (rdofs >= __MCMNG.dataui)
                __MCMNG.transno++;
            else
                __MCMNG.transno = 4; }
        break;



























































    case 7:
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 8:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 71;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 9:
        if (sceMcSync(1, 0, &result)) {
            __MCMNG.funcno = MC_FUNC_NONE;
            if (result < 0) {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    __MCMNG.messno = 71;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            __MCMNG.messno = MC_MSG_LOAD_OK;
            return 1;
        }
        break;
    case MC_TRANS_ERROR:
        if (fd < 0)
        {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 71;
            return __MCMNG.errorno;
        }
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 101:
        if (sceMcClose(fd))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 71;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 102:
        if (sceMcSync(1, 0, &result)) {
            __MCMNG.funcno = MC_FUNC_NONE;
            __MCMNG.messno = 71;
            return -100; }
        break;
    }
    return 0;
}











static int fsmc_FormatFunc(void)
{ int result; int port;
    int slot;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;

    switch (__MCMNG.transno)
    {
    case 0:
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 1:
        if (sceMcFormat(port, slot))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 50;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result)) {
            if (result == 0) {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = MC_MSG_FORMAT_OK;
                return 1;
            }


            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 50;
                return result;
            }
            __MCMNG.count++;
            __MCMNG.transno--;
        }
        break;
    }
    return 0;
}











static int fsmc_UnFormatFunc(void)
{ int result; int port;
    int slot;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;

    switch (__MCMNG.transno)
    {
    case 0:
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 1:
        if (sceMcUnformat(port, slot))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 55;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result)) {
            if (result == 0) {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 57;
                return 1;
            }


            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 55;
                return result;
            }
            __MCMNG.count++;
            __MCMNG.transno--;
        }
        break;
    }
    return 0;
}











static int fsmc_ChDirFunc(void)
{
    int result;
    int port;
    int slot;


    port = __MCMNG.portno;
    slot = __MCMNG.slotno;
    switch (__MCMNG.transno)
    {
    case 0:
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 1:
        if (sceMcChdir(port, slot, __MCMNG.name, __MCMNG.name2))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 100;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result)) {
            if (result == 0)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = MC_MSG_NONE;
                return 1;
            }


            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.funcno = MC_FUNC_NONE;
                switch (result)
                {
                case -2:
                    __MCMNG.messno = MC_MSG_NO_FORMAT;
                    break;

                default:
                    __MCMNG.messno = 100;
                    break;
                }
                return result;
            }
            __MCMNG.count++;
            __MCMNG.transno--;
        }
        break;
    }
    return 0;
}











static int fsmc_MkDirFunc(void)
{
    int result;
    int port;
    int slot;

    port = __MCMNG.portno;
    slot = __MCMNG.slotno;
    switch (__MCMNG.transno)
    {
    case 0:
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 1:
        if (sceMcMkdir(port, slot, __MCMNG.name))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 100;
                return -10;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result)) {
            if (result == 0)
            {
                __MCMNG.messno = MC_MSG_NONE;
                __MCMNG.funcno = MC_FUNC_NONE;
                return 1;
            }


            if (__MCMNG.count == MC_RETRY_MAX)
            {
                __MCMNG.messno = 100;
                __MCMNG.funcno = MC_FUNC_NONE;
                return result;
            }
            __MCMNG.count++;
            __MCMNG.transno--;
        }
        break;
    }
    return 0;
}











static int fsmc_FileChkFunc(void)
{
    int result;
    int port;
    int slot;
    port = __MCMNG.portno;
    slot = __MCMNG.slotno;

    switch (__MCMNG.transno)
    {
    case 0:
        __MCMNG.transno++;
        __MCMNG.count = 0;
        break;

    case 1:
        if (sceMcGetDir(port, slot, __MCMNG.name, 0, 1, &flchk))
        {
            if (__MCMNG.count == MC_RETRY_MAX)
            {

                __MCMNG.funcno = MC_FUNC_NONE;
                __MCMNG.messno = 100;
                return -1;
            }
            __MCMNG.count++;
            break;
        }
        __MCMNG.transno++;
        break;

    case 2:
        if (sceMcSync(1, 0, &result)) {
            if (result < 0)
            {
                if (__MCMNG.count == MC_RETRY_MAX)
                {
                    if (result == -2)
                        __MCMNG.messno = MC_MSG_NO_FORMAT;


                    else
                        __MCMNG.messno = 100;
                    return result;
                }
                __MCMNG.count++;
                __MCMNG.transno--;
                break;
            }
            if (result > 0)
            {
                __MCMNG.messno = 46;
            }
            if (result == 0)
            {
                __MCMNG.messno = 45;
            }
            __MCMNG.funcno = MC_FUNC_NONE;
            return 1; }
        break; }
    return 0;
}
























int fsmc_GetFileInfo(int port, int slot)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;


    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;
    __MCMNG.funcno = MC_FUNC_FILEINFO;
    __MCMNG.transno = 0;

    __MCMNG.portno = port;
    __MCMNG.slotno = slot;
    return 0;
}
















int fsmc_GetDir(int port, int slot, char *name, unsigned int mode, unsigned int maxent,
                sceMcTblGetDir *table)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;


    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;

    __MCMNG.funcno = MC_FUNC_GETDIR;
    __MCMNG.transno = 0;

    __MCMNG.portno = port;
    __MCMNG.slotno = slot;
    __MCMNG.name = name;
    __MCMNG.dataui = mode;
    __MCMNG.dataui2 = maxent;
    __MCMNG.table = table;

    return 0;
}


















int fsmc_DataWrite(int port, int slot, char *fname, void *dthead, unsigned int size)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;

    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;

    __MCMNG.funcno = MC_FUNC_DATAWRITE;
    __MCMNG.transno = 0;
    __MCMNG.errorno = 0;

    __MCMNG.portno = port;
    __MCMNG.slotno = slot;
    __MCMNG.name = fname;
    __MCMNG.datahdc = dthead;
    __MCMNG.dataui = size;

    __MCMNG.messno = 60;
    return 0;
}

















int fsmc_DataRead(int port, int slot, char *fname, void *dthead, unsigned int size)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;

    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;

    __MCMNG.funcno = MC_FUNC_DATAREAD;
    __MCMNG.errorno = 0;
    __MCMNG.transno = 0;


    __MCMNG.portno = port;
    __MCMNG.slotno = slot;
    __MCMNG.name = fname;
    __MCMNG.datahd = dthead;
    __MCMNG.dataui = size;

    __MCMNG.messno = 70;
    return 0;
}

















int fsmc_IconWrite(int port, int slot, char *fname, void *dthead, unsigned int size)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;

    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;

    __MCMNG.funcno = MC_FUNC_ICONWRITE;
    __MCMNG.errorno = 0;
    __MCMNG.transno = 0;


    __MCMNG.portno = port;
    __MCMNG.slotno = slot;
    __MCMNG.name = fname;
    __MCMNG.datahdc = dthead;
    __MCMNG.dataui = size;
    __MCMNG.messno = 60;
    return 0;
}


































































































int fsmc_Format(int port, int slot)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;

    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;

    __MCMNG.funcno = MC_FUNC_FORMAT;
    __MCMNG.transno = 0;

    __MCMNG.portno = port;
    __MCMNG.slotno = slot;

    __MCMNG.messno = 51;
    return 0;
}













































































int fsmc_MkDir(int port, int slot, char *dirname)
{
    if (__MCMNG.funcno != MC_FUNC_NONE)
        return 1;

    if (port > 2 || port < 0)
        return -1;
    if (slot > 4 || slot < 0)
        return -1;

    __MCMNG.funcno = MC_FUNC_MKDIR;
    __MCMNG.transno = 0;

    __MCMNG.slotno = slot;
    __MCMNG.portno = port;
    __MCMNG.name = dirname;
    return 0;
}









































int fsmc_FuncCheck(void)
{
    int result;
    switch (__MCMNG.funcno)
    {
    case MC_FUNC_FILEINFO:
        result = fsmc_GetFileInfoFunc();
        break;
    case MC_FUNC_GETDIR:
        result = fsmc_GetDirFunc();
        break;
    case MC_FUNC_DATAWRITE:
        result = fsmc_DataWriteFunc();
        break;
    case MC_FUNC_DATAREAD:
        result = fsmc_DataReadFunc();
        break;
    case MC_FUNC_ICONWRITE:
        result = fsmc_IconWriteFunc();
        break;
    case MC_FUNC_ICONWRITEFILE:
        result = fsmc_IconWriteFileFunc();
        break;
    case MC_FUNC_FORMAT:
        result = fsmc_FormatFunc();
        break;
    case MC_FUNC_CHDIR:
        result = fsmc_ChDirFunc();
        break;
    case MC_FUNC_MKDIR:
        result = fsmc_MkDirFunc();
        break;
    case MC_FUNC_ICONREAD:
        result = fsmc_IconReadFunc();
        break;
    case MC_FUNC_FILECHK:
        result = fsmc_FileChkFunc();
        break;
    case MC_FUNC_UNFORMAT:
        result = fsmc_UnFormatFunc();
        break;
    case MC_FUNC_NONE:
        return 0;
    default:
        result = -1;
        break;
    }


    if (result < 0)
    {
        result = -__MCMNG.funcno;
        __MCMNG.funcno = MC_FUNC_NONE;
        __MCMNG.transno = 0;
        return result == 0 ? -100 : result;
    }


    if (result > 0)
    {
        __MCMNG.funcno = MC_FUNC_NONE;
        __MCMNG.transno = 0;
        return 0;
    }

    return __MCMNG.funcno;
}

































































































int fsmc_Init(void)
{ int ret;
    int i;
    ret = sceMcInit();
    if (ret == 0)
    {

        __MCMNG.funcno = MC_FUNC_NONE;
        __MCMNG.transno = 0;
        for (i = 0; i < MC_SLOT_MAX; i++)
        {
            __MCMNG.result[0][i] = 0;
            __MCMNG.result[1][i] = 0;
        }
    }
    return ret;
}












































int fsmc_GetFreeMemory(int port, int slot)
{
    int remain;

    if (__MCMNG.free[port][slot] == 0 && __MCMNG.type[port][slot] == 0)
    {
        __MCMNG.messno = 1;
        return -1;
    }

    /* two kilobytes are left for the directory */
    remain = __MCMNG.free[port][slot] - 2;
    if (remain <= 0)
    {
        __MCMNG.messno = 30;
        remain = 0;
    }
    __MCMNG.messno = MC_MSG_NONE;
    return remain;
}












































int fsmc_GetDirPoints(void)
{
    return __MCMNG.getdir;
}







int fsmc_MessageCheck(void)
{
    return __MCMNG.messno;
}
