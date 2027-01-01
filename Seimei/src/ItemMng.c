#include "ItemMng.h"
#include "Game.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "My.h"
#include "Script.h"
#include "Sfx.h"
#include "Tex.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "sce/string.h"

#define ARRAY_NUM(a) ((int)(sizeof(a) / sizeof((a)[0]))) /* derived name */

/* Derived names. */
#define ITEM_KIND_MAX 5
#define ITEM_IDX_MAX 128
#define MSG_ID_ITEM_NOTE 200000
#define MSG_ID_BOOK 220000
#define MSG_ID_ITEM_NAME 300100




struct ITEMDATA_ST_ {
    unsigned short id;
    unsigned short image_id;
    char *pName;
    TEX_MNG *pTex;
    int dmy;
};

struct ITEMCOLLECT_ST_ {
    union {
        struct {
            unsigned char num : 7;
            unsigned char got : 1;
        } item;

        struct {
            unsigned char have : 1;
            unsigned char dmy : 5;
            unsigned char read : 1;
            unsigned char got : 1;
        } book;
    };
};

static struct ITEMDATA_ST_ s_aItemData[ITEM_KIND_MAX][ITEM_IDX_MAX];
static unsigned short s_aMaxNumData[ITEM_KIND_MAX];
/* The order the menu shows the items in, per player character and kind. */
static unsigned short s_aSeq[3][ITEM_KIND_MAX][ITEM_IDX_MAX];
static unsigned short s_aSeqSize[3][ITEM_KIND_MAX];
static struct ITEMCOLLECT_ST_ s_aItemNum[ITEM_KIND_MAX][ITEM_IDX_MAX];

/* The link removed these variables: their names, their types and that they had initialisers are .debug's,
   the values are in no image (docs/FINISHING.md, F19). */
static unsigned char s_szDmyComment[5] = "";
static void *s_pBuff_ItemList = NULL;

static void _InitItemData(void);
static void _InitSequenceData(void);

/* An item's kind and its place in the kind.
   Derived names: the image has no copy of these functions. */
static unsigned short _GetItemType(unsigned short item_id_)
{
    return ITEM_TYPE(item_id_);
}

static unsigned short _GetItemIdx(unsigned short item_id_) /* derived name */
{
    return ITEM_IDX(item_id_);
}

/* Derived name: the image has no copy of this function. */
static int _IsNoItem(unsigned short type_, unsigned short idx_)
{
    return type_ > ITEM_KIND_MAX || idx_ > ITEM_IDX_MAX || s_aItemData[type_][idx_].id == 0;
}

/* Derived name: the image has no copy of this function. */
static int _IsItem(unsigned short item_id_)
{
    return !_IsNoItem(ITEM_TYPE(item_id_), ITEM_IDX(item_id_));
}

/* The three items that calm the heart.
   Derived name: the image has no copy of this function. */
static int _IsHeartItem(unsigned short item_id_)
{
    return ITEM_TYPE(item_id_) == ITEM_TYPE_TOOL && item_id_ % 100 >= 24 && item_id_ % 100 < 27;
}





















void ItemMng_SetCollectData(void *pData_)
{
    memcpy(s_aItemNum[1], pData_, sizeof(s_aItemNum) - sizeof(s_aItemNum[0])); }
void *ItemMng_GetCollectData(void) { return s_aItemNum[1]; }






void ItemMng_Clear(void)
{
    memset(s_aItemNum, 0, sizeof(s_aItemNum));


    _InitSequenceData();
}

/* The link removed this function.  The debug information has an array char[64] without an
   owner, and 48 lines are free here.  Names and the form of the
   statements are derived; the rest of its text is not known. */
void ItemMng_LoadFile_ItemList(void) /* derived name */
{
    char path[64]; /* derived name */

    memset(path, 0, sizeof(path));
}





































void ItemMng_CallBack_FinishLoadFile_ItemList(void)
{ char buff[32]; int i;
    int j;
    ItemMng_Clear();





























    _InitItemData();




    s_aMaxNumData[0] = ITEM_IDX_MAX;
    s_aMaxNumData[1] = ITEM_IDX_MAX;
    s_aMaxNumData[2] = ITEM_IDX_MAX;
    s_aMaxNumData[3] = ITEM_IDX_MAX;
    s_aMaxNumData[4] = ITEM_IDX_MAX;







    for (i = 1; i < ITEM_KIND_MAX; i++)
    {
        for (j = 0; j < ITEM_IDX_MAX; j++)
        {
            if (s_aItemData[i][j].id != 0)
            {
                sprintf(buff, "me_i%05d.tm2", s_aItemData[i][j].id);
                s_aItemData[i][j].pTex = GetTexMngByName(GetGameTexList(), buff); }
        }
    }








}
































int ItemMng_GetItemProc(int ItemId, int EventFlag, int CtrlObjType, int CtrlObjId, int num_)
{ struct _mdlmng *lpMdlMng;
    int MdlIndex;
    SFX_DeleteBySfxIdx(31);


    KnMenuMng_CallGetItemMenu(ItemId, num_);


    ItemMng_Add_Direct(ItemId, num_);



    lpMdlMng = NULL;
    if (CtrlObjId != -1)
    {

        switch (CtrlObjType) {
        case PARTS_OBJ:
            MdlIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, CtrlObjId);
            lpMdlMng = &MdlMng[MDLMNG_OBJ + MdlIndex];
            break;
        case PARTS_ITEM:
            MdlIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, CtrlObjId);
            lpMdlMng = &MdlMng[MDLMNG_ITEM + MdlIndex];
            break;
        }
    }

    if (lpMdlMng)
    {
        SetMdlFade(lpMdlMng, 2, 0.02f);
    }


    if (EventFlag) SetEventFlag(EventFlag);

    return 1;
}












int ItemMng_Add(unsigned short type_, unsigned short idx_, short num_)
{
    switch (type_) {
    case 0:
        return ItemMng_Add_Direct(idx_, num_);
    case 1:
        return ItemMng_Add_Direct(idx_ + 10000, num_);
    case 2:
        return ItemMng_Add_Direct(idx_ + 20000, num_);
    case 3:
        return ItemMng_Add_Direct(idx_ + 30000, num_);
    case 4:
        return ItemMng_Add_Direct(idx_ + 40000, num_);
    }
    return 0;

}






















unsigned short ItemMng_GetItemNum(unsigned short type_, unsigned short idx_)
{
    if (idx_ > s_aMaxNumData[type_]) return 0;
    if (type_ == ITEM_TYPE_BOOK)
        return s_aItemNum[type_][idx_].book.have;
    return s_aItemNum[type_][idx_].item.num;
}









TEX_MNG *ItemMng_GetItemTex(unsigned short type_, unsigned short idx_)
{
    char buff[64];



    if (s_aMaxNumData[type_] < idx_) return NULL;



    sprintf(buff, "me_i%05d.tm2", s_aItemData[type_][idx_].id);
    return GetTexMngByName(GetGameTexList(), buff);


}










char *ItemMng_GetItemNote(unsigned short type_, unsigned short idx_)
{
    return (char *)KnMsgMng_GetMsgStr(s_aItemData[type_][idx_].id + MSG_ID_ITEM_NOTE);
}








char *ItemMng_GetItemName(unsigned short type_, unsigned short idx_)
{
    if (s_aMaxNumData[type_] < idx_)
        return NULL;
    return s_aItemData[type_][idx_].pName;
}

int ItemMng_Add_Direct(unsigned short item_id_, short num_)
{
    struct {
        unsigned short type;
        unsigned short idx;
    } Id; /* derived names */




















    if (!_IsItem(item_id_)) return 0;


    Id.type = ITEM_TYPE(item_id_);
    Id.idx = ITEM_IDX(item_id_);


    if (Id.type == ITEM_TYPE_BOOK)
    {

        int num = num_ + s_aItemNum[Id.type][Id.idx].book.have;

        if (num > 1) num = 1;
        if (num < 0) num = 0;

        s_aItemNum[Id.type][Id.idx].book.have = num;
    }

    else
    {
        int num = num_ + s_aItemNum[Id.type][Id.idx].item.num;


        if (num > 99) num = 99;
        if (num < 0) num = 0;


        s_aItemNum[Id.type][Id.idx].item.num = num;
    }


    if (0 < num_)
    {

        return s_aItemNum[Id.type][Id.idx].item.got = 1;
    }


    return 1;
}








unsigned short ItemMng_GetItemNum_Direct(unsigned short item_id_)
{
    int type = ITEM_TYPE(item_id_);
    int idx = ITEM_IDX(item_id_);
    if (type == ITEM_TYPE_BOOK)
        return s_aItemNum[type][idx].book.have;
    return s_aItemNum[type][idx].item.num;
}









TEX_MNG *ItemMng_GetItemTex_Direct(unsigned short item_id_)
{
    if (_IsNoItem(ITEM_TYPE(item_id_), ITEM_IDX(item_id_))) return NULL;




    return s_aItemData[(unsigned short)ITEM_TYPE(item_id_)][(unsigned short)ITEM_IDX(item_id_)]
        .pTex;
}









char *ItemMng_GetItemNote_Direct(unsigned short item_id_)
{
    return (char *)KnMsgMng_GetMsgStr(item_id_ + MSG_ID_ITEM_NOTE);
}










char *ItemMng_GetItemName_Direct(unsigned short item_id_)
{
    return s_aItemData[ITEM_TYPE(item_id_)][ITEM_IDX(item_id_)].pName;
}

































int ItemMng_GetItemBySequence(unsigned short type_, unsigned short sequence_)
{
    if (s_aSeqSize[GameSt.PlayerId][type_] <= sequence_)

        return -1;


    return s_aSeq[GameSt.PlayerId][type_][sequence_];
}













char *ItemMng_GetDocument(unsigned short idx_, unsigned short page_)
{
    return (char *)KnMsgMng_GetMsgStr((idx_ + MSG_ID_BOOK) * 10 + (page_ + 1));
}








unsigned short ItemMng_GetDocumentPageNum(unsigned short idx_)
{
    int id;
    int i = 0;
    do {
        id = (idx_ + MSG_ID_BOOK) * 10 + (i + 1);
        i++;
    } while (KnMsgMng_GetMsgStr(id));

    return i - 1;
}







void ItemMng_SetReadMark(unsigned short idx_, int bRead_)
{
    s_aItemNum[ITEM_TYPE_BOOK][idx_].book.read = bRead_;
}









int ItemMng_GetReadMark(unsigned short idx_)
{
    return s_aItemNum[ITEM_TYPE_BOOK][idx_].book.read;
}





unsigned short ItemMng_GetPcEquip(unsigned short btn_)
{
    MY_EQUIP *pEquip = GetMyEquip(&MdlMng[MDLMNG_MY], btn_);
    unsigned int id = pEquip->id;
    if (pEquip->type == 0) id += 40000;
    else if (pEquip->type == 1) id += 30000;
    return id;
}










int ItemMng_ConsumeItem(unsigned short item_id_)
{
    int type = ITEM_TYPE(item_id_);
    int idx = ITEM_IDX(item_id_);
    int bOk;

    if (ItemMng_GetItemNum_Direct(item_id_) <= 0) return 0;


    if (_IsHeartItem(item_id_))
    {



        SetHeartRate(&MdlMng[MDLMNG_MY], (idx - 23) * 30, 9);
        bOk = 1;
    }
    else if (type == 1)
    {

        bOk = CheckItemUseEvent(item_id_);


    }

    else
    {
        return 0;
    }


    if (bOk)
    {





        ItemMng_Add_Direct(item_id_, -1);
    }


    return bOk;
}






int ItemMng_CheckGetExperience(unsigned short item_id_)
{
    unsigned short type = _GetItemType(item_id_);
    unsigned short idx = _GetItemIdx(item_id_);
    if (type == ITEM_TYPE_BOOK)
        return s_aItemNum[type][idx].book.got;
    return s_aItemNum[type][idx].item.got;
}








unsigned short ItemMng_GetItemMaxNum(unsigned short type_)
{
    return s_aSeqSize[GameSt.PlayerId][type_];
}

/* Gives every item its number and its name in the message file.
   Derived name: the image has no copy of this function. */
static void _InitItemData(void)
{
    struct {
        char *szName;
        unsigned int id;
    } aItemList[124] = {

#include "ItemMng/ItemMng_CallBack_FinishLoadFile_ItemList.aItemList.inc"
    }; /* derived name */
    int i;

    for (i = 0; i < ARRAY_NUM(aItemList); i++)
    {
        unsigned int id = aItemList[i].id;
        s_aItemData[_GetItemType(id)][_GetItemIdx(id)].id = aItemList[i].id;
#ifdef VERSION_JPN
        s_aItemData[_GetItemType(id)][_GetItemIdx(id)].pName = aItemList[i].szName;
#else
        s_aItemData[_GetItemType(id)][_GetItemIdx(id)].pName =
            (char *)KnMsgMng_GetMsgStr(MSG_ID_ITEM_NAME + i);
#endif
    }
}

































































































































static void _InitSequenceData(void)
{
    {


        unsigned short aP0_Tool[26] = {
#include "ItemMng/_InitSequenceData.aP0_Tool.inc"
        };
























        unsigned short aP0_Card[17] = {
#include "ItemMng/_InitSequenceData.aP0_Card.inc"
        };















        unsigned short aP0_Weapon[3] = {
#include "ItemMng/_InitSequenceData.aP0_Weapon.inc"
        }; unsigned short aP0_Book[28] = {
#include "ItemMng/_InitSequenceData.aP0_Book.inc"
        };






























        memcpy(s_aSeq[0][ITEM_TYPE_TOOL], aP0_Tool, sizeof(aP0_Tool));
        memcpy(s_aSeq[0][ITEM_TYPE_CARD], aP0_Card, sizeof(aP0_Card));
        memcpy(s_aSeq[0][ITEM_TYPE_WEAPON], aP0_Weapon, sizeof(aP0_Weapon));
        memcpy(s_aSeq[0][ITEM_TYPE_BOOK], aP0_Book, sizeof(aP0_Book));

        s_aSeqSize[0][ITEM_TYPE_TOOL] = ARRAY_NUM(aP0_Tool);
        s_aSeqSize[0][ITEM_TYPE_CARD] = ARRAY_NUM(aP0_Card);
        s_aSeqSize[0][ITEM_TYPE_WEAPON] = ARRAY_NUM(aP0_Weapon);
        s_aSeqSize[0][ITEM_TYPE_BOOK] = ARRAY_NUM(aP0_Book);
    }



    {
        unsigned short aP1_Tool[28] = {
#include "ItemMng/_InitSequenceData.aP1_Tool.inc"
        };


























        unsigned short aP1_Card[15] = {
#include "ItemMng/_InitSequenceData.aP1_Card.inc"
        };













        unsigned short aP1_Weapon[3] = {
#include "ItemMng/_InitSequenceData.aP1_Weapon.inc"
        }; unsigned short aP1_Book[36] = {
#include "ItemMng/_InitSequenceData.aP1_Book.inc"
        };







































        memcpy(s_aSeq[1][ITEM_TYPE_TOOL], aP1_Tool, sizeof(aP1_Tool));
        memcpy(s_aSeq[1][ITEM_TYPE_CARD], aP1_Card, sizeof(aP1_Card));
        memcpy(s_aSeq[1][ITEM_TYPE_WEAPON], aP1_Weapon, sizeof(aP1_Weapon));
        memcpy(s_aSeq[1][ITEM_TYPE_BOOK], aP1_Book, sizeof(aP1_Book));

        s_aSeqSize[1][ITEM_TYPE_TOOL] = ARRAY_NUM(aP1_Tool);
        s_aSeqSize[1][ITEM_TYPE_CARD] = ARRAY_NUM(aP1_Card);
        s_aSeqSize[1][ITEM_TYPE_WEAPON] = ARRAY_NUM(aP1_Weapon);
        s_aSeqSize[1][ITEM_TYPE_BOOK] = ARRAY_NUM(aP1_Book);
    }



    {
        unsigned short aP2_Tool[6] = {
#include "ItemMng/_InitSequenceData.aP2_Tool.inc"
        };




        unsigned short aP2_Card[15] = {
#include "ItemMng/_InitSequenceData.aP2_Card.inc"
        };













        unsigned short aP2_Weapon[1] = {
#include "ItemMng/_InitSequenceData.aP2_Weapon.inc"
        }; unsigned short aP2_Book[3] = {
#include "ItemMng/_InitSequenceData.aP2_Book.inc"
        };




        memcpy(s_aSeq[2][ITEM_TYPE_TOOL], aP2_Tool, sizeof(aP2_Tool));
        memcpy(s_aSeq[2][ITEM_TYPE_CARD], aP2_Card, sizeof(aP2_Card));
        memcpy(s_aSeq[2][ITEM_TYPE_WEAPON], aP2_Weapon, sizeof(aP2_Weapon));
        memcpy(s_aSeq[2][ITEM_TYPE_BOOK], aP2_Book, sizeof(aP2_Book));

        s_aSeqSize[2][ITEM_TYPE_TOOL] = ARRAY_NUM(aP2_Tool);
        s_aSeqSize[2][ITEM_TYPE_CARD] = ARRAY_NUM(aP2_Card);
        s_aSeqSize[2][ITEM_TYPE_WEAPON] = ARRAY_NUM(aP2_Weapon);
        s_aSeqSize[2][ITEM_TYPE_BOOK] = ARRAY_NUM(aP2_Book);
    }
}
