#include "FsMsg.h"














































































int FsMsgGet(unsigned short **pMsgPtr, void *pFileBuf, int msgID)
{
    struct _FS_MSG_HEADER_ST *pHeader = pFileBuf;
    struct _FS_MSG_BLOCK_ST *blockAry = (struct _FS_MSG_BLOCK_ST *)(pHeader + 1);
    int *offsetAry = (int *)((char *)pFileBuf + pHeader->iOffset);
    int low = 0;
    int high = pHeader->blockNum - 1;
    int cur;

    *pMsgPtr = 0;
    while (low <= high)
    {
        cur = (low + high) / 2;
        if (msgID > blockAry[cur].high) {
            low = cur + 1; }
        else if (msgID < blockAry[cur].low) {
            high = cur - 1; }

        else
        {
            if (offsetAry[blockAry[cur].begin + (msgID - blockAry[cur].low)] == 0)
                return -3;
            *pMsgPtr = (unsigned short *)((char *)pFileBuf + offsetAry[blockAry[cur].begin + (msgID - blockAry[cur].low)]);
            return 0;
        }
    }
    return -2;
}
