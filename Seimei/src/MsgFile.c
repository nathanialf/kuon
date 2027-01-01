#include "MsgFile.h"
#include "File.h"
#include "FsMsg.h"
#include "Memory.h"
#include "Tex.h"
#include "sce/stddef.h"

/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
static struct _MSG_FILE_MNG_ST s_MsgFileMng;

static int MsgFileMng_Alloc(struct _MSG_FILE_MNG_ST *pMsgFileMng);
static void MsgFileMng_Free(struct _MSG_FILE_MNG_ST *pMsgFileMng);








































int MsgFileMng_Init(struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned int msg_file_num)
{



    if (msg_file_num == 0) return 0;



    MngState_Init(&pMsgFileMng->mng_state);
    pMsgFileMng->msg_file_num = msg_file_num;
    pMsgFileMng->tex_id = -1;


    if (MsgFileMng_Alloc(pMsgFileMng) != 1)
    {
        MsgFileMng_Delete(pMsgFileMng);

        return 0;
    }


    pMsgFileMng->mng_state.state = 2;

    return 1;

}










static int MsgFileMng_Alloc(struct _MSG_FILE_MNG_ST *pMsgFileMng)
{
    int i;




    MsgFileMng_Free(pMsgFileMng);




    if ((pMsgFileMng->pMsgFileBuf = MemAlloc(pMsgFileMng->msg_file_num * sizeof(unsigned char *))) == NULL) return 0;


    {
        char aFilename[256] = "msg\\fe_in_0000.tm2";
        TEX_MNG *pTexMng;
        FileRead(aFilename, -1, &pMsgFileMng->pTexBuf, 1, -1, FILETYPE_MSG_TEX, 0);
        if (pMsgFileMng->pTexBuf)
        {
            SetTm2Data(NULL, (TM2_PICTURE *)pMsgFileMng->pTexBuf, aFilename);
            pTexMng = GetTexMngByBaseName(NULL, aFilename);
            if (pTexMng) pMsgFileMng->tex_id = pTexMng->id;
            else pMsgFileMng->tex_id = -1;
        }
    }

    for (i = 0; i < pMsgFileMng->msg_file_num; i++)
    {
        pMsgFileMng->pMsgFileBuf[i] = NULL;
    }


    return 1;

}










static void MsgFileMng_Free(struct _MSG_FILE_MNG_ST *pMsgFileMng)
{
    int i;
    TEX_MNG *pTexMng;







    if (pMsgFileMng->tex_id != -1)
    {
        pTexMng = GetTexMngByID(pMsgFileMng->tex_id);
        if (!pTexMng) return;
        pTexMng->bUse = 0;
        MEM_FREE(pMsgFileMng->pTexBuf)
    }
    if (pMsgFileMng->pMsgFileBuf)
    {
        for (i = 0; i < pMsgFileMng->msg_file_num; i++)
        {
            MEM_FREE(pMsgFileMng->pMsgFileBuf[i])
        }
    }
    MEM_FREE(pMsgFileMng->pMsgFileBuf)



}




























































int MsgFileMng_Delete(struct _MSG_FILE_MNG_ST *pMsgFileMng)
{










    MsgFileMng_Free(pMsgFileMng);








    pMsgFileMng->mng_state.state = 0;
    return 1;

}
















int MsgFileMng_ReadMsgFile(struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned int buffer_id,
                           char *pFileName)
{


    if (!pMsgFileMng) return 0;

    if (buffer_id >= pMsgFileMng->msg_file_num)


        return 0;





    if (!pFileName)
    {
        MEM_FREE(pMsgFileMng->pMsgFileBuf[buffer_id])
        return 1;
    }



    if (pMsgFileMng->pMsgFileBuf[buffer_id])
        MEM_FREE(pMsgFileMng->pMsgFileBuf[buffer_id])
#ifdef VERSION_JPN
    if (!ReadFile(&pMsgFileMng->pMsgFileBuf[buffer_id], pFileName)) return 0;
#else
    if (!ReadFile(&pMsgFileMng->pMsgFileBuf[buffer_id], pFileName, FILETYPE_MSG)) return 0;
#endif
    return 1;




}












int MsgFileMng_GetMsgData(struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned short **pFileStr,
                          int msg_id)
{
    int i;

    if (!pMsgFileMng) return 0;




    for (i = 0; i < pMsgFileMng->msg_file_num; i++)
    {
        if (pMsgFileMng->pMsgFileBuf[i] &&
            FsMsgGet(pFileStr, pMsgFileMng->pMsgFileBuf[i], (unsigned int)msg_id) >= 0)
            break;
    }



    return i != pMsgFileMng->msg_file_num;




}












unsigned short *MsgFileMng_GetMsgStr(struct _MSG_FILE_MNG_ST *pMsgFileMng, int msg_id)
{
    unsigned int i;
    unsigned short *tmpStrP;
    for (i = 0; i < pMsgFileMng->msg_file_num; i++)
    {
        if (pMsgFileMng->pMsgFileBuf[i] &&
            FsMsgGet(&tmpStrP, pMsgFileMng->pMsgFileBuf[i], (unsigned int)msg_id) >= 0)
            break;
    }
    if (i == pMsgFileMng->msg_file_num)


        tmpStrP = NULL;

    return tmpStrP;
}



int MsgFileMng_GetTexId(struct _MSG_FILE_MNG_ST *pMsgFileMng)
{
    return pMsgFileMng->tex_id;
}
