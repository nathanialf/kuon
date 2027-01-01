#include "Msg.h"
#include "Fade.h"
#include "Font.h"
#include "FsFont.h"
#include "Main.h"
#include "Memory.h"
#include "Pad.h"
#include "Sprite.h"
#include "TmpMenu.h"
#include "fslibvu0.h"
#include "msg_util.h"
#include "sce/stddef.h"
#include "sce/string.h"

struct _MSG_NODE_ST {
    unsigned int next;
    unsigned int prev;
    struct _MSG_DATA_ST msg_data;
};

enum _MBCharType { MBType_SB, MBType_DB1, MBType_DB2, MBType_ERR };

static char msgmng_error_str[256] = {0};
/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
struct _MSG_MNG_ST g_MsgMng;

static int MsgMng_Alloc(struct _MSG_MNG_ST *pMsgMng);
static void MsgMng_Free(struct _MSG_MNG_ST *pMsgMng);

/* Empties a message.  Derived name: the image has no copy of this function. */
static void MsgData_Init(struct _MSG_DATA_ST *pMsgData)
{
    if (pMsgData == NULL)
        return;
    pMsgData->msg_id = 0;
    pMsgData->state = MSG_MNG__MSG_STATE__NONE;
    pMsgData->id1 = 0;
    pMsgData->id2 = 0;
    pMsgData->id3 = 0;
    pMsgData->fdata1 = 0.0f;
    pMsgData->fdata2 = 0.0f;
    pMsgData->fdata3 = 0.0f;
}

/* The link removed this function.  The debug information has the node's record in this file, which only
   a function that takes or returns one gives.  Name, place and the form of the statement are derived;
   the rest of its text is not known. */
void MsgNode_Init(struct _MSG_NODE_ST *pMsgNode) /* derived name */
{
    pMsgNode->next = 0;
}

int MsgMng_Initialize(struct _MSG_MNG_ST *pMsgMng)
{
    int i;












    if (pMsgMng == NULL) return 0;



    pMsgMng->pMsgDataBuf = NULL;
    pMsgMng->pMsgFileMng = NULL;
    for (i = 0; i < MSG_SELECT_MAX; i++)
    {
        pMsgMng->aSelectPtr[i] = NULL;
    }

    return 1;
}
int MsgMng_Init(struct _MSG_MNG_ST *pMsgMng, struct _MSG_FILE_MNG_ST *pMsgFileMng, unsigned int msg_data_num, unsigned int str_max_length, float *draw_pos)
{
#ifdef VERSION_JPN
    static int init_flag = 0; /* derived name */
    unsigned int i;
#endif




    if (pMsgMng == NULL) return 0;
    if (pMsgFileMng == NULL) return 0;
    if (msg_data_num == 0) return 0;
    if (str_max_length == 1) return 0;




    MngState_Init(&pMsgMng->mng_state);
    pMsgMng->msg_data_num = msg_data_num;
    pMsgMng->str_max_length = str_max_length;
    fsvu0_CopyVectorF(pMsgMng->draw_pos, draw_pos);

    pMsgMng->msg_mng_state = 0;
    pMsgMng->befor_select = 0;
    pMsgMng->select = 0;
    pMsgMng->msg_clear_counter = 0;
#ifdef VERSION_JPN
    if (!init_flag)
    {
        init_flag = 1;
        pMsgMng->pMsgDataBuf = NULL;
        pMsgMng->pMsgFileMng = NULL;
        for (i = 0; i < MSG_SELECT_MAX; i++) pMsgMng->aSelectPtr[i] = NULL;
    }
#endif

    pMsgMng->pMsgFileMng = pMsgFileMng;

    if (MsgMng_Alloc(pMsgMng) != 1)
    {
        MsgMng_Delete(pMsgMng);

        return 0;
    }



    pMsgMng->mng_state.state = 2;

    return 1;

}










static int MsgMng_Alloc(struct _MSG_MNG_ST *pMsgMng)
{
    unsigned int i;
    if (pMsgMng == NULL) return 0;




    MsgMng_Free(pMsgMng);




    if ((pMsgMng->pWorkStr = MemAlloc(pMsgMng->str_max_length * 2 * sizeof(unsigned short) + 1)) == NULL) return 0;
    pMsgMng->pWorkStr[0] = 0;
    if ((pMsgMng->pDrawStr = MemAlloc(pMsgMng->str_max_length * 2 * sizeof(unsigned short) + 1)) == NULL) return 0;
    pMsgMng->pDrawStr[0] = 0;

    if ((pMsgMng->pMsgDataBuf = MemAlloc(pMsgMng->msg_data_num * sizeof(struct _MSG_DATA_ST))) == NULL) return 0;
    for (i = 0; i < pMsgMng->msg_data_num; i++)
    {
        MsgData_Init(&pMsgMng->pMsgDataBuf[i]);
    }
    MsgData_Init(&pMsgMng->now_draw_msg);


    ListMng_Init(&pMsgMng->list_mng, pMsgMng->pMsgDataBuf, pMsgMng->msg_data_num,
                 sizeof(struct _MSG_DATA_ST), 0, LIST_MNG__LIST_TYPE__PRIORITY_QUEUE,
                 TYPE_TYPE__U32);
    return 1;

}

/* The bytes of a Shift JIS character.  Derived names: the image has no copy of these functions. */
static int IsMBLead(unsigned char c)
{
    if ((unsigned char)(c - 0x81) < 0x1E)
        return 1;
    if ((unsigned char)(c - 0xE0) < 0x1C)
        return 1;
    return 0;
}

static int IsMBTrail(unsigned char c) /* derived name */
{
    if ((unsigned char)(c - 0x40) < 0x3E)
        return 1;
    if ((unsigned char)(c - 0x80) < 0x6C)
        return 1;
    return 0;
}

static int IsMBSecond(unsigned char *pStr, int pos) /* derived name */
{
    int i;

    if (!IsMBLead(pStr[pos - 1]))
        return 0;
    i = pos - 1;
    do
    {
        i--;
        if (i < 0)
            break;
    } while (IsMBLead(pStr[i]));
    return (pos - 1 - i) & 1;
}

#ifdef VERSION_JPN
static int IsMBFirst(unsigned char *pStr, int pos) /* derived name */
{
    int i;

    if (!IsMBLead(pStr[pos]))
        return 0;

    i = pos;
    do
    {
        i--;
        if (i < 0)
            break;
    } while (IsMBLead(pStr[i]));

    return (pos - i) & 1;
}

#endif
static enum _MBCharType GetMBCharType(unsigned char *pStr, int pos) /* derived name */
{
    if (pos > 0 && IsMBSecond(pStr, pos))
    {
        return IsMBTrail(pStr[pos]) ? MBType_DB2 : MBType_ERR;
    }
    if (IsMBLead(pStr[pos]))
        return MBType_DB1;
    return MBType_SB;
}




































int MsgMng_Update(struct _MSG_MNG_ST *pMsgMng)
{
    struct _MSG_DATA_ST *pNowMsgData;
    unsigned int i;
    if (pMsgMng == NULL) return 0;

    if (MngState_UpdateExeCheck(&pMsgMng->mng_state) != 1) return 0;



restart:
    pNowMsgData = &pMsgMng->now_draw_msg;









    pMsgMng->select_num = 0;

    switch (pMsgMng->now_draw_msg.proc_id)
    {
    case 0:

        switch (pNowMsgData->state)
        {
        case MSG_MNG__MSG_STATE__NONE:
            break;







        case MSG_MNG__MSG_STATE__EXEC_START:
            pMsgMng->pWorkStr[0] = 0;
            pMsgMng->select = 0;
            for (i = 0; i < MSG_SELECT_MAX; i++)
            {
                pMsgMng->aSelectPtr[i] = NULL;
            }

#ifdef VERSION_JPN
            if (!MsgFileMng_GetMsgData(pMsgMng->pMsgFileMng, (unsigned short **)&pMsgMng->pFileStr, pNowMsgData->msg_id))
#else
            if (!MsgFileMng_GetMsgData(pMsgMng->pMsgFileMng, &pMsgMng->pFileStr, pNowMsgData->msg_id))
#endif
            {
#ifdef VERSION_JPN
                pMsgMng->pFileStr = msgmng_error_str;
#else
                pMsgMng->pFileStr = (unsigned short *)msgmng_error_str;
#endif
                pMsgMng->pDrawStr[0] = 0;
            }

            pNowMsgData->counter = pMsgMng->str_max_length;

#if defined(VERSION_KOR) || defined(VERSION_JPN)
            pNowMsgData->counter2 = 3;
#else
            pNowMsgData->print_msg_len = 0;

            pNowMsgData->counter2 = 2;
#endif



            MSG_MNG__StartCallBack(pNowMsgData->msg_id, pNowMsgData->user_data, pMsgMng->msg_mng_state, pNowMsgData->id1, pNowMsgData->id2, pNowMsgData->id3, pNowMsgData->fdata1, pNowMsgData->fdata2,
                                   pNowMsgData->fdata3, pNowMsgData);
            pNowMsgData->state = MSG_MNG__MSG_STATE__EXEC_INIT;

            pMsgMng->pDrawStr[0] = 0;
            break;




        case MSG_MNG__MSG_STATE__EXEC_INIT:

            if (pNowMsgData->counter > 0)
            {
                int j;
#ifdef VERSION_JPN
                strcpy(pMsgMng->pWorkStr, pMsgMng->pFileStr);
#else
                MsgStrCpy(pMsgMng->pWorkStr, pMsgMng->pFileStr);
#endif
                MSG_MNG__MsgWorkingCallBack((unsigned char *)pMsgMng->pWorkStr, pNowMsgData->user_data, pMsgMng->msg_mng_state, pNowMsgData->id1, pNowMsgData->id2, pNowMsgData->id3, pNowMsgData->fdata1, pNowMsgData->fdata2, pNowMsgData->fdata3, pNowMsgData);
#ifdef VERSION_JPN
                strcpy(pMsgMng->pDrawStr, pMsgMng->pWorkStr);
#else
                MsgStrCpy(pMsgMng->pDrawStr, pMsgMng->pWorkStr);
#endif




                pMsgMng->select_num = 0;
                for (j = 0; j < pMsgMng->str_max_length; j++)
                {

#ifdef VERSION_JPN
                    if (GetMBCharType((unsigned char *)pMsgMng->pDrawStr, j) != MBType_SB)
                        continue;
#endif
                    if (pMsgMng->pDrawStr && pMsgMng->pDrawStr[j] == '@')
                    {
                        pMsgMng->pDrawStr[j] = 0;
                        break;
                    }
                    if (pMsgMng->pFileStr && pMsgMng->pFileStr[j] == 0)
                        break;
                }




















#ifdef VERSION_JPN
                i = strlen(pMsgMng->pDrawStr);
#else
                i = MsgStrLen(pMsgMng->pDrawStr);
#endif
                if (g_TmpMenuMng.draw_up_rate == 1.0f)
                {
                    pNowMsgData->counter2--;
                }
                else
                {
                    pMsgMng->pDrawStr[0] = 0;

                    break;
                }
                if (pNowMsgData->counter2 == 0)
                {
                    pNowMsgData->counter--;

#ifdef VERSION_KOR















                    pNowMsgData->counter2 = 3;
#elif defined(VERSION_JPN)
                    while (!IsMBFirst((unsigned char *)pMsgMng->pDrawStr, pMsgMng->str_max_length - pNowMsgData->counter))
                    {
                        if (pNowMsgData->counter == 0)
                            break;
                        pNowMsgData->counter--;
                    }
                    pNowMsgData->counter2 = 3;
#else
                    pNowMsgData->print_msg_len++;















                    pNowMsgData->counter2 = 2;
#endif
                }





#if defined(VERSION_KOR) || defined(VERSION_JPN)
                pMsgMng->pDrawStr[pMsgMng->str_max_length - pNowMsgData->counter] = 0;
#endif
                if (i <= pMsgMng->str_max_length - pNowMsgData->counter)
                {
                    pNowMsgData->counter = 0;

#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
                    pNowMsgData->print_msg_len = 100000;
#endif

                }

                {
                    int i;

                    for (i = 0; i < pMsgMng->str_max_length; i++)
                    {
                        if (GetMBCharType((unsigned char *)pMsgMng->pFileStr, i) == MBType_SB)
                        {

                            if (pMsgMng->pFileStr && pMsgMng->pFileStr[i] == '\n') { pMsgMng->msg_mng_state |= 4; break; }
                            if (pMsgMng->pFileStr && pMsgMng->pFileStr[i] == 0)



                                break;
                        }
                    }
                }
                {
                    PADDATA *lpPad = lpPadData[GameSt.padport];
                    if (((GameSt.GameMode == GAME_MODE_GAME || GameSt.GameMode == GAME_MODE_RIDDLE) && !GameSt.Pause && (lpPad->edge.bit.Rright || lpPad->edge.bit.Rdown)) || pMsgMng->msg_clear_counter > 0)
                    {
                        pNowMsgData->counter = 0;

#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
                        pNowMsgData->print_msg_len = 100000;
#endif

                        pNowMsgData->counter2 = 3;
                    }
                }
                break;

            }
            pNowMsgData->counter = pMsgMng->str_max_length;

#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
            pNowMsgData->print_msg_len = 100000;
#endif


            pNowMsgData->state = MSG_MNG__MSG_STATE__EXEC_WAIT;



        case MSG_MNG__MSG_STATE__EXEC_WAIT:

            if (pNowMsgData->counter > 0) {
                int k;
#ifdef VERSION_JPN
                strcpy(pMsgMng->pWorkStr, pMsgMng->pFileStr);
#else
                MsgStrCpy(pMsgMng->pWorkStr, pMsgMng->pFileStr);
#endif
                MSG_MNG__MsgWorkingCallBack((unsigned char *)pMsgMng->pWorkStr, pNowMsgData->user_data, pMsgMng->msg_mng_state, pNowMsgData->id1, pNowMsgData->id2, pNowMsgData->id3, pNowMsgData->fdata1, pNowMsgData->fdata2, pNowMsgData->fdata3, pNowMsgData);
#ifdef VERSION_JPN
                strcpy(pMsgMng->pDrawStr, pMsgMng->pWorkStr);
#else
                MsgStrCpy(pMsgMng->pDrawStr, pMsgMng->pWorkStr);
#endif





                pMsgMng->select_num = 0;
                for (k = 0; k < pMsgMng->str_max_length; k++)
                {

#ifdef VERSION_JPN
                    if (GetMBCharType((unsigned char *)pMsgMng->pDrawStr, k) != MBType_SB)
                        continue;
#endif
                    if (pMsgMng->pDrawStr) {
                        if (pMsgMng->pDrawStr[k] == '@')
                        {
                            pMsgMng->aSelectPtr[pMsgMng->select_num] = &pMsgMng->pDrawStr[k + 1];
                            pMsgMng->pDrawStr[k] = 0;
                            pMsgMng->select_num++; }
                    }

                    if (pMsgMng->select_num == MSG_SELECT_MAX) break;
                    if (pMsgMng->pFileStr && pMsgMng->pFileStr[k] == 0)
                        break;
                }


























                if (pMsgMng->select_num != 0)
                {
                    PADDATA *lpPad = lpPadData[GameSt.padport];
                    if (!GameSt.Pause && lpPad->edge.bit.Lleft) pMsgMng->select--;
                    if (!GameSt.Pause && lpPad->edge.bit.Lright) pMsgMng->select++;
                    while (pMsgMng->select < 0) pMsgMng->select += pMsgMng->select_num;
                    while (pMsgMng->select >= pMsgMng->select_num) pMsgMng->select -= pMsgMng->select_num;
                }


                if (pMsgMng->msg_clear_counter > 0)
                {
                    pNowMsgData->counter = 0;

#if defined(VERSION_KOR) || defined(VERSION_JPN)
                    pNowMsgData->counter2 = 3;
#else
                    pNowMsgData->print_msg_len = 100000;

                    pNowMsgData->counter2 = 2;
#endif
                    pMsgMng->msg_clear_counter--;
                }


                else
                {
                    PADDATA *lpPad = lpPadData[GameSt.padport];
                    if ((GameSt.GameMode == GAME_MODE_GAME ||
                         GameSt.GameMode == GAME_MODE_RIDDLE) &&
#ifdef VERSION_JPN
                        !GameSt.Pause && (lpPad->edge.bit.Rright || lpPad->edge.bit.Rdown))
#else
                        !GameSt.Pause && (lpPad->edge.bit.Rright || lpPad->edge.bit.Rdown) &&
                        !CheckNowFade(10))
#endif
                    {
                        pNowMsgData->counter = 0;

#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
                        pNowMsgData->print_msg_len = 100000;
#endif

                        if (!GameSt.Pause && lpPad->edge.bit.Rdown)
                        {
                            if (pMsgMng->select_num != 0)
                            {
                                pMsgMng->select = pMsgMng->select_num - 1;
                            }
                        }
                    }
                }
                break;


            }

            pNowMsgData->state = MSG_MNG__MSG_STATE__EXEC_END;



        case MSG_MNG__MSG_STATE__EXEC_END:
            pMsgMng->befor_select = pMsgMng->select;






            pNowMsgData->state = MSG_MNG__MSG_STATE__EXEC_TERMINATE;

        case MSG_MNG__MSG_STATE__EXEC_TERMINATE:
        {
            int next_id;



            pNowMsgData->state = MSG_MNG__MSG_STATE__NONE;
            pMsgMng->msg_mng_state = 0;




            next_id = ListMng_GetNextId(&pMsgMng->list_mng);
            if (next_id != -1)
            {

                pMsgMng->msg_mng_state |= 2;

                MSG_MNG__EndCallBack(pNowMsgData->msg_id, pNowMsgData->user_data, pMsgMng->msg_mng_state, pNowMsgData->id1, pNowMsgData->id2, pNowMsgData->id3, pNowMsgData->fdata1, pNowMsgData->fdata2,
                                     pNowMsgData->fdata3, pNowMsgData);
                MsgMng_SendMsg(pMsgMng, pMsgMng->pMsgDataBuf[next_id]);
                ListMng_RemoveList(&pMsgMng->list_mng);


                goto restart;
            }



            pMsgMng->pDrawStr[0] = 0;







            MSG_MNG__EndCallBack(pNowMsgData->msg_id, pNowMsgData->user_data, pMsgMng->msg_mng_state, pNowMsgData->id1, pNowMsgData->id2,
                                 pNowMsgData->id3, pNowMsgData->fdata1, pNowMsgData->fdata2,
                                 pNowMsgData->fdata3, pNowMsgData);
            break; }
        case MSG_MNG__MSG_STATE__LIST:

            pNowMsgData->state = MSG_MNG__MSG_STATE__EXEC_START;
            break;
        }
        break;








    case 1:
        break;
    }

    return 1;

}











int MsgMng_Draw(struct _MSG_MNG_ST *pMsgMng)
{ float height;
    int i;
    int separate_x;
    if (pMsgMng == NULL) return 0;

    if (MngState_DrawExeCheck(&pMsgMng->mng_state) != 1) return 1;




    if (g_TmpMenuMng.draw_up_rate == 1.0f &&
        pMsgMng->now_draw_msg.state != MSG_MNG__MSG_STATE__NONE)
    {

        FontDrawBegin(0);


        FsFontGetLineHeight(&height);
        height /= 2.0f;

        FsFontSetScale(0.73333335f, 0.9166667f);
        if (pMsgMng->msg_mng_state & 4) height = 0.0f;
#ifndef VERSION_JPN
        FsFontSetAlignment(256);
#endif




















        SetFontColorRGBA(0x7F7F7F7F);



#ifdef VERSION_KOR


        FontPrintXY(pMsgMng->draw_pos[0] - 70.0f, pMsgMng->draw_pos[1] + height - 8.0f,
                    (char *)pMsgMng->pDrawStr);
#elif defined(VERSION_JPN)
        FsFontDrawText(pMsgMng->draw_pos[0], pMsgMng->draw_pos[1] + height - 8.0f, (unsigned short *)pMsgMng->pDrawStr);
#else
        FsFontSetMaxChar(0.5f + pMsgMng->now_draw_msg.print_msg_len);


        FontPrintXY(pMsgMng->draw_pos[0] - 70.0f, pMsgMng->draw_pos[1] + height - 8.0f,
                    (char *)pMsgMng->pDrawStr);
        FsFontSetMaxChar(100000.0f);
#endif






        if (pMsgMng->select_num) separate_x = (int)(512.0f - pMsgMng->draw_pos[0]) / pMsgMng->select_num;
        for (i = 0; i < pMsgMng->select_num; i++)
        {
            if (i == pMsgMng->select) SetFontColorRGBA(0x7F7F7F7F);
            else SetFontColorRGBA(0x4040407F);
#ifdef VERSION_JPN
            FsFontDrawText(32.0f + (pMsgMng->draw_pos[0] + i * separate_x), 20.0f + pMsgMng->draw_pos[1], (unsigned short *)pMsgMng->aSelectPtr[i]);
#else
            FontPrintXY(32.0f + (pMsgMng->draw_pos[0] + i * separate_x), 20.0f + pMsgMng->draw_pos[1], (char *)pMsgMng->aSelectPtr[i]);
#endif
        }
        SetFontColorRGBA(0x7F7F7F7F);


        if (pMsgMng->select_num)
        {
            SPRITE SpTest;
            sceVu0IVECTOR col = {GameSt.Brightness + 128, GameSt.Brightness + 128,
                                 GameSt.Brightness + 128, 128};
            SetSprite(&SpTest,
                      32.0f +
                          (pMsgMng->draw_pos[0] + separate_x * pMsgMng->select - 32.0f - 320.0f),
                      34.0f + pMsgMng->draw_pos[1] - 240.0f, 32, 32, col,
                      MsgFileMng_GetTexId(pMsgMng->pMsgFileMng), 0);





            MakeAndKickSpritePacket(&SpTest);
        }




        if (GameSt.GameMode != GAME_MODE_DRAMA &&
            pMsgMng->now_draw_msg.state == MSG_MNG__MSG_STATE__EXEC_WAIT)
        {
            Msg_DrawPageIcon(456, 404);
        }

        FontDrawEnd();
    }

    return 1;

}











int MsgMng_Delete(struct _MSG_MNG_ST *pMsgMng)
{



    if (pMsgMng == NULL) return 0;








    MsgMng_Free(pMsgMng);








    pMsgMng->mng_state.state = 0;
    return 1;

}



































































/* Derived name: the image has no copy of this function. */
static void MsgMng_Free(struct _MSG_MNG_ST *pMsgMng)
{
    if (pMsgMng == NULL)
        return;
    ListMng_Delete(&pMsgMng->list_mng);
    MEM_FREE(pMsgMng->pMsgDataBuf);
    MEM_FREE(pMsgMng->pWorkStr);
    MEM_FREE(pMsgMng->pDrawStr);
}














int MsgMng_SendMsg(struct _MSG_MNG_ST *pMsgMng, struct _MSG_DATA_ST msg_data)
{
    int flicked;


    if (pMsgMng == NULL) return 0;




    flicked = 1;
    if (pMsgMng->now_draw_msg.state == MSG_MNG__MSG_STATE__NONE)
    {

        pMsgMng->now_draw_msg = msg_data;

        pMsgMng->pDrawStr[0] = 0;



        flicked = 0;
        pMsgMng->msg_clear_counter = 0;
    }

    if (flicked == 1 && pMsgMng->now_draw_msg.priority < msg_data.priority)
    {




        MsgMng_MsgClearCounterUp(pMsgMng);
    }

    if (flicked == 1 && pMsgMng->now_draw_msg.priority == msg_data.priority)
    {

        if (msg_data.msg_data_flag.overwrite == 1)
        {


            MsgMng_MsgClearCounterUp(pMsgMng);
        }
        else {
            if (pMsgMng->now_draw_msg.priority == 0)



                MsgMng_MsgClearCounterUp(pMsgMng);
        }
    }









    if (flicked == 1)
    {
        ListMng_AddList(&pMsgMng->list_mng, (unsigned char *)&msg_data);
    }

    return 1;

}





int MsgMng_MsgClearCounterUp(struct _MSG_MNG_ST *pMsgMng)
{
    if (pMsgMng == NULL) return 0;


    pMsgMng->msg_clear_counter++;
    return 1;

}


int MsgMng_ClearList(struct _MSG_MNG_ST *pMsgMng)
{
    int i;
    if (pMsgMng->now_draw_msg.state == MSG_MNG__MSG_STATE__NONE)
    {

        return 0;
    }
    pMsgMng->now_draw_msg.state = MSG_MNG__MSG_STATE__NONE;
    pMsgMng->msg_mng_state = 0;
    for (i = 0; i < pMsgMng->msg_data_num; i++)
        ListMng_RemoveList(&pMsgMng->list_mng);

















    return 1;
}
