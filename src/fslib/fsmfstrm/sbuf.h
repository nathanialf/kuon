/*
 * sbuf.h: declarations of sbuf.c (name, types, members and macros derived).
 */
#pragma once

#define SBUF_MAX 8

typedef struct {
    unsigned char *pTop;
    unsigned char *pRead;
    unsigned char *pWrite;
    int iSize;
    int iFill;
    unsigned char *pReserve;
    short sNext;
    short sPrev;
    short sIndex;
} STRMBUFFINFO;

typedef struct {
    unsigned char *pAddr;
    int iSize;
} READBLOCK;

void sbuf_Init(void);
void *sbuf_AllocStreamBuffer(unsigned char *pAddr, int iSize);
void sbuf_FreeStreamBuffer(void *pHandle);
unsigned char *sbuf_AllocReadBlock(void *pHandle, READBLOCK *pBlock);
int sbuf_FreeReadBlock(void *pHandle);
int sbuf_CancelReadBlock(void *pHandle);
int sbuf_SyncReadBlock(void *pHandle, int iIsWait);
int sbuf_ClearData(void *pHandle);
int sbuf_RequiredRead(void *pHandle);
int sbuf_GetBufferSize(void *pHandle);
