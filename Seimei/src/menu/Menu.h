/*
 * Menu.h
 *
 * One menu: the controls its file describes and the walk between them. The image does not name its headers: this one's name is
 * derived from the source it declares for (Menu.c).
 */
#ifndef SEIMEI_MENU_H
#define SEIMEI_MENU_H

#include "MenuCtrl.h"
#include "sce/libvu0.h"

struct menu_file_header_flag_tag {
    unsigned int no_update : 1;             /* 0 */
    unsigned int open_order_update_off : 1; /* 0 */
    unsigned int open_order_key_off : 1;    /* 0 */
    unsigned int reserve : 29;              /* 0 */
};

struct _MENU_FILE_HEADER_ST {
    unsigned long magic_code;                          /* 0 */
    unsigned long file_size;                           /* 8 */
    unsigned short version_id;                         /* 16 */
    unsigned short dmy1;                               /* 18 */
    unsigned int ctrl_num;                             /* 20 */
    unsigned int data_offset;                          /* 24 */
    struct menu_file_header_flag_tag header_data_flag; /* 28 */
};

struct menu_param_flag_tag {
    unsigned int decide_restart : 1; /* 0 */
    unsigned int cancel_restart : 1; /* 0 */
    unsigned int reserve : 30;       /* 0 */
};

struct _MENU_PARAM_ST {
    int id;                                     /* 0 */
    int dmy2;                                   /* 4 */
    int menu_id;                                /* 8 */
    int dmy;                                    /* 12 */
    int child_id;                               /* 16 */
    int sibling_id;                             /* 20 */
    int parent_id;                              /* 24 */
    struct menu_param_flag_tag menu_param_flag; /* 28 */
};

struct _MENU_DATA_ST {
    int dmy1[8]; /* 0 */
    int dmy2[8]; /* 32 */
};

struct _MENU_MNG_ST {
    struct _MNG_STATE_ST mng_state;         /* 0 */
    struct _MENU_DATA_ST MenuData;          /* 32 */
    unsigned char *pMenuFileBuf;            /* 96 */
    struct _MENU_CTRL_MNG_ST *pMenuCtrlMng; /* 100 */
    struct _MENU_MNG_ST *pMenuMng_Open;     /* 104 */
    int file_id;                            /* 108 */
    int now_ctrl_node;                      /* 112 */
    int update_off;                         /* 116 */
    int key_off;                            /* 120 */
};

int MenuMng_Initialize(struct _MENU_MNG_ST *pMenuMng);
int MenuMng_Init(struct _MENU_MNG_ST *pMenuMng, int file_id, unsigned char *pPath);
int MenuMng_Update(struct _MENU_MNG_ST *pMenuMng);
int MenuMng_Draw(struct _MENU_MNG_ST *pMenuMng);
int MenuMng_Delete(struct _MENU_MNG_ST *pMenuMng);
int MenuMng_PlayMenu(struct _MENU_MNG_ST *pMenuMng, struct _MENU_MNG_ST *pMenuMng_Open);
int MenuMng_GetTexId(struct _MENU_MNG_ST *pMenuMng);
int MenuMng_GetCursorId(struct _MENU_MNG_ST *pMenuMng, int ctrl);
int MenuMng_CheckCtrlPlay(struct _MENU_MNG_ST *pMenuMng, int ctrl);
int MenuMng_CheckCtrlPlayWait(struct _MENU_MNG_ST *pMenuMng, int ctrl);
sceVu0FVECTOR *MenuMng_GetDrawPos(struct _MENU_MNG_ST *pMenuMng, int ctrl, int item);

#endif /* SEIMEI_MENU_H */
