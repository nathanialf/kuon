/*
 * StaticList.h
 *
 * A list of fixed-size elements in one static buffer. The image does not name its headers: this
 * one's name is derived from the source it declares for (StaticList.c).
 */
#ifndef SEIMEI_STATICLIST_H
#define SEIMEI_STATICLIST_H

#define SLIST_NONE 0xFFFF /* derived name: no element */

void *SList_Init(void *pBuffer_, unsigned int buffer_size_, unsigned short data_size_);
unsigned short SList_PushFront(void *pSList_, void *pData_);
int SList_Delete(void *pSList_, unsigned short hElem_);
void SList_DeleteAll(void *pSList_);
void *SList_GetElemPtr(void *pSList_, unsigned short hElem_);
unsigned short SList_GetFrontElem(void *pSList_);
unsigned short SList_GetNextElem(void *pSList_, unsigned short hElem_);
unsigned short SList_GetExistElemNum(void *pSList_);
int SList_SetLimitter(void *pSList_, unsigned short limit_);

#endif /* SEIMEI_STATICLIST_H */
