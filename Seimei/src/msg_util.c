#include "msg_util.h"
#include "Anim.h"
#include "Font.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "FsFont.h"
#include "Game.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Model.h"
#include "My.h"
#include "Sound/VagStm.h"
#include "Sprite.h"
#include "Tex.h"
#include "TmpMenu.h"
#include "sce/stddef.h"

static int s_MsgDizzyOffFlag = 0;
static float s_page_send_icon_flick_counter = 0.0f;



























int Msg_GetDizzyOffFlag(void)
{
    return s_MsgDizzyOffFlag;
}
void MSG_MNG__StartCallBack(int msg_id, unsigned int user_data, unsigned int sys_data, int gene_id1, int gene_id2, int gene_id3, float fdata1, float fdata2, float fdata3,
                            struct _MSG_DATA_ST *pMsgData)
{










    s_MsgDizzyOffFlag = 1;



    SetMyControlOff();
    SetMyDizzy(0);
    FECard_Enable_Draw(0);
    if (!(sys_data & 2))
    {
        SetMyControlOff();
        SetMyDizzy(0);
        FECard_Enable_Draw(0);
        TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, TMP_MENU__UDDRAW_ORDER__ON);
    }

    if (user_data & KUON_MSG__USER_DATA__SET_MDL_ANIM_ID_START_PLAY)
    {

        if (MdlMng[gene_id1].bUse && gene_id1 >= 0 && gene_id2 >= 0) {
            ChangeAnimParam(&MdlMng[gene_id1], gene_id2, 0.0f);
        }
    }
    if (user_data & KUON_MSG__USER_DATA__VOICE_ON)
    {

        pMsgData->id3 = PlayVoiceVagStm(pMsgData->msg_id);
    }

}
void MSG_MNG__EndCallBack(int msg_id, unsigned int user_data, unsigned int sys_data, int gene_id1, int gene_id2, int gene_id3, float fdata1, float fdata2, float fdata3,
                          struct _MSG_DATA_ST *pMsgData)
{














    if (!(sys_data & 2))
    {
        if (!(user_data & KUON_MSG__USER_DATA__PLAYER_RESTART_OFF))
        {
            SetMyControlOn();
            SetMyDizzy(1);
            s_MsgDizzyOffFlag = 0;
        }
        FECard_Enable_Draw(1);
        TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, TMP_MENU__UDDRAW_ORDER__OFF);
    }

    if (user_data & KUON_MSG__USER_DATA__SET_MDL_ANIM_ID_END_PLAY)
    {

        if (MdlMng[gene_id1].bUse && gene_id1 >= 0 && gene_id2 >= 0) {
            ChangeAnimParam(&MdlMng[gene_id1], gene_id2, 0.0f);
        }
    }
    if (user_data & KUON_MSG__USER_DATA__VOICE_ON)
    {


        if (pMsgData->id3 != 0)
        {
            StopVagStm(pMsgData->id3);
        }
    }

}
void MSG_MNG__MsgWorkingCallBack(unsigned char *pMsg, unsigned int user_data, unsigned int sys_data,
                                 int gene_id1, int gene_id2, int gene_id3, float fdata1,
                                 float fdata2, float fdata3, struct _MSG_DATA_ST *pMsgData)
{
    unsigned char aTmpMsg[512];











    if (user_data & KUON_MSG__USER_DATA__SET_ARG_ID3)
    {
        FsFontReplaceText(aTmpMsg, pMsg, (char *)gene_id3);
        MsgStrCpy((unsigned short *)pMsg, (unsigned short *)aTmpMsg);
    }


}

/* Derived name: the image has no copy of this function. */
static void CountUpIconFlick(void)
{
    if (!GameSt.Pause)
        s_page_send_icon_flick_counter += 1.0f;
    if (s_page_send_icon_flick_counter >= 60.0f)
        s_page_send_icon_flick_counter = 0.0f;
}














void Msg_DrawPageIcon(int pos_x, int pos_y)
{
    SPRITE pSprite;


    sceVu0IVECTOR col = {GameSt.Brightness + 128, GameSt.Brightness + 128, GameSt.Brightness + 128, 128}; TEX_MNG *pTex; int texW, texH; int posx, posy; int w, h; /* derived names */
    pTex = GetTexMngByName(NULL, "fe_me_0023.tm2");

    if (pTex != NULL)
    {
        SetSprite(&pSprite, (float)(pos_x - 268), (float)(pos_y - 236), 24, 24, col, pTex->id, 0);









        posx = (s_page_send_icon_flick_counter < 30.0f) ? 0 : 1;
        texW = 1 << pTex->lpTm2->tex0.TW;
        texH = 1 << pTex->lpTm2->tex0.TH;
        posx = 24.0f * posx / texW * texW;
        posy = 0.0f / texH * texH;
        w = 24.0f / texW * texW;
        h = 24.0f / texH * texH;
        pSprite.uv[0][0] = posx << 4;
        pSprite.uv[0][1] = posy << 4;
        pSprite.uv[1][0] = (posx + w) << 4;
        pSprite.uv[1][1] = posy << 4;
        pSprite.uv[2][0] = posx << 4;
        pSprite.uv[2][1] = (posy + h) << 4;
        pSprite.uv[3][0] = (posx + w) << 4;
        pSprite.uv[3][1] = (posy + h) << 4;

        CountUpIconFlick();
        MakeAndKickSpritePacket(&pSprite);
    }

}
