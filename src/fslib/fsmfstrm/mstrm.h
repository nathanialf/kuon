/*
 * mstrm.h: declarations of mstrm.c (name, types, members and macros derived).
 */
#pragma once

#include "strm.h"

#define MSTRM_MAX 8

typedef struct {
    STRMINFO strm;
    short sNext;
    short sPrev;

    union {
        unsigned int uiFlag;

        struct {
            unsigned int bAutoRead : 1;
            unsigned int bAutoFree : 1;
        } bit;
    } u;
} MSTRMINFO;

typedef struct {
    int iReserve; /* cleared, never read */

    union {
        unsigned int uiFlag;

        struct {
            unsigned int bInit : 1;
        } bit;
    } u;

    short sFree;
    short sFreeNum;
    short sUsed;
    short sUsedNum;
} MSTRMMNG;

void mstrm_Init(void);
int mstrm_ThreadInit(void *pStack, int iStackSize, int iPriority);
int mstrm_CreateStream(void);
int mstrm_AllocIopStream(int iIndex, int iSize);
int mstrm_AllocStreamBuffer(int iIndex, void *pBuffer, int iSize, int iIsAutoRead);
int mstrm_DeleteStream(int iIndex);
int mstrm_FreeStreamBuffer(int iIndex);
int mstrm_AttachSector(int iIndex, int iSector, int iSize, unsigned short usAttr);
int mstrm_DetachFileSector(int iIndex);
int mstrm_SetReloadSize(int iIndex, int iSize);
int mstrm_SetReadStart(int iIndex, int iIsStart);
void mstrm_EndReading(int iIopIndex);
void mstrm_CheckReadError(int iIopIndex, int iError);
int mstrm_ReadSync(int iIndex, int iIsWait);
int mstrm_GetIopIndex(int iIndex);
void *mfstrm_SetReadEndCallBack(void (*pFunc)(int));
void *mfstrm_SetReadErrorCallBack(void (*pFunc)(int, int));
