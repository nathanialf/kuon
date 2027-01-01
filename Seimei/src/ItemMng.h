/*
 * ItemMng.h (header name derived: the image names only ItemMng.c)
 *
 * The items the player holds, and the item list file.
 */
#pragma once

#include "Tex.h"

/* An item's number is its kind times 10000 plus its place in the kind. */
#define ITEM_TYPE(id) ((id) / 10000) /* derived name */
#define ITEM_IDX(id) ((id) % 1000)   /* derived name */
/* The kinds. */
#define ITEM_TYPE_TOOL 1   /* derived name */
#define ITEM_TYPE_BOOK 2   /* derived name */
#define ITEM_TYPE_CARD 3   /* derived name */
#define ITEM_TYPE_WEAPON 4 /* derived name */

void ItemMng_SetCollectData(void *pData_);
void *ItemMng_GetCollectData(void);
void ItemMng_Clear(void);
void ItemMng_CallBack_FinishLoadFile_ItemList(void);
int ItemMng_GetItemProc(int ItemId, int EventFlag, int CtrlObjType, int CtrlObjId, int num_);
int ItemMng_Add(unsigned short type_, unsigned short idx_, short num_);
unsigned short ItemMng_GetItemNum(unsigned short type_, unsigned short idx_);
TEX_MNG *ItemMng_GetItemTex(unsigned short type_, unsigned short idx_);
char *ItemMng_GetItemNote(unsigned short type_, unsigned short idx_);
char *ItemMng_GetItemName(unsigned short type_, unsigned short idx_);
int ItemMng_Add_Direct(unsigned short item_id_, short num_);
unsigned short ItemMng_GetItemNum_Direct(unsigned short item_id_);
TEX_MNG *ItemMng_GetItemTex_Direct(unsigned short item_id_);
char *ItemMng_GetItemNote_Direct(unsigned short item_id_);
char *ItemMng_GetItemName_Direct(unsigned short item_id_);
int ItemMng_GetItemBySequence(unsigned short type_, unsigned short sequence_);
char *ItemMng_GetDocument(unsigned short idx_, unsigned short page_);
unsigned short ItemMng_GetDocumentPageNum(unsigned short idx_);
void ItemMng_SetReadMark(unsigned short idx_, int bRead_);
int ItemMng_GetReadMark(unsigned short idx_);
unsigned short ItemMng_GetPcEquip(unsigned short btn_);
int ItemMng_ConsumeItem(unsigned short item_id_);
int ItemMng_CheckGetExperience(unsigned short item_id_);
unsigned short ItemMng_GetItemMaxNum(unsigned short type_);
