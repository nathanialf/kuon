/*
 * Msg.h (header name derived: the image names only Msg.c)
 *
 * The queue of messages, and the one being drawn.
 */
#pragma once

#include "List.h"
#include "MsgFile.h"
#include "sce/libvu0.h"

#define MSG_SELECT_MAX 64 /* derived name */

enum _MSG_STATE_EN {
    MSG_MNG__MSG_STATE__NONE,
    MSG_MNG__MSG_STATE__EXEC_START,
    MSG_MNG__MSG_STATE__EXEC_INIT,
    MSG_MNG__MSG_STATE__EXEC_WAIT,
    MSG_MNG__MSG_STATE__EXEC_END,
    MSG_MNG__MSG_STATE__EXEC_TERMINATE,
    MSG_MNG__MSG_STATE__LIST,
};

struct msg_data_flag_tag {
    unsigned int wait_until_exec_wait : 1;
    unsigned int overwrite : 1;
    unsigned int reserve : 30;
};

struct _MSG_DATA_ST {
    int priority;
    enum _MSG_STATE_EN state;
    unsigned int proc_id;
    int counter;
    int counter2;
    struct msg_data_flag_tag msg_data_flag;
    int msg_id;
    int id1;
    int id2;
    int id3;
    float fdata1;
    float fdata2;
    float fdata3;
    unsigned int user_data;
#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
    unsigned int print_msg_len;
    int dmy[7];
#endif
};

struct _MSG_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    struct _MSG_FILE_MNG_ST *pMsgFileMng;
    unsigned int msg_data_num;
    struct _MSG_DATA_ST *pMsgDataBuf;
    struct _LIST_MNG_ST list_mng;
    struct _MSG_DATA_ST now_draw_msg;
    unsigned int str_max_length;
#ifdef VERSION_JPN
    char *pFileStr;
    char *pWorkStr;
    char *pDrawStr;
#else
    unsigned short *pFileStr;
    unsigned short *pWorkStr;
    unsigned short *pDrawStr;
#endif
    sceVu0FVECTOR draw_pos;
    unsigned int buf_on;
    unsigned int msg_mng_state;
    int befor_select;
    int select;
    int select_num;
#ifdef VERSION_JPN
    char *aSelectPtr[MSG_SELECT_MAX];
#else
    unsigned short *aSelectPtr[MSG_SELECT_MAX];
#endif
    int msg_clear_counter;
};

int MsgMng_Initialize(struct _MSG_MNG_ST *pMsgMng);
int MsgMng_Init(struct _MSG_MNG_ST *pMsgMng, struct _MSG_FILE_MNG_ST *pMsgFileMng,
                unsigned int msg_data_num, unsigned int str_max_length, float *draw_pos);
int MsgMng_Update(struct _MSG_MNG_ST *pMsgMng);
int MsgMng_Draw(struct _MSG_MNG_ST *pMsgMng);
int MsgMng_Delete(struct _MSG_MNG_ST *pMsgMng);
int MsgMng_SendMsg(struct _MSG_MNG_ST *pMsgMng, struct _MSG_DATA_ST msg_data);
int MsgMng_MsgClearCounterUp(struct _MSG_MNG_ST *pMsgMng);
int MsgMng_ClearList(struct _MSG_MNG_ST *pMsgMng);
