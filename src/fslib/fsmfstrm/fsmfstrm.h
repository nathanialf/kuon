/*
 * fsmfstrm.h: declarations of fsmfstrm.c (name, types, members and macros derived).
 */
#pragma once

#include "sce/libcdvd.h"

void fsmfstrm_Init(void);
int fsmfstrm_ThreadInit(void *pStack, int iStackSize, int iPriority);
void fsmfstrm_DmaInit(void);
int fsmfstrm_AllocDmaBuffer(int iSize);
int fsmfstrm_AllocStream(int iSize);
int fsmfstrm_AllocStreamBuffer(int iIndex, void *pBuffer, int iSize, int iIsAutoRead);
int fsmfstrm_FreeStreamBuffer(int iIndex);
int fsmfstrm_AttachSector(int iIndex, int iSector, int iSize, unsigned short usAttr);
int fsmfstrm_DetachFileSector(int iIndex);
int fsmfstrm_SetReloadSize(int iIndex, int iSize);
int fsmfstrm_SetReadStart(int iIndex, int iIsStart);
int fsmfstrm_SetReadPacketSize(int iSize);
int fsmfstrm_SetCdRMode(int iIndex, CdRMode *pMode);
int fsmfstrm_DmaReadSyncBlock(int iIndex, int iIsWait);
int fsmfstrm_GetIopIndex(int iIndex);
void *fsmfstrm_SetReadEndCallBack(void (*pFunc)(int));
void *fsmfstrm_SetReadErrorCallBack(void (*pFunc)(int, int));

int fsmfstrm_CallRpcStruct(int iCmd, int iIsBlock, int iSend, int iRecv, void *pStruct);
int fsmfstrm_CallRpc(int iCmd, int iIsBlock, ...);
