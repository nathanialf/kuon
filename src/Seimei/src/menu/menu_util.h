/*
 * menu_util.h
 *
 * What the menus' items do, and the helpers the menu sources share. The image does not name its headers: this one's name is
 * derived from the source it declares for (menu_util.c).
 */
#ifndef SEIMEI_MENU_UTIL_H
#define SEIMEI_MENU_UTIL_H

#include "MenuItem.h"

enum _MENU__KEY_TYPE_EN {
    MENU__KEY_TYPE__DECIDE = 0,
    MENU__KEY_TYPE__CANCEL = 1,
    MENU__KEY_TYPE__UP = 2,
    MENU__KEY_TYPE__DOWN = 3,
    MENU__KEY_TYPE__LEFT = 4,
    MENU__KEY_TYPE__RIGHT = 5,
    MENU__KEY_TYPE__OPTION = 6,
    MENU__KEY_TYPE__CALL_MAIN_MENU = 7,
    MENU__KEY_TYPE__CALL_SAVE_MENU = 8,
    MENU__KEY_TYPE__CALL_LOAD_MENU = 9,
    MENU__KEY_TYPE__CALL_MAP_MENU = 10,
    MENU__KEY_TYPE__CALL_ITEM_MENU = 11,
    MENU__KEY_TYPE__CALL_SET_MENU = 12,
    MENU__KEY_TYPE__CALL_END_SAVE_MENU = 13,
    MENU__KEY_TYPE__DIALOG_OK = 14,
    MENU__KEY_TYPE__DIALOG_CANCEL = 15,
    MENU__KEY_TTPE__DUMMY = 16,
};

struct _MENU_ITEM_FUNC_TABLE_ST {
    unsigned char item_name[32];                      /* 0 */
    void (*GetDataFunc)(union _VARIABLE_UN *, int);   /* 32 */
    void (*SetDataFunc)(union _VARIABLE_UN *, int);   /* 36 */
    void (*DecideFunc)(union _VARIABLE_UN *, int);    /* 40 */
    void (*CountUpFunc)(union _VARIABLE_UN *, int);   /* 44 */
    void (*CountDownFunc)(union _VARIABLE_UN *, int); /* 48 */
    void (*Gene1Func)(union _VARIABLE_UN *, int);     /* 52 */
    void (*Gene2Func)(union _VARIABLE_UN *, int);     /* 56 */
    void (*EvrfrmFunc)(union _VARIABLE_UN *, int);    /* 60 */
    void (*InitFunc)(union _VARIABLE_UN *, int);      /* 64 */
    void (*CheckFunc)(union _VARIABLE_UN *, int);     /* 68 */
};

extern struct _MENU_ITEM_FUNC_TABLE_ST g_MapFuncTable[50];

int MenuReadFile(unsigned char **pOutputData, char *pFileName);
int Menu_CallMenu(unsigned char *pMenuMng, int menu_id, unsigned int vari);
void SetCtrlFuncCtrlId(int ctrl_id);
int GetKeyState(enum _MENU__KEY_TYPE_EN key_type);
int Memu_CtrlFunc(union _VARIABLE_UN *pVariable, int _state_id);
void Menu_SetNoSndOff(int off);
int Menu_GetNoSndOff(void);
enum _MENU__KEY_TYPE_EN Menu_GetMenuBreakKeyType(void);
int Menu_SND_Play2D(int iSndId, short sVol, short sPitch);

#endif /* SEIMEI_MENU_UTIL_H */
