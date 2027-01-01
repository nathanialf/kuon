#include "StaticList.h"
#include "sce/string.h"

#define SLIST_NONE 0xFFFF /* derived name */

struct USING_LIST_ {
    unsigned short prev; /* 0 */
    unsigned short next; /* 2 */
};

struct SLIST_HEADER_ {
    unsigned short using_top;        /* 0 */
    unsigned short free_top;         /* 2 */
    unsigned short num_free;         /* 4 */
    unsigned short single_data_byte; /* 6 */
    unsigned short max_num_data;     /* 8 */
    unsigned short limit;            /* 10 */
    unsigned int buffer_byte;        /* 12 */
    struct USING_LIST_ *aList;       /* 16 */
    void *pBuff;                     /* 20 */
    unsigned char dmy[8];            /* 24 */
};




































/* The buffer holds the header, the links of every element, then the elements on 16 bytes. */
void *SList_Init(void *pBuffer_, unsigned int buffer_size_, unsigned short data_size_)
{ unsigned short num_unit; struct SLIST_HEADER_ header; unsigned char offset;
    unsigned short i;
    if (buffer_size_ < sizeof(struct SLIST_HEADER_)) return 0;




    num_unit = (unsigned short)(buffer_size_ - sizeof(struct SLIST_HEADER_)) /
               (unsigned short)(data_size_ + sizeof(struct USING_LIST_));



    header.using_top = SLIST_NONE;
    header.free_top = 0;
    header.num_free = num_unit;
    header.single_data_byte = data_size_;
    header.max_num_data = num_unit;
    header.buffer_byte = buffer_size_;
    header.limit = SLIST_NONE;
    header.aList = (struct USING_LIST_ *)((unsigned char *)pBuffer_ + sizeof(struct SLIST_HEADER_));
    header.pBuff = (unsigned char *)pBuffer_ + sizeof(struct SLIST_HEADER_) +
                   num_unit * sizeof(struct USING_LIST_);




    if (((unsigned int)header.pBuff & 0xF) != 0)
    {
        offset = 16 - ((unsigned int)header.pBuff & 0xF);
        header.pBuff = (unsigned char *)header.pBuff + offset;

        num_unit -= (unsigned char)(offset / data_size_ + 1);
        header.num_free = num_unit;
        header.max_num_data = num_unit;
    }






    for (i = 0; i < num_unit; i++)
    {
        header.aList[i].prev = i - 1;
        header.aList[i].next = i + 1;
    }
    header.aList[0].prev = SLIST_NONE;
    header.aList[num_unit - 1].next = SLIST_NONE;



    memset(header.pBuff, 0, num_unit * data_size_);


    *(struct SLIST_HEADER_ *)pBuffer_ = header;

    return pBuffer_;

}









unsigned short SList_PushFront(void *pSList_, void *pData_)
{
    struct SLIST_HEADER_ *pHeader = pSList_;
    unsigned short hElem; /* derived name */

    if (!pHeader->num_free) return SLIST_NONE;


    if (pHeader->limit != SLIST_NONE && pHeader->limit <= SList_GetExistElemNum(pSList_)) return SLIST_NONE;

    hElem = pHeader->free_top;



    pHeader->free_top = pHeader->aList[pHeader->free_top].next;
    if (pHeader->free_top != SLIST_NONE) pHeader->aList[pHeader->free_top].prev = SLIST_NONE;



    pHeader->aList[hElem].prev = SLIST_NONE;
    pHeader->aList[hElem].next = pHeader->using_top;
    if (pHeader->using_top != SLIST_NONE) pHeader->aList[pHeader->using_top].prev = hElem;
    pHeader->using_top = hElem;

    pHeader->num_free--;


    if (pData_ != 0)
    {



        memcpy((unsigned char *)pHeader->pBuff + hElem * pHeader->single_data_byte, pData_,
               pHeader->single_data_byte);
    }

    return hElem;

}









int SList_Delete(void *pSList_, unsigned short hElem_)
{
    struct SLIST_HEADER_ *pHeader = pSList_;



    if (pHeader->aList[hElem_].prev != SLIST_NONE) pHeader->aList[pHeader->aList[hElem_].prev].next = pHeader->aList[hElem_].next;
    if (pHeader->aList[hElem_].next != SLIST_NONE) pHeader->aList[pHeader->aList[hElem_].next].prev = pHeader->aList[hElem_].prev;
    if (pHeader->aList[hElem_].prev == SLIST_NONE) { pHeader->using_top = pHeader->aList[hElem_].next; }



    if (pHeader->free_top != SLIST_NONE) pHeader->aList[pHeader->free_top].prev = hElem_;
    pHeader->aList[hElem_].next = pHeader->free_top;
    pHeader->aList[hElem_].prev = SLIST_NONE;
    pHeader->free_top = hElem_;

    pHeader->num_free++;

    return 1;
}

void SList_DeleteAll(void *pSList_)
{
    struct SLIST_HEADER_ *pHeader = pSList_;





    SList_Init(pSList_, pHeader->buffer_byte, pHeader->single_data_byte);
}

void *SList_GetElemPtr(void *pSList_, unsigned short hElem_)
{
    struct SLIST_HEADER_ *pHeader;







    if (hElem_ == SLIST_NONE) return 0;


    pHeader = pSList_;
    return (unsigned char *)pHeader->pBuff + hElem_ * pHeader->single_data_byte;

}









unsigned short SList_GetFrontElem(void *pSList_)
{
    return ((struct SLIST_HEADER_ *)pSList_)->using_top;
}










unsigned short SList_GetNextElem(void *pSList_, unsigned short hElem_)
{
    return ((struct SLIST_HEADER_ *)pSList_)->aList[hElem_].next;
}

unsigned short SList_GetExistElemNum(void *pSList_)
{
    const struct SLIST_HEADER_ *pHeader = pSList_;


































    return pHeader->max_num_data - pHeader->num_free;
}




































int SList_SetLimitter(void *pSList_, unsigned short limit_)
{
    if (limit_ < SList_GetExistElemNum(pSList_)) return 0;



    ((struct SLIST_HEADER_ *)pSList_)->limit = limit_;


    return 1;
}
