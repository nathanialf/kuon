/*
 * KuonMenu.h
 *
 * The menus: which one is open, and what its controls hold. The image does not name its headers: this one's name is
 * derived from the source it declares for (KuonMenu.c).
 */
#ifndef SEIMEI_KUONMENU_H
#define SEIMEI_KUONMENU_H

#include "sce/libvu0.h"

/* Of util.c, whose header is not in the tree yet. */
struct _MNG_STATE_ST {
    int state;                    /* 0 */
    unsigned int flag;            /* 4 */
    unsigned int calc_total_time; /* 8 */
    unsigned int total_time;      /* 12 */
    unsigned int get_time;        /* 16 */
    unsigned int dmy[3];          /* 20 */
};

int ReadFile(unsigned char **pOutputData, char *pFileName, int file_type);
void *_MemAlloc(unsigned int size);
int MngState_Init(struct _MNG_STATE_ST *pMngState);
void MngState_ResetTime(struct _MNG_STATE_ST *pMngState);
void MngState_GetStartTime(struct _MNG_STATE_ST *pMngState);
void MngState_GetEndTime(struct _MNG_STATE_ST *pMngState);
int MngState_UpdateExeCheck(struct _MNG_STATE_ST *pMngState);
int MngState_DrawExeCheck(struct _MNG_STATE_ST *pMngState);
float GetDist_(float *v1, float *v2);

enum _KUON_MENU__TYPE_EN {
    KUON_MENU__TEST_MENU = 0,
    KUON_MENU__TITLE_MENU = 1,
    KUON_MENU__START_MENU = 2,
    KUON_MENU__MAIN_MENU = 3,
    KUON_MENU__SAVE_MENU = 4,
    KUON_MENU__LOAD_MENU = 5,
    KUON_MENU__MAP_MENU = 6,
    KUON_MENU__ITEM_MENU = 7,
    KUON_MENU__MSG_MENU = 8,
    KUON_MENU__SET_MENU = 9,
    KUON_MENU__END_SAVE_MENU = 10,
    KUON_MENU__DEAD_MENU = 11,
    KUON_MENU__MENU_NUM = 12,
    KUON_MENU__MAKE_NONE = 100,
    KUON_MENU__MAKE_TITLE = 101,
    KUON_MENU__MAKE_GAME = 102,
    KUON_MENU__DMY_MENU = 999,
};

enum _KUON_MENU__RELOAD_FLAG_EN {
    KUON_MENU_RELOAD_FLAG_NONE = 0,
    KUON_MENU_RELOAD_FLAG_TITLE_ = 1,
    KUON_MENU_RELOAD_FLAG_START = 2,
    KUON_MENU_RELOAD_FLAG_MAIN = 4,
    KUON_MENU_RELOAD_FLAG_SAVE = 8,
    KUON_MENU_RELOAD_FLAG_LOAD = 16,
    KUON_MENU_RELOAD_FLAG_DEAD = 32,
    KUON_MENU_RELOAD_FLAG_MM_TOP = 64,
    KUON_MENU_RELOAD_FLAG_MM_EQUIP = 128,
    KUON_MENU_RELOAD_FLAG_MM_ITEM = 256,
    KUON_MENU_RELOAD_FLAG_MM_BOOK = 512,
    KUON_MENU_RELOAD_FLAG_MM_MAP = 1024,
    KUON_MENU_RELOAD_FLAG_MM_SET = 2048,
    KUON_MENU_RELOAD_FLAG_MM_END = 4096,
    KUON_MENU_RELOAD_FLAG_DOC = 8192,
    KUON_MENU_RELOAD_FLAG_GAME = 16384,
    KUON_MENU_RELOAD_FLAG_TITLE = 32768,
};

int KnMenu_CheckSaveLoadSoftResetOff(void);
int KnMenuMng_Initialize(void);
int KnMenuMng_Crean(void);
int KnMenuMng_Init(unsigned int menu_num);
int KnMenuMng_CallGetItemMenu(unsigned short item_id, int item_num);
int Menu_GetItemBufOn(void);
int Menu_ItemDataRingBuf(void);
int KnMenuMng_Update(int call_check);
int KnMenuMng_Draw(void);
int KnMenuMng_ReLoadMenu(enum _KUON_MENU__RELOAD_FLAG_EN load_flag);
int KnMenuMng_ReMakeMenu(enum _KUON_MENU__TYPE_EN menu_id);
int KnMenuMng_CallMenu(enum _KUON_MENU__TYPE_EN menu_id, unsigned char *pMenuMng_Open);
int KnMenuMng_GetCursorId(enum _KUON_MENU__TYPE_EN menu_id, int ctrl);
int KnMenuMng_CheckCtrlPlay(enum _KUON_MENU__TYPE_EN menu_id, int ctrl);
int KnMenuMng_CheckCtrlPlayWait(enum _KUON_MENU__TYPE_EN menu_id, int ctrl);
float KnMenuMng_GetCtrlCalA(enum _KUON_MENU__TYPE_EN menu_id, int ctrl);
void KnMenuMng_SetForceChangeCursorId(enum _KUON_MENU__TYPE_EN menu_id, int ctrl, int id);
int KnMenuMng_CallSave(void);
float (*KnMenuMng_GetDrawPos(enum _KUON_MENU__TYPE_EN menu_id, int ctrl, int item))[4];
int KnMenuMng_GetPlayMenu_All(void);
int KnMenuMng_GetPlayMenu(enum _KUON_MENU__TYPE_EN menu_id);
int KnMenuMng_MenuIdCtrlIdCheck(void);

#endif /* SEIMEI_KUONMENU_H */
