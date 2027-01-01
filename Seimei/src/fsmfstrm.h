/*
 * fsmfstrm.h (header name derived)
 *
 * The entry points of the multi-file stream driver the game calls. The image
 * holds no debug record for the driver; the parameters are read from its callers.
 */
#pragma once

#include "sce/libcdvd.h"

void fsmfstrm_Init(void);
void fsmfstrm_ThreadInit(void *lpStack, int StackSize, int Priority);
void fsmfstrm_DmaInit(void);
void fsmfstrm_AllocDmaBuffer(int Size);
void fsmfstrm_SetReadEndCallBack(void (*lpFunc)(int StmIndex));
void fsmfstrm_SetReadErrorCallBack(void (*lpFunc)(int StmIndex, int Error));
void fsmfstrm_SetReadPacketSize(int Size);
int fsmfstrm_AllocStream(int Size);
void fsmfstrm_SetReloadSize(int StmIndex, int Size);
void fsmfstrm_SetCdRMode(int StmIndex, CdRMode *lpMode);
void fsmfstrm_AllocStreamBuffer(int StmIndex, void *lpBuf, int Size, int bAutoRead);
void fsmfstrm_FreeStreamBuffer(int StmIndex);
int fsmfstrm_AttachSector(int StmIndex, unsigned int lsn, int Size, int Mode);
void fsmfstrm_SetReadStart(int StmIndex, int bStart);
int fsmfstrm_DmaReadSyncBlock(int StmIndex, int bBlock);
void fsmfstrm_DetachFileSector(int StmIndex);
