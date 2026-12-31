/*
 * msg_util.h (header name derived: the image names only msg_util.c)
 *
 * What a message does to the game while it is on the screen.
 */
#pragma once

#include "Msg.h"
#include "sce/string.h"

/* The length of a two-byte string.  Derived name: the image has no copy of this function. */
static int MsgStrLen(const unsigned short *pStr)
{
    int len;

    for (len = 0; pStr[len] != 0; len++)
        ;
    return len;
}

/* Copies a two-byte string.  Derived name: the image has no copy of this function. */
static void MsgStrCpy(unsigned short *pDst, const unsigned short *pSrc)
{
#ifdef VERSION_JPN
    strcpy((char *)pDst, (const char *)pSrc);
#else
    memcpy(pDst, pSrc, MsgStrLen(pSrc) * sizeof(unsigned short) + sizeof(unsigned short));
#endif
}

int Msg_GetDizzyOffFlag(void);
/* Parameters without a use in the body keep the names of what the callers pass. */
void MSG_MNG__StartCallBack(int msg_id, unsigned int user_data, unsigned int sys_data, int gene_id1,
                            int gene_id2, int gene_id3, float fdata1, float fdata2, float fdata3,
                            struct _MSG_DATA_ST *pMsgData);
void MSG_MNG__EndCallBack(int msg_id, unsigned int user_data, unsigned int sys_data, int gene_id1,
                          int gene_id2, int gene_id3, float fdata1, float fdata2, float fdata3,
                          struct _MSG_DATA_ST *pMsgData);
void MSG_MNG__MsgWorkingCallBack(unsigned char *pMsg, unsigned int user_data, unsigned int sys_data,
                                 int gene_id1, int gene_id2, int gene_id3, float fdata1,
                                 float fdata2, float fdata3, struct _MSG_DATA_ST *pMsgData);
void Msg_DrawPageIcon(int pos_x, int pos_y);
