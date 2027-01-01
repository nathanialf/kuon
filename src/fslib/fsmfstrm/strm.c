/*
 * strm.c: one stream: a sector range of the disc read block by block into a buffer.
 * The image has no debug record of this file: its name, its types, their members and its macros are derived.
 */
#include "strm.h"
#include "fsmfstrm.h"
#include "sbuf.h"
#include "sce/stdio.h"

void strm_InitInfo(STRMINFO *pStrm)
{
    if (pStrm == 0) {
        return;
    }
    pStrm->iFileSize = 0;
    pStrm->iReadPos = 0;
    pStrm->usAttr = STRM_ATTR_DEFAULT;
    pStrm->iStat = STRM_STAT_NONE;
    pStrm->u.uiFlag = 0;
    pStrm->pBuffer = 0;
    pStrm->iIopIndex = -1;
    pStrm->cName[0] = 0;
}

/* derived name: every call is expanded in place */
static int _strm_CallOpenSector(STRMINFO *pStrm, int iSector, int iSize, unsigned short usAttr)
{
    struct {
        int iIopIndex;
        int iSector;
        int iSize;
        int iAttr;
    } param = {0};

    param.iIopIndex = pStrm->iIopIndex;
    param.iSector = iSector;
    param.iSize = iSize;
    param.iAttr = usAttr;
    return fsmfstrm_CallRpcStruct(0x4000, 1, sizeof(param), sizeof(int), &param);
}

int strm_OpenSector(STRMINFO *pStrm, int iSector, int iSize, unsigned short usAttr)
{
    int iRet;

    if (pStrm == 0) {
        return 0;
    }
    if (pStrm->iStat == STRM_STAT_REQUEST || pStrm->iStat == STRM_STAT_READING ||
        pStrm->iStat == STRM_STAT_BUSY) {
        printf("%s : ERROR!!! ", __FUNCTION__);
        printf("処理中はアタッチできませんよ\n");
        return 0;
    }
    iRet = _strm_CallOpenSector(pStrm, iSector, iSize, usAttr);
    if (iRet != 0) {
        pStrm->iFileSize = iSize;
        pStrm->iReadPos = 0;
        pStrm->usAttr = usAttr;
        pStrm->u.bit.bOpen = 1;
        pStrm->u.bit.bEnd = 0;
        pStrm->iStat = STRM_STAT_NONE;
        sprintf(pStrm->cName, "[SECTOR] : %d, [SIZE] : %d", iSector, iSize);
        if (pStrm->pBuffer) {
            sbuf_ClearData(pStrm->pBuffer);
            pStrm->iStat = STRM_STAT_READY;
        }
    }
    return iRet;
}

int strm_Close(STRMINFO *pStrm)
{
    if (pStrm == 0) {
        return 0;
    }
    if (pStrm->iStat == STRM_STAT_CLOSE) {
        return 1;
    }
    if (pStrm->iStat == STRM_STAT_REQUEST || pStrm->iStat == STRM_STAT_READING ||
        pStrm->iStat == STRM_STAT_BUSY) {
        strm_ReadSync(pStrm, 1);
    }
    fsmfstrm_CallRpc(0x5000, 0, pStrm->iIopIndex);
    pStrm->iFileSize = 0;
    pStrm->iReadPos = 0;
    pStrm->u.bit.bEnd = 0;
    pStrm->iStat = STRM_STAT_CLOSE;
    pStrm->cName[0] = 0;
    return 1;
}

int strm_AttachStreamBuffer(STRMINFO *pStrm, void *pBuffer)
{
    if (pStrm == 0) {
        return 0;
    }
    if (pStrm->iStat == STRM_STAT_READY || pStrm->iStat == STRM_STAT_REQUEST ||
        pStrm->iStat == STRM_STAT_BUSY) {
        return 0;
    }
    pStrm->pBuffer = pBuffer;
    if (pStrm->u.bit.bOpen) {
        pStrm->iStat = STRM_STAT_READY;
    }
    return 1;
}

void strm_DetachStreamBuffer(STRMINFO *pStrm)
{
    if (pStrm == 0) {
        return;
    }
    if (pStrm->pBuffer == 0) {
        return;
    }
    if (pStrm->iStat == STRM_STAT_READY || pStrm->iStat == STRM_STAT_REQUEST ||
        pStrm->iStat == STRM_STAT_BUSY) {
        return;
    }
    pStrm->pBuffer = 0;
    pStrm->iStat = STRM_STAT_NONE;
}

int strm_Read(STRMINFO *pStrm, int iSize)
{
    READBLOCK block;
    int iReadSize;
    int iRet;

    if (pStrm == 0) {
        return 0;
    }
    if (iSize <= 0) {
        return 0;
    }
    if (pStrm->iStat == STRM_STAT_READING || pStrm->iStat == STRM_STAT_REQUEST) {
        return 0;
    }
    if (pStrm->u.bit.bEnd) {
        return 0;
    }
    if (!pStrm->u.bit.bOpen) {
        return 0;
    }
    if (iSize + pStrm->iReadPos > pStrm->iFileSize) {
        iSize = pStrm->iFileSize - pStrm->iReadPos;
    }
    block.iSize = iSize;
    if (sbuf_AllocReadBlock(pStrm->pBuffer, &block)) {
        iReadSize = block.iSize;
        if (iReadSize > iSize) {
            iReadSize = iSize;
        }
        pStrm->iStat = STRM_STAT_REQUEST;
        pStrm->iReadSize = iReadSize;
        iRet = fsmfstrm_CallRpc(0x100000, 1, pStrm->iIopIndex, (int)block.pAddr, iReadSize);
        if (iRet < 0) {
            sbuf_CancelReadBlock(pStrm->pBuffer);
            pStrm->iStat = STRM_STAT_WAIT;
            pStrm->iReadSize = 0;
        } else {
            pStrm->iStat = STRM_STAT_READING;
        }
        return iRet;
    }
    return 0;
}

void strm_EndReading(STRMINFO *pStrm)
{
    if (pStrm == 0) {
        return;
    }
    if (pStrm->iStat == STRM_STAT_REQUEST || pStrm->iStat == STRM_STAT_READING) {
        pStrm->iReadPos += pStrm->iReadSize;
        pStrm->iReadSize = 0;
        if (pStrm->iReadPos >= pStrm->iFileSize) {
            pStrm->u.bit.bEnd = 1;
            pStrm->iStat = STRM_STAT_END;
        } else {
            pStrm->iStat = STRM_STAT_WAIT;
        }
        sbuf_FreeReadBlock(pStrm->pBuffer);
    }
}

int strm_ReadSync(STRMINFO *pStrm, int iIsWait)
{
    if (pStrm == 0) {
        return 0;
    }
    return sbuf_SyncReadBlock(pStrm->pBuffer, iIsWait);
}

int strm_RequiredReading(STRMINFO *pStrm)
{
    if (pStrm == 0) {
        return 0;
    }
    return sbuf_RequiredRead(pStrm->pBuffer);
}

int strm_SetReloadSize(STRMINFO *pStrm, int iSize)
{
    if (pStrm == 0) {
        return 0;
    }
    return fsmfstrm_CallRpc(0xa000, 1, pStrm->iIopIndex, iSize);
}

int strm_SetReadStart(STRMINFO *pStrm, int iIsStart)
{
    if (pStrm == 0) {
        return 0;
    }
    return fsmfstrm_CallRpc(0xb000, 1, pStrm->iIopIndex, iIsStart);
}
