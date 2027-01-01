/*
 * MsgFile.h (header name derived: the image names only MsgFile.c)
 *
 * The message files that are open, and the texture they share.
 */
#pragma once

#include "util.h"

struct _MSG_FILE_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    unsigned int msg_file_num;
    unsigned char **pMsgFileBuf;
    unsigned char *pTexBuf;
    int tex_id;
};

int MsgFileMng_Init(struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned int msg_file_num);
int MsgFileMng_Delete(struct _MSG_FILE_MNG_ST *pMsgFileMng);
int MsgFileMng_ReadMsgFile(struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned int buffer_id,
                           char *pFileName);
int MsgFileMng_GetMsgData(struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned short **pFileStr,
                          int msg_id);
unsigned short *MsgFileMng_GetMsgStr(struct _MSG_FILE_MNG_ST *pMsgFileMng, int msg_id);
int MsgFileMng_GetTexId(struct _MSG_FILE_MNG_ST *pMsgFileMng);
