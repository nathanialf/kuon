/*
 * KuonMsg.h (header name derived: the image names only KuonMsg.c)
 *
 * The game's own message manager: its files, and sending a message by number.
 */
#pragma once

#include "Msg.h"

enum _KUON_MSG__USER_DATA_EN {
    KUON_MSG__USER_DATA__PLAYER_RESTART_OFF = 0x1,
    KUON_MSG__USER_DATA__SET_MDL_ANIM_ID_START_PLAY = 0x2,
    KUON_MSG__USER_DATA__SET_MDL_ANIM_ID_END_PLAY = 0x4,
    KUON_MSG__USER_DATA__SET_ARG_ID3 = 0x8,
    KUON_MSG__USER_DATA__VOICE_ON = 0x10,
    KUON_MSG__USER_DATA__05 = 0x20,
    KUON_MSG__USER_DATA__06 = 0x40,
    KUON_MSG__USER_DATA__07 = 0x80,
    KUON_MSG__USER_DATA__08 = 0x100,
    KUON_MSG__USER_DATA__09 = 0x200,
    KUON_MSG__USER_DATA__10 = 0x400,
    KUON_MSG__USER_DATA__11 = 0x800,
    KUON_MSG__USER_DATA__12 = 0x1000,
    KUON_MSG__USER_DATA__13 = 0x2000,
    KUON_MSG__USER_DATA__14 = 0x4000,
    KUON_MSG__USER_DATA__15 = 0x8000,
};

struct _KUON_MSG_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    struct _MSG_MNG_ST msg_mng_test;
    struct _MSG_FILE_MNG_ST msg_file;
};

extern struct _KUON_MSG_MNG_ST s_KnMsgMng;

int KnMsgMng_Initialize(void);
int KnMsgMng_Init(void);
int KnMsgMng_Update(void);
int KnMsgMng_Draw(void);
int KnMsgMng_SendMsg(int id);
int KnMsgMng_SendMsgEx(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data);
int KnMsgMng_SendMsgEx_SetMdlId_AnimId(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data,
                                       int mdl_id, int anim_id);
int KnMsgMng_SendMsgEx_SetArg3(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data,
                               int arg3);
int KnMsgMng_SendMsgExEx(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data, int gene_id1,
                         int gene_id2, int gene_id3, float gene_fdata1, float gene_fdata2,
                         float gene_fdata3);
unsigned short *KnMsgMng_GetMsgStr(int msg_id);
int KnMsgMng_GetSelectNum(void);
int KnMsgMng_MsgClear(void);
int KnMsgMng_MsgAllClear(void);
int KnMsgMng_CheckMsgNone(void);
unsigned short **KnMsgMng_GetMapNameMsg(void);

/* TmpMenu.c's, whose header is not in the tree yet. */
enum _TMP_MENU__UDDRAW_ORDER_EN {
    TMP_MENU__UDDRAW_ORDER__ON,
    TMP_MENU__UDDRAW_ORDER__OFF,
    TMP_MENU__UDDRAW_ORDER__OFF_FORCE,
};

struct _TMP_MENU_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    int DrawState;
    unsigned char **pTmpMenuFileBuf;
    float draw_up_rate;
    unsigned char dmy[12];
};

extern struct _TMP_MENU_MNG_ST g_TmpMenuMng;

int TmpMenuMng_SetUDBlackDraw(struct _TMP_MENU_MNG_ST *pTmpMenuMng,
                              enum _TMP_MENU__UDDRAW_ORDER_EN order);
