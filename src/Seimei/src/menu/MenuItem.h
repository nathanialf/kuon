/*
 * MenuItem.h
 *
 * One item of a menu: its parameters, its animation and its sprite. The image does not name its headers: this one's name is
 * derived from the source it declares for (MenuItem.c).
 */
#ifndef SEIMEI_MENUITEM_H
#define SEIMEI_MENUITEM_H

#include "Sprite.h"
#include "sce/libpkt.h"
#include "util.h"

enum _MENU_ITEM__RENDER_BREND__TYPE_EN {
    MENU_ITEM__RENDER_BREND_TYPE__ALPHA = 0,
    MENU_ITEM__RENDER_BREND_TYPE__ADD = 1,
    MENU_ITEM__RENDER_BREND_TYPE__SUB = 2,
    MENU_ITEM__RENDER_BREND_TYPE__DECAL = 3,
};

enum _MENU_ITEM_STATE_EN {
    MENU_ITEM_MNG__MENU_ITEM_STATE__NONE = 0,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT = 1,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_START_IN = 2,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_START = 3,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_START_OUT = 4,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_WAIT_IN = 5,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_WAIT = 6,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_WAIT_OUT = 7,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END_IN = 8,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END = 9,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END_OUT = 10,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_TERMINATE = 11,
    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_DUMMY = 12,
};

union _VARIABLE_UN {
    char _s8;
    short _s16;
    int _s32;
    long _s64;
    unsigned char _u8;
    unsigned short _u16;
    unsigned int _u32;
    unsigned int _u64;
    float _f32;
    u_long128 _u128;
    int _q128[4];
    unsigned char *_p8;
    void *_pv;
};

struct _MENU_ITEM_ANIM_ARRANGE_ST {
    int pos_x;  /* 0 */
    int pos_y;  /* 4 */
    int size_w; /* 8 */
    int size_h; /* 12 */
    int col_r;  /* 16 */
    int col_g;  /* 20 */
    int col_b;  /* 24 */
    int col_a;  /* 28 */
};

struct menu_ctrl_anim_flag_tag {
    unsigned int relative_pos_x : 1;  /* 0 */
    unsigned int relative_pos_y : 1;  /* 0 */
    unsigned int relative_size_x : 1; /* 0 */
    unsigned int relative_size_y : 1; /* 0 */
    unsigned int relative_cal_r : 1;  /* 0 */
    unsigned int relative_cal_g : 1;  /* 0 */
    unsigned int relative_cal_b : 1;  /* 0 */
    unsigned int relative_cal_a : 1;  /* 0 */
    unsigned int reserve : 24;        /* 0 */
};

struct _MENU_ITEM_ANIM_ST {
    int id;                                             /* 0 */
    int anim_type;                                      /* 4 */
    int frame_num;                                      /* 8 */
    float rate;                                         /* 12 */
    struct menu_ctrl_anim_flag_tag menu_ctrl_anim_flag; /* 16 */
    int next_anim_id;                                   /* 20 */
    int next_anim_play_num;                             /* 24 */
    int wait_through;                                   /* 28 */
    struct _MENU_ITEM_ANIM_ARRANGE_ST anim_arrange;     /* 32 */
};

struct _MENU_ITEM_DATA_ST {
    struct _MENU_ITEM_ANIM_ARRANGE_ST anim_arrange; /* 0 */
    int now_frame;                                  /* 32 */
    int now_anim_id;                                /* 36 */
    int now_tex_anim_counter;                       /* 40 */
    int anim_play_counter;                          /* 44 */
    int func_id;                                    /* 48 */
    float tex_u;                                    /* 52 */
    float tex_v;                                    /* 56 */
    float tex_w;                                    /* 60 */
    float tex_h;                                    /* 64 */
    union _VARIABLE_UN variable;                    /* 80 */
    int force_anim_id;                              /* 96 */
    float force_anim_ratio;                         /* 100 */
    float dmy;                                      /* 104 */
};

struct menu_ctrl_param_gene_flag_tag {
    unsigned int use_ctrl_arg_data : 1; /* 0 */
    unsigned int reserve : 31;          /* 0 */
};

struct _MENU_ITEM_PARAM_ST {
    int id;                                             /* 0 */
    int item_type;                                      /* 4 */
    struct menu_ctrl_param_gene_flag_tag mip_gene_flag; /* 8 */
    unsigned int set_item_data_on;                      /* 12 */
    int p_data;                                         /* 16 */
    unsigned int data_type;                             /* 20 */
    unsigned int special_proc_type;                     /* 24 */
    unsigned int blend_type;                            /* 28 */
    int bokasi_data;                                    /* 32 */
    int dmy4;                                           /* 36 */
    int center_flg;                                     /* 40 */
    int msg_id;                                         /* 44 */
    int start_anim_id;                                  /* 48 */
    int wait_anim_id;                                   /* 52 */
    int end_anim_id;                                    /* 56 */
    float font_scale;                                   /* 60 */
    int start_anim_play_num;                            /* 64 */
    int wait_anim_play_num;                             /* 68 */
    int end_anim_play_num;                              /* 72 */
    int font_size;                                      /* 76 */
    int select_se_id;                                   /* 80 */
    int decide_se_id;                                   /* 84 */
    int cancel_se_id;                                   /* 88 */
    unsigned int size_def_on;                           /* 92 */
    int start_func_id;                                  /* 96 */
    int wait_func_id;                                   /* 100 */
    int end_func_id;                                    /* 104 */
    unsigned short tex_uv_rrot_num;                     /* 108 */
    unsigned short tex_uv_rl_symmetry;                  /* 110 */
    int tex_index_id;                                   /* 112 */
    int tex_anim_type;                                  /* 116 */
    int tex_anim_x;                                     /* 120 */
    int tex_anim_y;                                     /* 124 */
    float tex_u;                                        /* 128 */
    float tex_v;                                        /* 132 */
    float tex_w;                                        /* 136 */
    float tex_h;                                        /* 140 */
    struct _MENU_ITEM_ANIM_ARRANGE_ST anim_arrange;     /* 144 */
    unsigned char item_name[64];                        /* 176 */
};

struct _menu_item_wati_flag_tag {
    unsigned int ctrl_decide : 1;    /* 0 */
    unsigned int ctrl_cancel : 1;    /* 0 */
    unsigned int ctrl_up : 1;        /* 0 */
    unsigned int ctrl_down : 1;      /* 0 */
    unsigned int ctrl_left : 1;      /* 0 */
    unsigned int ctrl_right : 1;     /* 0 */
    unsigned int ctrl_option : 1;    /* 0 */
    unsigned int item_decide : 1;    /* 0 */
    unsigned int item_cancel : 1;    /* 0 */
    unsigned int item_up : 1;        /* 0 */
    unsigned int item_down : 1;      /* 0 */
    unsigned int item_left : 1;      /* 0 */
    unsigned int item_right : 1;     /* 0 */
    unsigned int item_option : 1;    /* 0 */
    unsigned int exe_decide : 1;     /* 0 */
    unsigned int exe_cancel : 1;     /* 0 */
    unsigned int exe_up : 1;         /* 0 */
    unsigned int exe_down : 1;       /* 0 */
    unsigned int exe_left : 1;       /* 0 */
    unsigned int exe_right : 1;      /* 0 */
    unsigned int exe_option : 1;     /* 0 */
    unsigned int force_end_none : 1; /* 0 */
    unsigned int force_end_end : 1;  /* 0 */
    unsigned int through : 1;        /* 0 */
    unsigned int reserve : 18;       /* 4 */
};

struct _MENU_ITEM_MNG_ST {
    struct _MNG_STATE_ST mng_state;             /* 0 */
    struct _MENU_ITEM_PARAM_ST *pMenuItemParam; /* 32 */
    enum _MENU_ITEM_STATE_EN state;             /* 36 */
    struct _MENU_ITEM_DATA_ST MenuItemData;     /* 48 */
    int goto_id;                                /* 160 */
    enum _MENU_ITEM_STATE_EN state_order;       /* 164 */
    int *pParentPosX;                           /* 168 */
    int *pParentPosY;                           /* 172 */
    int *pAnimNum;                              /* 176 */
    struct _MENU_ITEM_ANIM_ST *pAnimList;       /* 180 */
    int *pTexIdList;                            /* 184 */
    struct _menu_item_wati_flag_tag wait_flag;  /* 188 */
    sceVu0FVECTOR old_draw_pos;                 /* 208 */
    int link_id;                                /* 224 */
};

struct _MENU_ITEM_GET_SET_DATA_ST {
    enum _MENU_ITEM_STATE_EN get_state;     /* 0 */
    enum _MENU_ITEM_STATE_EN get_old_state; /* 1 */
    int get_goto;                           /* 4 */
    int get_through;                        /* 8 */
    int dmy1[5];                            /* 12 */
    int dmy2[8];                            /* 32 */
};

int MenuItemMng_Initialize(struct _MENU_ITEM_MNG_ST *pMenuItemMng);
int MenuItemMng_Init(struct _MENU_ITEM_MNG_ST *pMenuItemMng,
                     struct _MENU_ITEM_PARAM_ST *pMenuItemParam, int *pParentPosX, int *pParentPosY,
                     int *pAnimNum, struct _MENU_ITEM_ANIM_ST *pAnimList, int *pTexIdList);
int MenuItemMng_Update(struct _MENU_ITEM_MNG_ST *pMenuItemMng,
                       struct _MENU_ITEM_GET_SET_DATA_ST *pItemGS);
int MenuItemMng_Draw(struct _MENU_ITEM_MNG_ST *pMenuItemMng, int tex_load_on, float p_size,
                     float p_colR, float p_colG, float p_colB, float p_colA);
int MenuItemMng_Delete(struct _MENU_ITEM_MNG_ST *pMenuItemMng);
void MenuItemMng_MakeAndKickSpritePacket(SPRITE *lpSp,
                                         enum _MENU_ITEM__RENDER_BREND__TYPE_EN blend_type,
                                         int load_vram_on);

#endif /* SEIMEI_MENUITEM_H */
