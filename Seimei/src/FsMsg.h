/*
 * FsMsg.h (header name derived: the image names only FsMsg.c)
 *
 * The message file: blocks of message numbers and the offsets of their strings.
 */
#pragma once

struct _FS_MSG_HEADER_ST {
    int version;
    int fileSize;
    unsigned char charCode;
    unsigned char isBigEndian;
    short userTagNum;
    int blockNum;
    int dataNum;
    int iOffset;
    unsigned int reserved;
};

struct _FS_MSG_BLOCK_ST {
    int begin;
    int low;
    int high;
};

int FsMsgGet(unsigned short **pMsgPtr, void *pFileBuf, int msgID);
