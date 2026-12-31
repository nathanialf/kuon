/*
 * MenuCtrl.h
 *
 * One control of a menu: the items it holds and the cursor on them. The image does not name its headers: this one's name is
 * derived from the source it declares for (MenuCtrl.c).
 */
#ifndef SEIMEI_MENUCTRL_H
#define SEIMEI_MENUCTRL_H

#include "MenuItem.h"

enum _MENU_CTRL_STATE_EN {
    MENU_CTRL_MNG__MENU_CTRL_STATE__NONE = 0,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT = 1,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START_INIT = 2,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START = 3,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START_TERMINATE = 4,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT_INIT = 5,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT = 6,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT_TERMINATE = 7,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT = 8,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END = 9,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_TERMINATE = 10,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE = 11,
    MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_DUMMY = 12,
};

struct _MENU_CTRL_DATA_ST {
    int temp_wait;      /* 0 */
    int get_goto_order; /* 4 */
    float size;         /* 8 */
    float colR;         /* 12 */
    float colG;         /* 16 */
    float colB;         /* 20 */
    float colA;         /* 24 */
    int cloth_wait;     /* 28 */
    int dmy2[8];        /* 32 */
};

struct _MENU_CTRL_MNG_ST {
    struct _MNG_STATE_ST mng_state;         /* 0 */
    unsigned char *pMenuCtrlFileBuf;        /* 32 */
    int file_id;                            /* 36 */
    int menu_file_id;                       /* 40 */
    struct _MENU_CTRL_DATA_ST MenuCtrlData; /* 44 */
    struct _MENU_ITEM_MNG_ST *pMenuItemMng; /* 108 */
    enum _MENU_CTRL_STATE_EN state;         /* 112 */
    int *pTexIdList;                        /* 116 */
    int now_cursor_id;                      /* 120 */
    int force_change_cursor_id;             /* 124 */
    int check_cursor_id;                    /* 128 */
    enum _MENU_CTRL_STATE_EN state_order;   /* 132 */
    int key_enable;                         /* 136 */
    unsigned char **pMenuTexlistBuf;        /* 140 */
};

struct _MENU_CTRL_GET_SET_DATA_ST {
    enum _MENU_CTRL_STATE_EN get_state; /* 0 */
    int get_goto;                       /* 4 */
    int get_goto_order;                 /* 8 */
    int get_call_menu_id;               /* 12 */
    int dmy2[7];                        /* 16 */
};

struct menu_ctrl_file_header_flag_tag {
    unsigned int no_update : 1; /* 0 */
    unsigned int reserve : 31;  /* 0 */
};

struct _MENU_CTRL_FILE_HEADER_ST {
    unsigned long magic_code;                               /* 0 */
    unsigned long file_size;                                /* 8 */
    unsigned short version_id;                              /* 16 */
    unsigned short ctrl_type;                               /* 18 */
    unsigned int item_num;                                  /* 20 */
    unsigned int data_offset;                               /* 24 */
    struct menu_ctrl_file_header_flag_tag header_data_flag; /* 28 */
    unsigned int id;                                        /* 32 */
    unsigned int default_item_id;                           /* 36 */
    int pos_x;                                              /* 40 */
    int pos_y;                                              /* 44 */
    int anim_num;                                           /* 48 */
    int tex_num;                                            /* 52 */
    unsigned int restart_default_item_id_on;                /* 56 */
    unsigned int draw_priority_num;                         /* 60 */
    unsigned char aTexDirName[64];                          /* 64 */
    int ctrl_init_time;                                     /* 128 */
    int ctrl_end_time;                                      /* 132 */
    int cloth_wait_time_init;                               /* 136 */
    int cloth_wait_time_end;                                /* 140 */
    int dmy1[4];                                            /* 144 */
    int system_fade_in_time;                                /* 160 */
    int system_fade_out_time;                               /* 164 */
    int alpha_fade_on;                                      /* 168 */
    int dmy2[1];                                            /* 172 */
    int init_se_id;                                         /* 176 */
    int end_se_id;                                          /* 180 */
    int dmy3[2];                                            /* 184 */
};

struct menu_ctrl_param_flag_tag {
    unsigned int decide_end : 1;      /* 0 */
    unsigned int cancel_end : 1;      /* 0 */
    unsigned int up_end : 1;          /* 0 */
    unsigned int down_end : 1;        /* 0 */
    unsigned int left_end : 1;        /* 0 */
    unsigned int right_end : 1;       /* 0 */
    unsigned int option_end : 1;      /* 0 */
    unsigned int check_cursol_on : 1; /* 0 */
    unsigned int reserve : 24;        /* 0 */
};

struct _MENU_CTRL_PARAM_ST {
    int id;                                               /* 0 */
    unsigned int item_type;                               /* 4 */
    unsigned int type_data_id;                            /* 8 */
    int linked_item_id;                                   /* 12 */
    int item_state_end_change_type;                       /* 16 */
    int item_state_end_change_id;                         /* 20 */
    int item_state_none_change_type;                      /* 24 */
    int item_state_none_change_id;                        /* 28 */
    int ctrl_move_decide;                                 /* 32 */
    int ctrl_move_cancel;                                 /* 36 */
    int ctrl_move_up;                                     /* 40 */
    int ctrl_move_down;                                   /* 44 */
    int ctrl_move_left;                                   /* 48 */
    int ctrl_move_right;                                  /* 52 */
    int draw_priority;                                    /* 56 */
    struct menu_ctrl_param_flag_tag menu_ctrl_param_flag; /* 60 */
    int item_move_decide;                                 /* 64 */
    int item_move_cancel;                                 /* 68 */
    int item_move_up;                                     /* 72 */
    int item_move_down;                                   /* 76 */
    int item_move_left;                                   /* 80 */
    int item_move_right;                                  /* 84 */
    unsigned int item_break_on;                           /* 88 */
    int item_move_option;                                 /* 92 */
    int func_exe_decide;                                  /* 96 */
    int func_exe_cancel;                                  /* 100 */
    int func_exe_up;                                      /* 104 */
    int func_exe_down;                                    /* 108 */
    int func_exe_left;                                    /* 112 */
    int func_exe_right;                                   /* 116 */
    unsigned int func_break_on;                           /* 120 */
    int func_exe_option;                                  /* 124 */
};

struct menu_texlist_param_tag {
    unsigned int read_list_on : 1; /* 0 */
    unsigned int reserve : 31;     /* 0 */
};

struct _MENU_CTRL_TEXLIST_PARAM_ST {
    struct menu_texlist_param_tag menu_ctrl_texlist_param_flag; /* 0 */
    int draw_priority;                                          /* 4 */
    unsigned int load_per_list_on;                              /* 8 */
    int dmy[1];                                                 /* 12 */
    char aFilename[64];                                         /* 16 */
};

struct menu_tex_param_tag {
    unsigned int read_tex_on : 1; /* 0 */
    unsigned int reserve : 31;    /* 0 */
};

struct _MENU_CTRL_TEX_PARAM_ST {
    struct menu_tex_param_tag menu_ctrl_tex_param_flag; /* 0 */
    int draw_priority;                                  /* 4 */
    int dmy[2];                                         /* 8 */
    char aFilename[64];                                 /* 16 */
};

int MenuCtrlMng_Initialize(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng);
int MenuCtrlMng_Init(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, int file_id, int menu_file_id,
                     unsigned char *pPath);
int MenuCtrlMng_GetTexId(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng);
int MenuCtrlMng_Update(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng,
                       struct _MENU_CTRL_GET_SET_DATA_ST *pCtrlGS, int key_enable);
int MenuCtrlMng_Draw(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng);
int MenuCtrlMng_Delete(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng);
void MenuCtrlMng_SetForceChangeCursorId(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, int id);

#endif /* SEIMEI_MENUCTRL_H */
