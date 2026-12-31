#include "AniFile.h"
#include "MdlLink.h"
#include "Mic.h"
#include "Model.h"
#include "Remap.h"

/* What is done with one kind of chunk: its own offsets first, then the model's record. */
typedef struct {
    unsigned int ChunkId;
    unsigned int (*lpRemapFunc)(MDL_DATA *, void *);
    unsigned int (*lpCreateFunc)(MDL_DATA *, void *);
} REMAP_INFO; /* derived name */

static unsigned int RemapAniNop(MDL_DATA *lpMdlData, void *lpChunk);
static unsigned int RemapAniName(MDL_DATA *lpMdlData, void *lpChunk);
static unsigned int MakeObjGroup(MDL_DATA *lpMdlData, void *lpChunk);
static unsigned int MakeMic(MDL_DATA *lpMdlData, void *lpChunk);
static unsigned int MakePlayParam(MDL_DATA *lpMdlData, void *lpChunk);
static unsigned int MakeJcon(MDL_DATA *lpMdlData, void *lpChunk);
static unsigned int MakeAniName(MDL_DATA *lpMdlData, void *lpChunk);

static REMAP_INFO RemapInfo[5] = {
    {0x5052474F, RemapAniNop, MakeObjGroup},  /* "OGRP" */
    {0x0043494D, RemapAniNop, MakeMic},       /* "MIC" */
    {0x4D504C50, RemapAniNop, MakePlayParam}, /* "PLPM" */
    {0x4E4F434A, RemapAniNop, MakeJcon},      /* "JCON" */
    {0x4D414E41, RemapAniName, MakeAniName},  /* "ANAM" */
};

/* Never emitted: both are expanded in SetAniData.  Derived names. */
static void RemapAniChunk(MDL_DATA *lpMdlData, ANI_CHUNK_HEAD *lpChunkHead)
{
    unsigned int i;
    REMAP_INFO *lpInfo = RemapInfo;

    for (i = 0; i < 5; i++, lpInfo++) {
        if (lpChunkHead->AniChunkId == lpInfo->ChunkId) {
            lpInfo->lpRemapFunc(lpMdlData, lpChunkHead);
            break;
        }
    }
}

static void MakeAniChunk(MDL_DATA *lpMdlData, ANI_CHUNK_HEAD *lpChunkHead) /* derived name */
{
    unsigned int i;
    REMAP_INFO *lpInfo = RemapInfo;

    for (i = 0; i < 5; i++, lpInfo++) {
        if (lpChunkHead->AniChunkId == lpInfo->ChunkId) {
            lpInfo->lpCreateFunc(lpMdlData, lpChunkHead);
            break;
        }
    }
}

void SetAniData(int Index, void *lpMdlLink)
{
    unsigned int i;
    ANI_HEAD *lpAniHead;
    ANI_CHUNK_HEAD *lpChunkHead;
    MDL_DATA *lpMdlData = &MdlData[Index];

    if (!lpMdlLink)
        return;
    lpMdlData->lpAniHead = ((struct _mdllink *)lpMdlLink)->lpFile;
    lpAniHead = lpMdlData->lpAniHead;

    REMAP(lpAniHead, lpAniHead->lpChunkTable);

    lpChunkHead = lpAniHead->lpChunkTable;
    for (i = 0; i < lpAniHead->ChunkNum; i++, lpChunkHead++) {
        REMAP(lpAniHead, lpChunkHead->lpDataTop);
    }

    lpChunkHead = lpAniHead->lpChunkTable;
    for (i = 0; i < lpAniHead->ChunkNum; i++, lpChunkHead++) {
        RemapAniChunk(lpMdlData, lpChunkHead);
        MakeAniChunk(lpMdlData, lpChunkHead);
    }


    lpAniHead->Flag = 1;
}










































static unsigned int RemapAniNop(MDL_DATA *lpMdlData, void *lpChunk)
{
    return 1;
}






static unsigned int RemapAniName(MDL_DATA *lpMdlData, void *lpChunk)
{
    unsigned int i;
    ANI_CHUNK_HEAD *lpChunkHead = lpChunk;

    char *lpName = lpChunkHead->lpDataTop;

    for (i = 0; i < lpChunkHead->DataNum; i++) {
        REMAP(lpChunkHead->lpDataTop, *(void **)&lpName);
        lpName++; }

    return 1;
}








static unsigned int MakeObjGroup(MDL_DATA *lpMdlData, void *lpChunk)
{
    lpMdlData->lpObjGroupID = ((ANI_CHUNK_HEAD *)lpChunk)->lpDataTop;
    return 1;
}






static unsigned int MakeMic(MDL_DATA *lpMdlData, void *lpChunk)
{

    InitMic(lpMdlData, ((ANI_CHUNK_HEAD *)lpChunk)->lpDataTop);
    return 1;
}

static unsigned int MakePlayParam(MDL_DATA *lpMdlData, void *lpChunk)
{
    ANI_CHUNK_HEAD *lpChunkHead = lpChunk;






    lpMdlData->lpAnimParam = lpChunkHead->lpDataTop;
    lpMdlData->MaxAnimParam = lpChunkHead->DataNum;
    return 1;
}







static unsigned int MakeJcon(MDL_DATA *lpMdlData, void *lpChunk)
{
    JCN_FILE_HEAD *lpJcnFileHead = ((ANI_CHUNK_HEAD *)lpChunk)->lpDataTop;
    JCON_DATA *lpJconData;
    unsigned int i, j;

    lpMdlData->lpJcnFileHead = lpJcnFileHead;

    if (!lpJcnFileHead->Remapped) {
        REMAP(lpJcnFileHead, lpJcnFileHead->lpJconHead);

        for (i = 0; i < lpJcnFileHead->DataNum; i++) {
            REMAP(lpJcnFileHead, lpJcnFileHead->lpJconHead[i]);
            REMAP(lpJcnFileHead, lpJcnFileHead->lpJconHead[i]->lpJconData);
            lpJconData = lpJcnFileHead->lpJconHead[i]->lpJconData;
            for (j = 0; j < lpJcnFileHead->lpJconHead[i]->ObjectNum; j++, lpJconData++) {
                REMAP(lpJcnFileHead, lpJconData->lpOwnData);
            }
        }
        lpJcnFileHead->Remapped = 1;
    }

    return 1;
}








static unsigned int MakeAniName(MDL_DATA *lpMdlData, void *lpChunk)
{
    return 1;
}
