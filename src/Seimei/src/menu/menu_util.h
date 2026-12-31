/*
 * menu_util.h
 *
 * What the menus' items do, and the helpers the menu sources share. The image does not name its headers: this one's name is
 * derived from the source it declares for (menu_util.c).
 */
#ifndef SEIMEI_MENU_UTIL_H
#define SEIMEI_MENU_UTIL_H

#include "MenuItem.h"
#include "Tex.h"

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

enum _MENU_RELOAD_MAP_TYPE_EN {
    MENU_RELOAD_MAP_TYPE__SMAP = 0,
    MENU_RELOAD_MAP_TYPE__LMAP = 1,
    MENU_RELOAD_MAP_TYPE__FREE = 2,
};

struct _MENU_MAP_DATA_ST {
    int s_or_l;          /* 0 */
    int l_map_id;        /* 4 */
    int s_map_id;        /* 8 */
    int l_map_text_id;   /* 12 */
    int s_map_text_id;   /* 16 */
    int ld_real_pos_x;   /* 20 */
    int ld_real_pos_y;   /* 24 */
    int ld_tex_pos_x;    /* 28 */
    int ld_tex_pos_y;    /* 32 */
    int ru_real_pos_x;   /* 36 */
    int ru_real_pos_y;   /* 40 */
    int ru_tex_pos_x;    /* 44 */
    int ru_tex_pos_y;    /* 48 */
    int l_ld_real_pos_x; /* 52 */
    int l_ld_real_pos_y; /* 56 */
    int l_ld_tex_pos_x;  /* 60 */
    int l_ld_tex_pos_y;  /* 64 */
    int l_ru_real_pos_x; /* 68 */
    int l_ru_real_pos_y; /* 72 */
    int l_ru_tex_pos_x;  /* 76 */
    int l_ru_tex_pos_y;  /* 80 */
};

struct _MM_TEX_INFO_ST {
    int tex_id;                     /* 0 */
    int udlr_tex_id[6];             /* 4 */
    int ld_pos[2];                  /* 28 */
    int ld_tex[2];                  /* 36 */
    int ru_pos[2];                  /* 44 */
    int ru_tex[2];                  /* 52 */
    int name_msg_id;                /* 60 */
    TEX_MNG *pTexMng;               /* 64 */
    void *pTexList;                 /* 68 */
    unsigned char aTexListName[64]; /* 72 */
    unsigned char aTexFileName[32]; /* 136 */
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
int Menu_GetGetItemId(void);
int Menu_GetNowDocId(void);
enum _MENU_RELOAD_MAP_TYPE_EN Menu_GetMapTexSorL(void);
int Menu_CheckVisitMap(int tex_id);
void Menu_GetTexCenter(int tex_id, float *center);
int Menu_GetTexId_now(void);
struct _MM_TEX_INFO_ST *Menu_GetTexInfo(int tex_id);
int Menu_GetNowMapTexId(int map_id);
struct _MENU_MAP_DATA_ST *Menu_GetMapData(void);

#endif /* SEIMEI_MENU_UTIL_H */
