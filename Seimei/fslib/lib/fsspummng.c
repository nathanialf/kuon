#include "sce/stddef.h"
#include "sce/string.h"
#include "fsspummng.h"

#define FSSPUMMNG_ID_MAX 16   /* derived name */
#define FSSPUMMNG_INFO_MAX 16 /* derived name */

typedef struct {
    signed short top;
    signed short num;
} SPU_MEM_LIST; /* derived name */

typedef struct {
    int iSpuAddr;
    int iSize;
    signed short next;
    signed short prev;
    int pad;
} SPU_MEM_INFO; /* derived name */

typedef struct {
    SPU_MEM_LIST free[FSSPUMMNG_ID_MAX];
    SPU_MEM_LIST alloc[FSSPUMMNG_ID_MAX];
    SPU_MEM_LIST info;
} SPU_MEM_MNG; /* derived name */

static SPU_MEM_INFO s_SMemInfo[FSSPUMMNG_INFO_MAX];
static SPU_MEM_MNG s_SMemMng;

/* takes a record off the list of the unused ones. The IOP's copy of this library (FSSDIVAG.IRX, not stripped)
   has it, _LinkInfo and _UnlinkInfo under these names. */
static int _GetInfo(void)
{
    int Index;
    SPU_MEM_INFO *pInfo;
    SPU_MEM_INFO *pNext;

    if (s_SMemMng.info.num == 0)
        return -1;

    s_SMemMng.info.num--;
    Index = s_SMemMng.info.top;
    pInfo = &s_SMemInfo[Index];
    s_SMemMng.info.top = pInfo->next;
    if (pInfo->next != -1)
    {
        pNext = &s_SMemInfo[pInfo->next];
        pNext->prev = -1;
    }
    pInfo->next = -1;

    return Index;
}

/* puts a record at the head of a list */
static void _LinkInfo(SPU_MEM_LIST *pList, int Index)
{
    SPU_MEM_INFO *pInfo = &s_SMemInfo[Index];

    pInfo->prev = -1;
    pInfo->next = pList->top;
    pList->top = Index;
    pList->num++;
    if (pInfo->next != -1)
        s_SMemInfo[pInfo->next].prev = Index;
}

static void _UnlinkInfo(SPU_MEM_LIST *pList, int Index)
{
    SPU_MEM_INFO *pInfo = &s_SMemInfo[Index];

    if (pList->top == Index)
        pList->top = pInfo->next;
    pList->num--;
    if (pInfo->prev != -1)
        s_SMemInfo[pInfo->prev].next = pInfo->next;
    if (pInfo->next != -1)
        s_SMemInfo[pInfo->next].prev = pInfo->prev;
    pInfo->prev = -1;
    pInfo->next = -1;
}



































































































































































/* puts a free block in address order, and joins it with the blocks it touches */
static void _SortInsertInfo(SPU_MEM_LIST *pList, int Index)
{
    SPU_MEM_INFO *pInfo = &s_SMemInfo[Index];
    SPU_MEM_INFO *pNext;
    SPU_MEM_INFO *pPrev;
    signed short Idx;
    Idx = pList->top;

    if (Idx == -1)
    {
        pList->top = Index;
        pList->num++;
        pInfo->prev = -1;
        pInfo->next = -1;
        return;
    }

    while (Idx != -1)
    {
        pNext = &s_SMemInfo[Idx];

        if (pInfo->iSpuAddr < pNext->iSpuAddr)
            break;
        Idx = pNext->next;
    }

    if (Idx == -1)
    {
        pNext->next = Index;
        if (pNext->prev != -1)
            pInfo->prev = s_SMemInfo[pNext->prev].next;
        else
            pInfo->prev = pList->top;
        pInfo->next = -1;
        pList->num++;


        if (pInfo->iSpuAddr == pNext->iSpuAddr + pNext->iSize)
        {
            pNext->iSize += pInfo->iSize;
            _UnlinkInfo(pList, Index);
            _LinkInfo(&s_SMemMng.info, Index);
        }
    }
    else
    {
        pInfo->next = Idx;
        pInfo->prev = pNext->prev;
        pNext->prev = Index;
        if (pInfo->prev != -1)
            s_SMemInfo[pInfo->prev].next = Index;
        pList->num++;
        if (pList->top == Idx)
            pList->top = Index;


        if (pInfo->prev != -1)
        {
            pPrev = &s_SMemInfo[pInfo->prev];
            if (pInfo->iSpuAddr == pPrev->iSpuAddr + pPrev->iSize)
            {
                pPrev->iSize += pInfo->iSize;
                _UnlinkInfo(pList, Index);
                _LinkInfo(&s_SMemMng.info, Index);
                pInfo = pPrev;
            }
        }

        if (pNext->iSpuAddr == pInfo->iSpuAddr + pInfo->iSize)
        {
            pInfo->iSize += pNext->iSize;
            _UnlinkInfo(pList, Idx);
            _LinkInfo(&s_SMemMng.info, Idx);
        }
    }
}













void FsSpuMmng_Init(void)
{
    int i;
    SPU_MEM_INFO *pInfo;


    memset(&s_SMemMng, 0, sizeof(s_SMemMng));
    memset(s_SMemInfo, 0, sizeof(s_SMemInfo));

    for (i = 0; i < FSSPUMMNG_ID_MAX; i++)
    {
        s_SMemMng.free[i].top = -1;
        s_SMemMng.free[i].num = 0;
        s_SMemMng.alloc[i].top = -1;
        s_SMemMng.alloc[i].num = 0;
    }
    s_SMemMng.info.top = 0;
    s_SMemMng.info.num = FSSPUMMNG_INFO_MAX;

    for (i = 0; i < FSSPUMMNG_INFO_MAX; i++)
    {
        pInfo = &s_SMemInfo[i];
        pInfo->iSpuAddr = 0;
        pInfo->iSize = 0;
        pInfo->next = i + 1;
        pInfo->prev = i - 1;
    }
    s_SMemInfo[FSSPUMMNG_INFO_MAX - 1].next = -1;
}

void FsSpuMmng_AddMemBlock(int id, int iSpuAddr, int iSize)
{
    int Index;
    SPU_MEM_INFO *pInfo;










    if (id < 0 || id >= FSSPUMMNG_ID_MAX)


        return;



    Index = _GetInfo();

    pInfo = &s_SMemInfo[Index];
    pInfo->iSpuAddr = iSpuAddr;
    pInfo->iSize = iSize;


    _LinkInfo(&s_SMemMng.free[id], Index);
}

int FsSpuMmng_Alloc(int id, int iSize)
{
    int Index;
    int NewIndex;
    SPU_MEM_INFO *pInfo;
    SPU_MEM_INFO *pAlloc = NULL;









    if (id < 0 || id >= FSSPUMMNG_ID_MAX)


        return 0;


    if (iSize <= 0) return 0;


    if (s_SMemMng.free[id].num == 0) return 0;


    Index = s_SMemMng.free[id].top;
    while (Index != -1)
    {
        pInfo = &s_SMemInfo[Index];
        if (pInfo->iSize >= iSize)
        {
            if (pInfo->iSize == iSize)
            {
                _UnlinkInfo(&s_SMemMng.free[id], Index);
                _LinkInfo(&s_SMemMng.alloc[id], Index);
                return pInfo->iSpuAddr;
            }

            NewIndex = _GetInfo();
            if (NewIndex == -1) return 0;
            pAlloc = &s_SMemInfo[NewIndex];

            pAlloc->iSpuAddr = pInfo->iSpuAddr;
            pAlloc->iSize = iSize;
            pInfo->iSpuAddr += iSize;
            pInfo->iSize -= iSize;
            /* list 0 whatever the id: FsSpuMmng_Free looks in the id's own list */ _LinkInfo(
                s_SMemMng.alloc, NewIndex);
            break;
        }

        Index = pInfo->next;
    }




    if (pAlloc == NULL)
        return 0;





    return pAlloc->iSpuAddr;
}








void FsSpuMmng_Free(int id, int iSpuAddr)
{
    int Index;
    SPU_MEM_INFO *pInfo;

    if (id < 0 || id >= FSSPUMMNG_ID_MAX)


        return;


    if (s_SMemMng.alloc[id].top == -1)
        return;
    Index = s_SMemMng.alloc[id].top;
    while (Index != -1)
    {
        pInfo = &s_SMemInfo[Index];
        if (pInfo->iSpuAddr == iSpuAddr)
        {
            _UnlinkInfo(&s_SMemMng.alloc[id], Index);
            _SortInsertInfo(&s_SMemMng.free[id], Index);
            return;
        }
        Index = pInfo->next;
    }











}
