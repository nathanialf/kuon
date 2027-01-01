#include "menu_util.h"
#include "FsFont.h"
#include "Event.h"
#include "File.h"
#include "Font.h"
#include "ItemMng.h"
#include "KnMenuModel.h"
#include "KnMenuWind.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MdlLink.h"
#include "Memory.h"
#include "MemoryCard.h"
#include "Binder.h"
#include "MenuCtrl.h"
#include "MenuItem.h"
#include "MenuTD.h"
#include "Model.h"
#include "My.h"
#include "Pad.h"
#include "Script.h"
#include "Sec.h"
#include "Snd.h"
#include "SndSq.h"
#include "SndVoice.h"
#include "Sprite.h"
#include "Tex.h"
#include "VagStm.h"
#include "msg_util.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/stdio.h"
#include "sce/stdlib.h"
#include "sce/string.h"










void MI_Get_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Dmy(union _VARIABLE_UN *pVariable, int id) {}
void MI_Init_Dmy(union _VARIABLE_UN *pVariable, int id) {}

void MI_Check_Dmy(union _VARIABLE_UN *pVariable, int id)
{
    pVariable->_s32 = 0;
}



void MI_Get_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Init_Test(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Test(union _VARIABLE_UN *pVariable, int id) {}

/* Whether the player holds anything of an item type. */
static int CheckItemHave(int type) /* derived name */
{
    int i;
    int num = ItemMng_GetItemMaxNum(type);
    int ret = 0;

    for (i = 0; i < num; i++)
    {
        int id = ItemMng_GetItemBySequence(type, i);
        id %= 1000;
        if (ItemMng_GetItemNum(type, id) > 0)
        {
            ret = 1;
        }
    }
    return ret;
}
void MI_Get_Top(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Top(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Top(union _VARIABLE_UN *pVariable, int id)
{

    KnMenuWindMng_SetTopWindRate();

    pVariable->_s32 = 0;


    switch (id) {
    case 1:
        break;
    case 2:

        if (!CheckItemHave(1))
        {
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100068), 0, 0, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100068), 0, 0);
#endif
        }
        break;

    case 3:
        if (!CheckItemHave(2))
        {
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100069), 0, 0, 0); }
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100069), 0, 0); }
#endif
        break;
    case 4:
        break;
    case 5:
        break; }
}
void MI_CntUp_Top(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Top(union _VARIABLE_UN *pVariable, int id) {}

void MI_Gene1_Top(union _VARIABLE_UN *pVariable, int id)
{
    KnMenuWindMng_SetTopWindRate();
}
void MI_Gene2_Top(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Top(union _VARIABLE_UN *pVariable, int id) {}
void MI_Init_Top(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Top(union _VARIABLE_UN *pVariable, int id)
{



    pVariable->_s32 = 0;
    switch (id) { case 0:
        break;
    case 1:
        break;
    case 2:

        if (!CheckItemHave(1))
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
        }
        break;
    case 3:

        if (!CheckItemHave(2))
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1; }
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break; } }

static enum _MENU_SETTING_STICK_DATA_TYPE_EN stick_data = MSSDT_NONE;
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static int ctrler_data = 0;
void MI_Get_Stick(union _VARIABLE_UN *pVariable, int id)
{

    pVariable->_s32 = stick_data = KnMenuModelMng_GetCtrlerState();




















}

void MI_Set_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Stick(union _VARIABLE_UN *pVariable, int id) { MI_Get_Stick(pVariable, id); }
void MI_Init_Stick(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Stick(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }






void MI_Get_Ctrler(union _VARIABLE_UN *pVariable, int id)
{
    switch (GameSt.KeyConfType)
    {
    case 0: pVariable->_s32 = 1; break;
    case 1: pVariable->_s32 = 2;
        break;
    }

    if (id >= 10)
    {
        pVariable->_s32 += stick_data * 10;
    }
}

void MI_Set_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Ctrler(union _VARIABLE_UN *pVariable, int id) { MI_Get_Ctrler(pVariable, id); }
void MI_Init_Ctrler(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Ctrler(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }










void MI_Get_Stereo(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Stereo(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Stereo(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Stereo(union _VARIABLE_UN *pVariable, int id)
{

    if (!g_pSndMng) { pVariable->_s32 = 0; return; }
    switch (g_pSndMng->SndMode) {
    case SND_MODE_MONO:
        SND_SetMode(SND_MODE_STEREO); break;
    case SND_MODE_STEREO: SND_SetMode(SND_MODE_SURROUND); break;
    case SND_MODE_SURROUND: SND_SetMode(SND_MODE_MONO);
        break;
    }
    Menu_SND_Play2D(17, 100, 0);
}

void MI_CntDown_Stereo(union _VARIABLE_UN *pVariable, int id)
{

    if (!g_pSndMng) { pVariable->_s32 = 0; return; }
    switch (g_pSndMng->SndMode)
    {
    case SND_MODE_MONO: SND_SetMode(SND_MODE_SURROUND); break;
    case SND_MODE_STEREO: SND_SetMode(SND_MODE_MONO); break;
    case SND_MODE_SURROUND: SND_SetMode(SND_MODE_STEREO);
        break;
    }
    Menu_SND_Play2D(17, 100, 0);
}

void MI_Gene1_Stereo(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Stereo(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingRestore();
}
void MI_Evrfrm_Stereo(union _VARIABLE_UN *pVariable, int id)
{

    if (!g_pSndMng) { pVariable->_s32 = 0; return; }
    switch (g_pSndMng->SndMode)
    {
    case SND_MODE_MONO: pVariable->_s32 = 1; break; case SND_MODE_STEREO: pVariable->_s32 = 2;
        break;
    case SND_MODE_SURROUND: pVariable->_s32 = 3;
        break;
    }
}
void MI_Init_Stereo(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Stereo(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }








void MI_Get_Vib(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Vib(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Vib(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Vib(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.PadVib)
    {
    case 0: SetPadVibFlag(1); break;
    case 1: SetPadVibFlag(0);
        break;
    }
    Menu_SND_Play2D(17, 100, 0);
}

void MI_CntDown_Vib(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.PadVib)
    {
    case 0: SetPadVibFlag(1); break;
    case 1: SetPadVibFlag(0);
        break;
    }
    Menu_SND_Play2D(17, 100, 0);
}

void MI_Gene1_Vib(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Vib(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingRestore();
}
void MI_Evrfrm_Vib(union _VARIABLE_UN *pVariable, int id)
{

    if (!g_pSndMng) { pVariable->_s32 = 0; return; }
    switch (GameSt.PadVib)
    {
    case 0: pVariable->_pv = KnMsgMng_GetMsgStr(100058); break;
    case 1: pVariable->_pv = KnMsgMng_GetMsgStr(100057);
        break;
    }
}

void MI_Init_Vib(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Vib(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }








void MI_Get_KeyType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_KeyType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_KeyType(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_KeyType(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.KeyConfType)
    {
    case 0: SetKeyConfig(1); break;
    case 1: SetKeyConfig(0);
        break;
    }
    KnMenuModelMng_ResetCtrlerAnim();
    Menu_SND_Play2D(17, 100, 0);
}

void MI_CntDown_KeyType(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.KeyConfType)
    {
    case 0: SetKeyConfig(1); break;
    case 1: SetKeyConfig(0);
        break;
    }
    KnMenuModelMng_ResetCtrlerAnim();
    Menu_SND_Play2D(17, 100, 0);
}

void MI_Gene1_KeyType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_KeyType(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingRestore();
}
void MI_Evrfrm_KeyType(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.KeyConfType)
    {
    case 0: pVariable->_pv = KnMsgMng_GetMsgStr(100059); break;
    case 1: pVariable->_pv = KnMsgMng_GetMsgStr(100060);
        break;
    }
}

void MI_Init_KeyType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_KeyType(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }








#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
void MI_Get_LangType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_LangType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_LangType(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_LangType(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.VoiceLanguage)
    {
    case 0: GameSt.VoiceLanguage = 1; break;
    case 1: GameSt.VoiceLanguage = 0;
        break;
    }
    Menu_SND_Play2D(17, 100, 0);
}

void MI_CntDown_LangType(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.VoiceLanguage)
    {
    case 0: GameSt.VoiceLanguage = 1; break;
    case 1: GameSt.VoiceLanguage = 0;
        break;
    }
    Menu_SND_Play2D(17, 100, 0);
}

void MI_Gene1_LangType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_LangType(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingRestore();
}
void MI_Evrfrm_LangType(union _VARIABLE_UN *pVariable, int id)
{

    switch (GameSt.VoiceLanguage)
    {
    case 0: pVariable->_pv = KnMsgMng_GetMsgStr(100026); break;
    case 1: pVariable->_pv = KnMsgMng_GetMsgStr(100027);
        break;
    }
}

void MI_Init_LangType(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_LangType(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }
#endif
















void MI_Get_SldBar(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_SldBar(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_SldBar(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_SldBar(union _VARIABLE_UN *pVariable, int id)
{
    float wari;
    int se_vol;
    int bgm_vol;
    int voice_vol;









    switch (id / 10000000)
    {
    case 1: /* BGM */

        bgm_vol = GetVagMasterVolume(0);
        wari = (int)(32.0f * (bgm_vol / 16383.0f));
        if ((int)wari < 32)
        {
            wari = wari + 1.0f;
            wari = (int)wari;
            wari += 0.01f;
            Menu_SND_Play2D(20, 100, 600);
        }
        else
        {
            wari = (int)wari;
            Menu_SND_Play2D(22, 100, 0);
        }

        SetVagMasterVolume(0, 16383.0f * (wari / 32.0f));
        SND_SqSetVolume((unsigned char)(255.0f * (wari / 32.0f)));


        break;

    case 2: /* SE */

        se_vol = SND_GetVol(SND_VOLKIND_SE);
        wari = (int)(32.0f * (se_vol / 127.0f));
        if ((int)wari < 32)
        {
            wari = wari + 1.0f;
            wari = (int)wari;
            wari += 0.25f;
            Menu_SND_Play2D(20, 100, 600);
        }
        else
        {
            wari = (int)wari;
            Menu_SND_Play2D(22, 100, 0);
        }

        SND_SetVol(SND_VOLKIND_SE, 127.0f * (wari / 32.0f));

        break;

    case 3: /* voice */

        voice_vol = GetVagMasterVolume(1);
        wari = (int)(32.0f * (voice_vol / 16383.0f));
        if ((int)wari < 32)
        {
            wari = wari + 1.0f;
            wari = (int)wari;
            wari += 0.01f;
            Menu_SND_Play2D(20, 100, 600);
        }
        else
        {
            wari = (int)wari;
            Menu_SND_Play2D(22, 100, 0);
        }

        SetVagMasterVolume(1, 16383.0f * (wari / 32.0f));

        break;

    case 4: /* brightness */
        se_vol = GameSt.Brightness + 100;

        wari = (int)(32.0f * (se_vol / 200.0f));
        if ((int)wari < 32)
        {
            wari = wari + 1.0f;
            wari = (int)wari;
            wari += 0.15f;
            Menu_SND_Play2D(20, 100, 600);
        }
        else
        {
            wari = (int)wari;
            Menu_SND_Play2D(22, 100, 0);
        }

        GameSt.Brightness = 200.0f * (wari / 32.0f) - 100.0f;
        break;
    default:
        pVariable->_s32 = 0;
    }

}

void MI_CntDown_SldBar(union _VARIABLE_UN *pVariable, int id)
{ float wari;
    int se_vol;
    int bgm_vol;
    int voice_vol;
    switch (id / 10000000)
    {
    case 1: /* BGM */ bgm_vol = GetVagMasterVolume(0); wari = (int)(32.0f * (bgm_vol / 16383.0f)); if ((int)wari > 0) { wari = wari - 1.0f; wari = (int)wari; wari += 0.01f; Menu_SND_Play2D(20, 100, 600); } else { wari = (int)wari; Menu_SND_Play2D(22, 100, 0); } SetVagMasterVolume(0, 16383.0f * (wari / 32.0f)); SND_SqSetVolume((unsigned char)(255.0f * (wari / 32.0f))); break;
    case 2: /* SE */ se_vol = SND_GetVol(SND_VOLKIND_SE); wari = (int)(32.0f * (se_vol / 127.0f)); if ((int)wari > 0) { wari = wari - 1.0f; wari = (int)wari; wari += 0.25f; Menu_SND_Play2D(20, 100, 600); } else { wari = (int)wari; Menu_SND_Play2D(22, 100, 0); } SND_SetVol(SND_VOLKIND_SE, 127.0f * (wari / 32.0f)); break;
    case 3: /* voice */ voice_vol = GetVagMasterVolume(1); wari = (int)(32.0f * (voice_vol / 16383.0f)); if ((int)wari > 0) { wari = wari - 1.0f; wari = (int)wari; wari += 0.01f; Menu_SND_Play2D(20, 100, 600); } else { wari = (int)wari; Menu_SND_Play2D(22, 100, 0); } SetVagMasterVolume(1, 16383.0f * (wari / 32.0f)); break;
    case 4: /* brightness */ se_vol = GameSt.Brightness + 100; wari = (int)(32.0f * (se_vol / 200.0f)); if ((int)wari > 0) { wari = wari - 1.0f; wari = (int)wari; wari += 0.15f; Menu_SND_Play2D(20, 100, 600); } else { wari = (int)wari; Menu_SND_Play2D(22, 100, 0); } GameSt.Brightness = 200.0f * (wari / 32.0f) - 100.0f; break;
    default: pVariable->_s32 = 0;
    }
}

void MI_Gene1_SldBar(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_SldBar(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingRestore();
}
void MI_Evrfrm_SldBar(union _VARIABLE_UN *pVariable, int id)
{

    switch (id / 10000000)
    {
    case 1: pVariable->_f32 = GetVagMasterVolume(0) / 16383.0f; break;
    case 2: pVariable->_f32 = SND_GetVol(SND_VOLKIND_SE) / 127.0f; break;
    case 3: pVariable->_f32 = GetVagMasterVolume(1) / 16383.0f; break;
    case 4: pVariable->_f32 = (GameSt.Brightness + 100) / 200.0f; break;
    default: pVariable->_s32 = 0;
    }
}
void MI_Init_SldBar(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_SldBar(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }

































































































TEX_MNG *GetEquipTexMng(enum _MENU_CNGTEX_TYPE_EN tex_type)
{
    int equip_type;
    int equip_id;
    int equip_num;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    TEX_MNG *pTexMng = NULL;








    switch (tex_type)
    {
    case MENU_CNGTEX_TYPE__EQUIP_FU1: GetMyEquipInfo(lpMy, 255, &equip_type, &equip_id, &equip_num); if (equip_type == 1) pTexMng = ItemMng_GetItemTex(3, equip_id); break;
    case MENU_CNGTEX_TYPE__EQUIP_FU2: GetMyEquipInfo(lpMy, 0, &equip_type, &equip_id, &equip_num); if (equip_type == 1) pTexMng = ItemMng_GetItemTex(3, equip_id); break;
    case MENU_CNGTEX_TYPE__EQUIP_FU3: GetMyEquipInfo(lpMy, 1, &equip_type, &equip_id, &equip_num); if (equip_type == 1) pTexMng = ItemMng_GetItemTex(3, equip_id);
        break;
    case MENU_CNGTEX_TYPE__EQUIP_BUKI:
        break; }
    if (!pTexMng) {
        if (tex_type == MENU_CNGTEX_TYPE__EQUIP_BUKI)
        {
            equip_id = GameSt.PlayerId * 3 + (GetMyWeaponId(lpMy) + 1);
            pTexMng = ItemMng_GetItemTex(4, equip_id);
        }
    }
    return pTexMng;

}


int GetEquipNum(enum _MENU_CNGTEX_TYPE_EN type)
{
    int equip_type;
    int equip_id;
    int equip_num;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    switch (type)
    {
    case MENU_CNGTEX_TYPE__EQUIP_FU1: GetMyEquipInfo(lpMy, 255, &equip_type, &equip_id, &equip_num); if (equip_type == 1) return ItemMng_GetItemNum(3, equip_id); else return 100;
    case MENU_CNGTEX_TYPE__EQUIP_FU2: GetMyEquipInfo(lpMy, 0, &equip_type, &equip_id, &equip_num); if (equip_type == 1) return ItemMng_GetItemNum(3, equip_id); else return 100;
    case MENU_CNGTEX_TYPE__EQUIP_FU3: GetMyEquipInfo(lpMy, 1, &equip_type, &equip_id, &equip_num); if (equip_type == 1) return ItemMng_GetItemNum(3, equip_id); else return 100;
    case MENU_CNGTEX_TYPE__EQUIP_BUKI: equip_id = GameSt.PlayerId * 3 + (GetMyWeaponId(lpMy) + 1); return 100; }
    return 100;



}
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */ static int s_menu_equip_type = 0;
static int equip_offset = 0;
static int item_offset = 0;
static int book_offset = 0;
/* The link removed these variables: their names, their types and that they had initialisers are .debug's,
   the values are in no image (docs/FINISHING.md, F19). */ static int equip_cursor_u = 0;
static int equip_cursor_d = 0;
static int item_cursor_u = 0;
static int item_cursor_d = 0;
static int book_cursor_u = 0;
static int book_cursor_d = 0;
static int s_get_item_id = -1;
static int s_now_doc_id = 0;
enum _MENU_EQUIP_BUTTON_EN now_equip_button = MENU_EQUIP_BUTTON_SIKAKU;
/* The link removed these variables: their names, their types and that they had initialisers are .debug's,
   the values are in no image (docs/FINISHING.md, F19). */ unsigned char aItemNameNothingMsg[64] = "";
unsigned char aItemNoteNothingMsg[64] = "";
static unsigned char aTmpItemName[128] = "";
static unsigned char aTmpItemNote[128] = "";
static unsigned char aTmpItemName_Left[128] = "";
static unsigned char aTmpItemDoc[1024] = "";
static int book_doc_page = 0;
/* The link removed these variables: their names, their types and that they had initialisers are .debug's,
   the values are in no image (docs/FINISHING.md, F19). */ static int book_doc_id = 0;
static unsigned short bar_tex = 0;
static int s_now_get_item_num = 0;
static union _VARIABLE_UN GetItemData(enum _MENU_CNGTEX_TYPE_EN type, enum _MENU_ITEM_DATA_TYPE_EN data_type)
{
    int item_type;
    int type_offset;
    union _VARIABLE_UN ret_vari;
    int target_item_id;






    switch (type) { case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13:
    case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16:
        item_type = 3;
        switch (now_equip_button)
        {
        case MENU_EQUIP_BUTTON_BATU:
        case MENU_EQUIP_BUTTON_SANKAKU:
        case MENU_EQUIP_BUTTON_SIKAKU: item_type = 3;
            break;
        case MENU_EQUIP_BUTTON_MARU:
            item_type = 4;
            break; }
        type_offset = type + equip_offset * 3 - MENU_CNGTEX_TYPE__EQUIP__04 + 1;
        break;
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15:
    case MENU_CNGTEX_TYPE__ITEM__16:
        item_type = 1;
        type_offset = type + item_offset * 4 - MENU_CNGTEX_TYPE__ITEM__05 + 1;
        break;
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        item_type = 2;
        type_offset = type + book_offset * 4 - MENU_CNGTEX_TYPE__BOOK__05 + 1;
        break;
    default: item_type = -1;
        break; }


    target_item_id = ItemMng_GetItemBySequence(item_type, type_offset - 1);
    switch (data_type)
    {
    case MENU_ITEM_DATA_TYPE_ID:


        if (item_type != -1) ret_vari._s32 = target_item_id;
        else ret_vari._s32 = 0;
        return ret_vari;



    case MENU_ITEM_DATA_TYPE_NAME:
    {
        char *pMsg = ItemMng_GetItemName_Direct(target_item_id);
        if (pMsg && item_type != -1 && ItemMng_CheckGetExperience(target_item_id))
        { MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)pMsg); ret_vari._p8 = aTmpItemName; }
        else {
            MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)""); ret_vari._p8 = aTmpItemName;
        }
        return ret_vari;
    }


    case MENU_ITEM_DATA_TYPE_NOTE:
    {
        char *pNote = ItemMng_GetItemNote_Direct(target_item_id);

        if (pNote && ItemMng_CheckGetExperience(target_item_id))
        { MsgStrCpy((unsigned short *)aTmpItemNote, (unsigned short *)pNote); ret_vari._p8 = aTmpItemNote; }
        else {
            MsgStrCpy((unsigned short *)aTmpItemNote, (const unsigned short *)""); ret_vari._p8 = aTmpItemNote;
        }

        return ret_vari;
    }
    case MENU_ITEM_DATA_TYPE_TEX:
    {
        int cur;
        int gray_on = 0;


        if (item_type != -1) ret_vari._pv = ItemMng_GetItemTex_Direct(target_item_id);
        else ret_vari._pv = NULL;

        if (ret_vari._pv) {
            if (ItemMng_GetItemNum_Direct(target_item_id) == 0)
            {
                if (ItemMng_CheckGetExperience(target_item_id))
                {

                    gray_on = 1;
                }



                else
                {
                    ret_vari._pv = GetTexMngByBaseName(NULL, ""); }
            }
        }

        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3))
        {
            cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
            if (cur - 26 == type - MENU_CNGTEX_TYPE__BOOK__05) {
                s_now_doc_id = (unsigned short)(target_item_id % 1000); }
        }




        if (!ret_vari._pv) ret_vari._pv = NULL;

        if (!ret_vari._pv)
        {
            ret_vari._u16 = 0;
        }
        else
        {
            ret_vari._u16 = ((TEX_MNG *)ret_vari._pv)->id;
            if (gray_on) ret_vari._u16 |= 0x8000;
        }
        return ret_vari;
    }







    case MENU_ITEM_DATA_TYPE_NUM:
        if (item_type == 2)
        {
            if (ItemMng_GetReadMark(target_item_id % 1000)) ret_vari._s32 = 102;
            else ret_vari._s32 = 101;
        }
        else
        {
            if (item_type != -1 && target_item_id != -1) ret_vari._s32 = ItemMng_GetItemNum_Direct(target_item_id);
            else ret_vari._s32 = 0;
        }

        if (ItemMng_CheckGetExperience(target_item_id)) {
            if (ret_vari._s32 == 0) ret_vari._s32 = 103;
        }
        if (!ItemMng_CheckGetExperience(target_item_id))
        { ret_vari._s32 = 0; }

        return ret_vari;


    case MENU_ITEM_DATA_TYPE_DOC:
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1))
        {
            char *pMsg = ItemMng_GetDocument(s_get_item_id % 1000, book_doc_page);
            if (s_get_item_id != -1 && pMsg) { MsgStrCpy((unsigned short *)aTmpItemDoc, (unsigned short *)pMsg); ret_vari._p8 = aTmpItemDoc; }
            else { MsgStrCpy((unsigned short *)aTmpItemDoc, (const unsigned short *)""); ret_vari._p8 = aTmpItemDoc; }
            return ret_vari;
        }

        else
        {
            char *pDocument = ItemMng_GetDocument(target_item_id % 1000, book_doc_page);
            if (pDocument) { MsgStrCpy((unsigned short *)aTmpItemDoc, (unsigned short *)pDocument); ret_vari._p8 = aTmpItemDoc; }
            else { MsgStrCpy((unsigned short *)aTmpItemDoc, (const unsigned short *)""); ret_vari._p8 = aTmpItemDoc; }

            return ret_vari;
        }

    case MENU_ITEM_DATA_TYPE_PAGE:
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1))
        {
            if (!ItemMng_GetReadMark(s_get_item_id % 1000)) ItemMng_SetReadMark(s_get_item_id % 1000, 1);
            if (s_get_item_id != -1)
            { ret_vari._s32 = ItemMng_GetDocumentPageNum(s_get_item_id % 1000); }
            else {
                ret_vari._s32 = 1; }
            return ret_vari;
        }



        else
        {
            unsigned int page = item_type != -1 ? ItemMng_GetDocumentPageNum(target_item_id % 1000) : 1;
            if (!ItemMng_GetReadMark(target_item_id % 1000)) ItemMng_SetReadMark(target_item_id % 1000, 1);
            ret_vari._s32 = page;
            return ret_vari;
        }



    }


    ret_vari._s32 = 0;
    return ret_vari;
}


void MI_Get_CngTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_CngTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_CngTex(union _VARIABLE_UN *pVariable, int id) {}















void MI_CntUp_CngTex(union _VARIABLE_UN *pVariable, int id) {}
















void MI_CntDown_CngTex(union _VARIABLE_UN *pVariable, int id) {}
void Menu_SetGetItemNum(int num)
{
    s_now_get_item_num = num; }
void Menu_SetGetItemId(int item_id) { s_get_item_id = item_id; }
int Menu_GetGetItemId(void) { return s_get_item_id; }
int Menu_GetNowDocId(void) { return s_now_doc_id; }
void MI_Gene1_CngTex(union _VARIABLE_UN *pVariable, int id)
{
    Menu_SND_Play2D(17, 100, 0);
}

static int s_get_item_buf_on = 1;
static int s_get_item_buf_wait = 0;
void MI_Gene2_CngTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_CngTex(union _VARIABLE_UN *pVariable, int id)
{
    int cur;
    union _VARIABLE_UN vari;
    TEX_MNG *pTexMng;

    vari._u16 = 0;

    switch (id)
    {
    case MENU_CNGTEX_TYPE__HPBAR:
    {

        struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
        if (!lpMy) pTexMng = NULL;
        else if (lpMy->Hp <= 30) pTexMng = GetTexMngByBaseName(NULL, "fe_me_0015.t32");
        else if (lpMy->Hp <= 70) pTexMng = GetTexMngByBaseName(NULL, "fe_me_0014.t32");
        else pTexMng = GetTexMngByBaseName(NULL, "fe_me_0016.t32");
        if (!pTexMng) pVariable->_u16 = 0;
        else pVariable->_u16 = pTexMng->id;
        break;
    }
    case MENU_CNGTEX_TYPE__ITEM:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        if (cur >= 26 && cur < 34)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__ITEM__05, MENU_ITEM_DATA_TYPE_TEX);
        }
        else { vari._u16 = 0; }




        pVariable->_u16 = vari._u16;
        break;
    case MENU_CNGTEX_TYPE__BOOK:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (cur >= 26 && cur < 34)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__BOOK__05, MENU_ITEM_DATA_TYPE_TEX);

        }




        pVariable->_u16 = vari._u16;
        break;

    case MENU_CNGTEX_TYPE__EQUIP_FU1:
    case MENU_CNGTEX_TYPE__EQUIP_FU2:
    case MENU_CNGTEX_TYPE__EQUIP_FU3:
    case MENU_CNGTEX_TYPE__EQUIP_BUKI:
    {
        pTexMng = GetEquipTexMng(id);
        if (!pTexMng)
        {






            pVariable->_u16 = 0;
        }
        else {
            pVariable->_u16 = pTexMng->id; }
        break;
    }
    case MENU_CNGTEX_TYPE__GET_ITEM:

        s_get_item_buf_on = 1;
        if (s_get_item_buf_wait > 0) s_get_item_buf_wait--;

        if (s_get_item_buf_wait == 0) {
            if (GetKeyState(MENU__KEY_TYPE__DECIDE) || GetKeyState(MENU__KEY_TYPE__CANCEL))
            {
                if (Menu_GetItemBufOn())
                {
                    if (GetKeyState(MENU__KEY_TYPE__DECIDE))
                        SND_Play2D(17, 100, 0);
                    if (GetKeyState(MENU__KEY_TYPE__CANCEL))
                        SND_Play2D(19, 100, 0);
                    Menu_ItemDataRingBuf();
                    s_get_item_buf_wait = 60;
                }
                else
                {
                    s_get_item_buf_on = 0; }
            }
        }
    case MENU_CNGTEX_TYPE__GET_ITEM2:

        if (s_get_item_id < 0) { pVariable->_u16 = 0; break; }






        if (!ItemMng_GetItemTex_Direct(s_get_item_id)) pVariable->_u16 = 0;
        else pVariable->_u16 = ItemMng_GetItemTex_Direct(s_get_item_id)->id;


        break;
    case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14: case MENU_CNGTEX_TYPE__EQUIP__15: case MENU_CNGTEX_TYPE__EQUIP__16: case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16: case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13:
    case MENU_CNGTEX_TYPE__BOOK__14:
    case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:


        vari = GetItemData(id, MENU_ITEM_DATA_TYPE_TEX);







        pVariable->_u16 = vari._u16;
        break;

    default: pVariable->_u16 = 0;
        break; }
}
void MI_Init_CngTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_CngTex(union _VARIABLE_UN *pVariable, int id)
{

    pVariable->_s32 = 0;

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0))
    {
        if (s_get_item_id / 10000 % 10 != 2) {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1; }
    }
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0))
    {
        if (id == MENU_CNGTEX_TYPE__GET_ITEM) {
            if (s_get_item_id / 10000 % 10 == 2) {
                ((struct _menu_item_wati_flag_tag *)pVariable)->item_decide |= 1; } }
    }
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0))
    {
        if (s_get_item_buf_on)
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->exe_decide |= 1;
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_decide |= 1;
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_cancel |= 1;
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_cancel |= 1;
        }




    }

}




void MI_Get_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_CngStr(union _VARIABLE_UN *pVariable, int id)
{
    int cur;
    union _VARIABLE_UN vari;


    switch (id)
    {
    case MENU_CNGTEX_TYPE__ITEM:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        if (cur >= 26 && cur < 34)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__ITEM__05, MENU_ITEM_DATA_TYPE_NAME);
        }
        else { vari._p8 = NULL; }

        if (vari._p8) { MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)vari._p8); pVariable->_p8 = aTmpItemName_Left; }
        else { MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)""); pVariable->_p8 = aTmpItemName_Left; }

        break;
    case MENU_CNGTEX_TYPE__BOOK:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (cur >= 26 && cur < 34)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__BOOK__05, MENU_ITEM_DATA_TYPE_NAME);
        }
        else { vari._p8 = NULL; }

        if (vari._p8) { MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)vari._p8); pVariable->_p8 = aTmpItemName_Left; }
        else { MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)""); pVariable->_p8 = aTmpItemName_Left; }

        break;
    case MENU_CNGTEX_TYPE__BOOK_DOC:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (cur >= 26 && cur < 34)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__BOOK__05, MENU_ITEM_DATA_TYPE_DOC);
        }
        else { vari._p8 = NULL; }

        if (vari._p8) { MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)vari._p8); pVariable->_p8 = aTmpItemName_Left; }
        else { MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)""); pVariable->_p8 = aTmpItemName_Left; }




        break;
    }
}
void MI_Init_CngStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_CngStr(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }






static int s_item_use_check = 0;
static float s_force_anim_ratio = 0.0f;
static int s_force_anim_id_u = -1;
static int s_force_anim_id_d = -1;
static int s_EquipFaile = 0;
static int s_BookFaile = 0;

void MI_Get_ItemScrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_ItemScrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_ItemScrl(union _VARIABLE_UN *pVariable, int id)
{

    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_CANCEL:
    {

        struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
        if (now_equip_button == MENU_EQUIP_BUTTON_MARU)
        {
            Menu_SND_Play2D(22, 100, 0);
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100378), 0, 0, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100378), 0, 0);
#endif
        }
        else { if (SetMyEquip(lpMy, now_equip_button, 0, 0, 1))
            {
                ChangeMyEquipSound(); }
        }
        break; }
    case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16: { union _VARIABLE_UN vari = GetItemData(id, MENU_ITEM_DATA_TYPE_ID);

        struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
        if (ItemMng_GetItemNum_Direct(vari._s32) == 0)
        {
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100318), 0, 0, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100318), 0, 0);
#endif
            Menu_SND_Play2D(22, 100, 0);
            s_EquipFaile = 1;
        }
        else
        {
            if (now_equip_button == MENU_EQUIP_BUTTON_MARU)
            {
                if (!CheckMyEquipLoad(lpMy, now_equip_button))
                {
                    unsigned char next_wep_id = (vari._s32 % 1000 - 1) - GameSt.PlayerId * 3;

                    if (((MY_CTRL *)lpMy->lpCtrlSt)->WepId == next_wep_id)
                    {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100317), 0, 0, 0);
#else
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100317), 0, 0);
#endif
                        Menu_SND_Play2D(22, 100, 0);
                        s_EquipFaile = 1;
                    }
                    else
                    {
                        SetMyWeaponId(lpMy, next_wep_id);
                        s_EquipFaile = 0;
                    }
                }
            }
            else
            {
                if (!CheckMyEquipLoad(lpMy, now_equip_button) &&
                    SetMyEquip(lpMy, now_equip_button, 1, vari._s32 % 1000, 1))
                {
                    s_EquipFaile = 0;
                }
                else
                {
                    s_EquipFaile = 1;
                    Menu_SND_Play2D(22, 100, 0);
#if defined(VERSION_USA) || defined(VERSION_PAL)
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100317), 0, 0, 0);
#else
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100317), 0, 0);
#endif
                }
            }
        }
        break; }
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13:
    case MENU_CNGTEX_TYPE__ITEM__14:
    case MENU_CNGTEX_TYPE__ITEM__15:
    case MENU_CNGTEX_TYPE__ITEM__16:
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2))
        {
            int cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
            if (cur >= 26 && cur < 34)
            {
                union _VARIABLE_UN vari;

                vari = GetItemData(id, MENU_ITEM_DATA_TYPE_ID);
                if (ItemMng_GetItemNum_Direct(vari._s32) == 0)
                {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100318), 0, 0, 0);
#else
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100318), 0, 0);
#endif
                    Menu_SND_Play2D(22, 100, 0);
                }
                else
                {
                    int check = ItemMng_ConsumeItem(vari._s32);

                    switch (check)
                    {
                    case 0: s_item_use_check = 0;
                        Menu_SND_Play2D(22, 100, 0);
#if defined(VERSION_USA) || defined(VERSION_PAL)
                        if (vari._s32 == 14029) Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(120037), 0, 0, 0);
                        else Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(120031), 0, 0, 0); break; case 1: s_item_use_check = 1;
#else
                        if (vari._s32 == 14029) Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(120037), 0, 0);
                        else Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(120031), 0, 0); break; case 1: s_item_use_check = 1;
#endif
                        break;
                    default:
                        s_item_use_check = 0;
                        break;
                    }
                }
            }
        }
        break;
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13:
    case MENU_CNGTEX_TYPE__BOOK__14:
    case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3))
        {
            int cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
            if (cur >= 26 && cur < 34)
            {
                union _VARIABLE_UN vari;
                vari = GetItemData(id, MENU_ITEM_DATA_TYPE_ID);
                if (ItemMng_GetItemNum_Direct(vari._s32) == 0)
                {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100318), 0, 0, 0);
#else
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100318), 0, 0);
#endif
                    Menu_SND_Play2D(22, 100, 0);
                    s_BookFaile = 1;
                }
                else
                {
                    s_BookFaile = 0;
                }
            }
        }



        break;
    }
}
/* which list can scroll up: 1 equipment, 2 items, 3 books (derived name) */ static int Menu_ScrlCheck_up(int id)
{
    int scrl_on = 0;
    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14: case MENU_CNGTEX_TYPE__EQUIP__15: case MENU_CNGTEX_TYPE__EQUIP__16:
        if (equip_offset > 0)
            scrl_on = 1;
        break;
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16:
        if (item_offset > 0)
            scrl_on = 2;
        break;
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09:
    case MENU_CNGTEX_TYPE__BOOK__10:
    case MENU_CNGTEX_TYPE__BOOK__11:
    case MENU_CNGTEX_TYPE__BOOK__12:
    case MENU_CNGTEX_TYPE__BOOK__13:
    case MENU_CNGTEX_TYPE__BOOK__14:
    case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        if (book_offset > 0)
            scrl_on = 3;
        break;
    }
    return scrl_on;
}
static int Menu_ScrlCheck_down(int id) {
    int scrl_on = 0;

    switch (id) { case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13:
    case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16: { int equip_max_num;
        int item_type;
        item_type = 3;
        switch (now_equip_button)
        {
        case MENU_EQUIP_BUTTON_BATU:
        case MENU_EQUIP_BUTTON_SANKAKU:
        case MENU_EQUIP_BUTTON_SIKAKU: item_type = 3;
            break;
        case MENU_EQUIP_BUTTON_MARU:
            item_type = 4; break;
        default: break; }
        equip_max_num = ItemMng_GetItemMaxNum(item_type);







        if (equip_offset < (equip_max_num + 2) / 3 - 2) {
            scrl_on = 1; }
        break; }
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16:
    {
        int item_max_num = ItemMng_GetItemMaxNum(1);







        if (item_offset < (item_max_num + 3) / 4 - 2) {
            scrl_on = 2; }
        break; }
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15: case MENU_CNGTEX_TYPE__BOOK__16:
    {
        int book_max_num = ItemMng_GetItemMaxNum(2);







        if (book_offset < (book_max_num + 3) / 4 - 2) { scrl_on = 3; }
        break;
    }
    }

    return scrl_on;
}



static int Menu_CheckItemOnCursor(int id, int item_id)
{
    unsigned short item_type;
    int type_offset;
    int ret = 0;


    switch (id) { case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16:
    {
        int type = item_id - 26 + MENU_CNGTEX_TYPE__EQUIP__04;
        item_type = 3;
        switch (now_equip_button) {
        case MENU_EQUIP_BUTTON_BATU:
        case MENU_EQUIP_BUTTON_SANKAKU:
        case MENU_EQUIP_BUTTON_SIKAKU:
            item_type = 3;
            break;
        case MENU_EQUIP_BUTTON_MARU:
            item_type = 4;
            break; }
        type_offset = type + equip_offset * 3 - MENU_CNGTEX_TYPE__EQUIP__04 + 1;
        break; }
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14:
    case MENU_CNGTEX_TYPE__ITEM__15:
    case MENU_CNGTEX_TYPE__ITEM__16: { int type = item_id - 26 + MENU_CNGTEX_TYPE__ITEM__05;
        item_type = 1;
        type_offset = type + item_offset * 4 - MENU_CNGTEX_TYPE__ITEM__05 + 1;
        break; }
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15: case MENU_CNGTEX_TYPE__BOOK__16:
    {
        int type = item_id - 26 + MENU_CNGTEX_TYPE__BOOK__05;
        item_type = 2;
        type_offset = type + book_offset * 4 - MENU_CNGTEX_TYPE__BOOK__05 + 1;
        break; }
    default: item_type = 0;
        break; }
    {

        int max_num = ItemMng_GetItemMaxNum(item_type);












        if (max_num >= type_offset) { ret = 1; }
    }
    return ret;
}
/* The nearest place with an item, from next back to the cursor's own.  Derived name: the image has no copy. */
static int Menu_CheckNextCursor(int id, int cur, int next)
{
    int ret;
    while (1)
    {
        if (next <= cur)
        {
            ret = cur;
            break;
        }
        if (Menu_CheckItemOnCursor(id, next))
        {
            ret = next;
            break;
        }
        next--;
    }
    return ret;
}

int Menu_CursorMoveNext(int id, enum _MENU_UDLR_TYPE_EN udlr)
{
    int cur;
    int next = 0;


    switch (id) { case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        switch (cur)
        {
        case 26:
        case 27:

            if (udlr == MENU_UDLR_TYPE__RIGHT) { next = Menu_CheckNextCursor(id, cur, cur + 1); if (next == cur) next = 25; }
            if (udlr == MENU_UDLR_TYPE__DOWN) next = Menu_CheckNextCursor(id, cur, cur + 3);
            break;

        case 28:
            if (udlr == MENU_UDLR_TYPE__RIGHT) next = 25;
            if (udlr == MENU_UDLR_TYPE__DOWN) next = Menu_CheckNextCursor(id, cur, cur + 3);
            break;

        case 29:
        case 30:
            if (udlr == MENU_UDLR_TYPE__RIGHT) { next = Menu_CheckNextCursor(id, cur, cur + 1); if (next == cur) next = 25; }
            if (udlr == MENU_UDLR_TYPE__DOWN) { next = Menu_CheckNextCursor(id, cur, cur + 3); if (next > 31 && next < cur + 3) next += 17; }
            break;

        case 31:
            if (udlr == MENU_UDLR_TYPE__RIGHT) next = 25;
            if (udlr == MENU_UDLR_TYPE__DOWN) { next = Menu_CheckNextCursor(id, cur, cur + 3); if (next > 31 && next < cur + 3)
                    next += 17; }
            break;
        }
        break;
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16: case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14:
    case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        switch (id) { case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14:
        case MENU_CNGTEX_TYPE__ITEM__15:
        case MENU_CNGTEX_TYPE__ITEM__16:
            cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2); break;
        case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15: case MENU_CNGTEX_TYPE__BOOK__16:
            cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
            break; }
        switch (cur)
        {
        case 26:
        case 27:
        case 28:

            if (udlr == MENU_UDLR_TYPE__RIGHT) next = Menu_CheckNextCursor(id, cur, cur + 1);
            if (udlr == MENU_UDLR_TYPE__DOWN) next = Menu_CheckNextCursor(id, cur, cur + 4);
            break;


        case 29:
            if (udlr == MENU_UDLR_TYPE__RIGHT) next = Menu_CheckNextCursor(id, cur, cur + 1);
            if (udlr == MENU_UDLR_TYPE__DOWN) next = Menu_CheckNextCursor(id, cur, cur + 4);
            break;

        case 30:
        case 31:
        case 32:
            if (udlr == MENU_UDLR_TYPE__RIGHT) next = Menu_CheckNextCursor(id, cur, cur + 1);
            if (udlr == MENU_UDLR_TYPE__DOWN) { next = Menu_CheckNextCursor(id, cur, cur + 4); if (next > 33 && next < cur + 4) next += 20; }
            break;

        case 33:
            if (udlr == MENU_UDLR_TYPE__RIGHT) { next = Menu_CheckNextCursor(id, cur, cur + 1); if (next > 33 && next < cur + 4) next += 20; }
            if (udlr == MENU_UDLR_TYPE__DOWN) { next = Menu_CheckNextCursor(id, cur, cur + 4); if (next > 33 && next < cur + 4) next += 20; }
            break;
        }

        break;
    }
    return next;
}

static int s_scrl_on = 1;


void MI_CntUp_ItemScrl(union _VARIABLE_UN *pVariable, int id)
{
    int scrl_on = Menu_ScrlCheck_up(id);
    s_scrl_on = 0;

    if (scrl_on > 0)
    {
        s_scrl_on = 1;
        switch (scrl_on)
        {
        case 1: equip_offset--; break;
        case 2: item_offset--; break;
        case 3: book_offset--;
            break; }


        s_force_anim_id_u = 3;
        s_force_anim_id_d = 4;
        s_force_anim_ratio = 0.0f;

    }
}
void MI_CntDown_ItemScrl(union _VARIABLE_UN *pVariable, int id)
{

    int scrl_on = Menu_ScrlCheck_down(id);
    s_scrl_on = 0;
    if (scrl_on > 0)
    {
        s_scrl_on = 1;
        switch (scrl_on)
        {
        case 1: equip_offset++; break;
        case 2: item_offset++; break;
        case 3: book_offset++;
#ifdef VERSION_JPN
            break;
        default: break; }
#else
            break; }
#endif


        s_force_anim_id_u = 5;
        s_force_anim_id_d = 6;
        s_force_anim_ratio = 0.0f;

    }
}

void MI_Gene1_ItemScrl(union _VARIABLE_UN *pVariable, int _id)
{

    int id = _id % 100; int next_id;
    int cur;
    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_CANCEL:

        if (Menu_CheckItemOnCursor(26, 28)) next_id = 28;
        else if (Menu_CheckItemOnCursor(25, 27)) next_id = 27;
        else if (Menu_CheckItemOnCursor(24, 26)) next_id = 26;
        else next_id = 26;
        if (next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 1, next_id);
        break;
    case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14: case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16:
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        next_id = Menu_CursorMoveNext(id, MENU_UDLR_TYPE__RIGHT);
        if (next_id) if (cur + 1 != next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 1, next_id);
        break;
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15:
    case MENU_CNGTEX_TYPE__ITEM__16:
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        next_id = Menu_CursorMoveNext(id, MENU_UDLR_TYPE__RIGHT);
        if (next_id) if (cur + 1 != next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 2, next_id);
        if (id == MENU_CNGTEX_TYPE__ITEM__12) MI_CntDown_ItemScrl(pVariable, _id);
        break;
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        next_id = Menu_CursorMoveNext(id, MENU_UDLR_TYPE__RIGHT);
        if (next_id) if (cur + 1 != next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 3, next_id);
        if (id == MENU_CNGTEX_TYPE__BOOK__12) MI_CntDown_ItemScrl(pVariable, _id);
        break;
    }
}
void MI_Gene2_ItemScrl(union _VARIABLE_UN *pVariable, int _id)
{

    int id = _id % 100; int next_id;
    int cur;
    switch (id) { case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        next_id = Menu_CursorMoveNext(id, MENU_UDLR_TYPE__DOWN);
        if (next_id) if (cur + 3 != next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 1, next_id);

        if (id >= MENU_CNGTEX_TYPE__EQUIP__07 && id <= MENU_CNGTEX_TYPE__EQUIP__09) MI_CntDown_ItemScrl(pVariable, _id);
        break;
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15:
    case MENU_CNGTEX_TYPE__ITEM__16:
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        next_id = Menu_CursorMoveNext(id, MENU_UDLR_TYPE__DOWN);
        if (next_id) if (cur + 4 != next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 2, next_id);
        if (id >= MENU_CNGTEX_TYPE__ITEM__09 && id <= MENU_CNGTEX_TYPE__ITEM__12) MI_CntDown_ItemScrl(pVariable, _id);
        break;
    case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        next_id = Menu_CursorMoveNext(id, MENU_UDLR_TYPE__DOWN);
        if (next_id) if (cur + 4 != next_id) KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 3, next_id);
        if (id >= MENU_CNGTEX_TYPE__BOOK__09 && id <= MENU_CNGTEX_TYPE__BOOK__12) MI_CntDown_ItemScrl(pVariable, _id);
        break;
    }
}
void MI_Evrfrm_ItemScrl(union _VARIABLE_UN *pVariable, int _id)
{

    int id = _id % 100;
    int equip_type = _id / 100;
    s_item_use_check = 0;
    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_CANCEL:
    case MENU_CNGTEX_TYPE__EQUIP_CANCEL2:
        switch (now_equip_button) {
        case MENU_EQUIP_BUTTON_BATU:
            ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->variable._s32 = MENU_CNGTEX_TYPE__EQUIP_CANCEL; break;
        case MENU_EQUIP_BUTTON_SIKAKU: ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->variable._s32 = MENU_CNGTEX_TYPE__EQUIP_CANCEL; break;
        case MENU_EQUIP_BUTTON_SANKAKU: ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->variable._s32 = MENU_CNGTEX_TYPE__EQUIP_CANCEL; break;
        case MENU_EQUIP_BUTTON_MARU: ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->variable._s32 = MENU_CNGTEX_TYPE__EQUIP_CANCEL2; break; } break;
    case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14: case MENU_CNGTEX_TYPE__EQUIP__15: case MENU_CNGTEX_TYPE__EQUIP__16: case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16: case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09:
    case MENU_CNGTEX_TYPE__BOOK__10:
    case MENU_CNGTEX_TYPE__BOOK__11:
    case MENU_CNGTEX_TYPE__BOOK__12:
    case MENU_CNGTEX_TYPE__BOOK__13:
    case MENU_CNGTEX_TYPE__BOOK__14:
    case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16: { int hanbun;
        switch (id) { case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13: case MENU_CNGTEX_TYPE__EQUIP__14:
        case MENU_CNGTEX_TYPE__EQUIP__15:
        case MENU_CNGTEX_TYPE__EQUIP__16:
            if (equip_type != (now_equip_button == MENU_EQUIP_BUTTON_MARU))
            {
                ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->variable._s32 = 0;
                return; }
            hanbun = 6;
            break;
        case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16: hanbun = 8;
            break;
        case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13: case MENU_CNGTEX_TYPE__BOOK__14: case MENU_CNGTEX_TYPE__BOOK__15: case MENU_CNGTEX_TYPE__BOOK__16:
            hanbun = 8;
            break;
        }

        if (id == MENU_CNGTEX_TYPE__EQUIP__01 && s_force_anim_id_u >= 0) s_force_anim_ratio += 0.05f;
        if (id == MENU_CNGTEX_TYPE__ITEM__01 && s_force_anim_id_u >= 0) s_force_anim_ratio += 0.05f;
        if (id == MENU_CNGTEX_TYPE__BOOK__01 && s_force_anim_id_u >= 0) s_force_anim_ratio += 0.05f;
        if (s_force_anim_ratio > 1.0f) { s_force_anim_ratio = 0.0f; s_force_anim_id_u = -1; s_force_anim_id_d = -1; }

        if (id % 20 <= hanbun)
        {
            ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->force_anim_id = s_force_anim_id_u;
            ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->force_anim_ratio = s_force_anim_ratio;
        }
        else
        {
            ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->force_anim_id = s_force_anim_id_d;
            ((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->force_anim_ratio = s_force_anim_ratio;
        }

        MI_Evrfrm_CngTex(&((struct _MENU_ITEM_DATA_ST *)pVariable->_pv)->variable, id);

        break; }
    default: pVariable->_u16 = 0;
        break; }
}
void MI_Init_ItemScrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_ItemScrl(union _VARIABLE_UN *pVariable, int id)
{
    int cur;
    union _VARIABLE_UN vari;


    pVariable->_s32 = 0;

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        if (equip_offset == 0) {
            if (!s_scrl_on) {
                if (cur == 26) ((struct _menu_item_wati_flag_tag *)pVariable)->item_left |= 1; } }
    }
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        if (item_offset == 0) {
            if (!s_scrl_on) {
                if (cur == 26) ((struct _menu_item_wati_flag_tag *)pVariable)->item_left |= 1; } }
    }
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (book_offset == 0) {
            if (!s_scrl_on) {
                if (cur == 26) ((struct _menu_item_wati_flag_tag *)pVariable)->item_left |= 1; } }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (cur >= 26 && cur < 34)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__BOOK__05, MENU_ITEM_DATA_TYPE_ID);
            if (vari._s32 == 0) ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
        }
        if (s_BookFaile)
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
        }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        if (cur >= 26 && cur < 32)
        {
            vari = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__EQUIP__04, MENU_ITEM_DATA_TYPE_ID);
            if (vari._s32 == 0 || s_EquipFaile == 1)
            {





                ((struct _menu_item_wati_flag_tag *)pVariable)->item_decide |= 1;
            }
        }
    }

    if (id == MENU_CNGTEX_TYPE__EQUIP_CANCEL)
    {
        if (now_equip_button == MENU_EQUIP_BUTTON_MARU) {
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_decide |= 1; }
    }


    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2))
    {
        if (!s_item_use_check) ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
    }




    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        if (cur >= 26 && cur < 29)
        {

            if (!s_scrl_on) ((struct _menu_item_wati_flag_tag *)pVariable)->item_up |= 1;
        }
        if (cur >= 29 && cur < 32)
        {

            if (!s_scrl_on) ((struct _menu_item_wati_flag_tag *)pVariable)->item_down |= 1;
        }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        if (cur >= 26 && cur < 30)
        {

            if (!s_scrl_on) ((struct _menu_item_wati_flag_tag *)pVariable)->item_up |= 1;
        }
        if (cur >= 30 && cur < 34)
        {

            if (!s_scrl_on) ((struct _menu_item_wati_flag_tag *)pVariable)->item_down |= 1;
        }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (cur >= 26 && cur < 30)
        {

            if (!s_scrl_on) ((struct _menu_item_wati_flag_tag *)pVariable)->item_up |= 1;
        }
        if (cur >= 30 && cur < 34)
        {

            if (!s_scrl_on) ((struct _menu_item_wati_flag_tag *)pVariable)->item_down |= 1;
        }
    }

}



void MI_Get_Equip(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Equip(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Equip(union _VARIABLE_UN *pVariable, int id)
{
    pVariable->_s32 = 0;



    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_FU1:
    case MENU_CNGTEX_TYPE__EQUIP_FU2:
    case MENU_CNGTEX_TYPE__EQUIP_FU3:

        if (!CheckItemHave(3))
        {
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100067), 0, 0, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100067), 0, 0);
#endif
            Menu_SND_Play2D(22, 100, 0);
        }
        break;

    case MENU_CNGTEX_TYPE__EQUIP_BUKI:
        if (!CheckItemHave(4))
        {
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100070), 0, 0, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100070), 0, 0);
#endif
            Menu_SND_Play2D(22, 100, 0);
        }
        break;
    }
}



void MI_CntUp_Equip(union _VARIABLE_UN *pVariable, int id) {}



void MI_CntDown_Equip(union _VARIABLE_UN *pVariable, int id) {}




void MI_Gene1_Equip(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Equip(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Equip(union _VARIABLE_UN *pVariable, int id)
{


    int cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);

    switch (cur)
    {
    case 11: now_equip_button = MENU_EQUIP_BUTTON_BATU; break;
    case 12: now_equip_button = MENU_EQUIP_BUTTON_SIKAKU; break;
    case 13: now_equip_button = MENU_EQUIP_BUTTON_SANKAKU; break;
    case 21: now_equip_button = MENU_EQUIP_BUTTON_MARU; equip_offset = 0;
        break;
    }
    switch (cur)
    {
    case 11:
    case 12:
    case 13:
    case 21:


        item_offset = 0;
        book_offset = 0;
        break;
    }


    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_FU1:
    case MENU_CNGTEX_TYPE__EQUIP_FU2:
    case MENU_CNGTEX_TYPE__EQUIP_FU3:
    case MENU_CNGTEX_TYPE__EQUIP_BUKI:
        MI_Evrfrm_CngTex(pVariable, id);

        switch (now_equip_button)
        {
        case MENU_EQUIP_BUTTON_BATU: if (id == MENU_CNGTEX_TYPE__EQUIP_FU1) pVariable->_u16 = 0; break;
        case MENU_EQUIP_BUTTON_SIKAKU: if (id == MENU_CNGTEX_TYPE__EQUIP_FU2) pVariable->_u16 = 0; break;
        case MENU_EQUIP_BUTTON_SANKAKU: if (id == MENU_CNGTEX_TYPE__EQUIP_FU3) pVariable->_u16 = 0; break;
        case MENU_EQUIP_BUTTON_MARU: if (id == MENU_CNGTEX_TYPE__EQUIP_BUKI) pVariable->_u16 = 0; break; } break;




    case MENU_CNGTEX_TYPE__EQUIP_FU1 + 100:
    case MENU_CNGTEX_TYPE__EQUIP_FU2 + 100:
    case MENU_CNGTEX_TYPE__EQUIP_FU3 + 100:
    case MENU_CNGTEX_TYPE__EQUIP_BUKI + 100:
        MI_Evrfrm_CngTex(pVariable, id % 100);
        if (pVariable->_u16 == 0) { pVariable->_s32 = !id; }
        else { pVariable->_s32 = id; }
        break;
    case MENU_CNGTEX_TYPE__EQUIP_FU1 + 200:
    case MENU_CNGTEX_TYPE__EQUIP_FU2 + 200:
    case MENU_CNGTEX_TYPE__EQUIP_FU3 + 200:
    case MENU_CNGTEX_TYPE__EQUIP_BUKI + 200:
        switch (now_equip_button) {
        case MENU_EQUIP_BUTTON_BATU:
            if (id == MENU_CNGTEX_TYPE__EQUIP_FU1 + 200) MI_Evrfrm_CngTex(pVariable, id % 100); else pVariable->_u16 = 0; break;
        case MENU_EQUIP_BUTTON_SIKAKU: if (id == MENU_CNGTEX_TYPE__EQUIP_FU2 + 200) MI_Evrfrm_CngTex(pVariable, id % 100); else pVariable->_u16 = 0; break;
        case MENU_EQUIP_BUTTON_SANKAKU: if (id == MENU_CNGTEX_TYPE__EQUIP_FU3 + 200) MI_Evrfrm_CngTex(pVariable, id % 100); else pVariable->_u16 = 0; break;
        case MENU_EQUIP_BUTTON_MARU: if (id == MENU_CNGTEX_TYPE__EQUIP_BUKI + 200) MI_Evrfrm_CngTex(pVariable, id % 100); else pVariable->_u16 = 0; break;
        default: pVariable->_u16 = 0;
            break; }
        break;
    }
}
void MI_Init_Equip(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Equip(union _VARIABLE_UN *pVariable, int id)
{


    pVariable->_s32 = 0;
    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_FU1:
    case MENU_CNGTEX_TYPE__EQUIP_FU2:
    case MENU_CNGTEX_TYPE__EQUIP_FU3:

        if (!CheckItemHave(3))
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
        }
        break;
    case MENU_CNGTEX_TYPE__EQUIP_BUKI:

        if (!CheckItemHave(4))
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
        }
        break;
    }
}



void MI_Get_Num(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_Num(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Num(union _VARIABLE_UN *pVariable, int id) {}



void MI_CntUp_Num(union _VARIABLE_UN *pVariable, int id) {}




void MI_CntDown_Num(union _VARIABLE_UN *pVariable, int id) {}

void MI_Gene1_Num(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Num(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Num(union _VARIABLE_UN *pVariable, int id)
{
    int cur;

    pVariable->_s32 = 0;
    switch (id)
    {
    case MENU_CNGTEX_TYPE__EQUIP_FU1:
    case MENU_CNGTEX_TYPE__EQUIP_FU2:
    case MENU_CNGTEX_TYPE__EQUIP_FU3:
    case MENU_CNGTEX_TYPE__EQUIP_BUKI:

        pVariable->_s32 = GetEquipNum(id);
        break;


    case MENU_CNGTEX_TYPE__GET_ITEM:
        if (s_get_item_id < 0) pVariable->_s32 = 0;
        else pVariable->_s32 = s_now_get_item_num;

        if (s_get_item_id / 10000 == 2)
        {
            pVariable->_s32 = 0; }
        break;

    case MENU_CNGTEX_TYPE__ITEM:

        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        if (cur >= 26 && cur < 34)
        {
            *pVariable = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__ITEM__05, MENU_ITEM_DATA_TYPE_NUM);
        }
        else
        {
            pVariable->_s32 = 0; }
        break;


    case MENU_CNGTEX_TYPE__BOOK:
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (cur >= 26 && cur < 34)
        {
            *pVariable = GetItemData(cur - 26 + MENU_CNGTEX_TYPE__BOOK__05, MENU_ITEM_DATA_TYPE_NUM);
        }
        else { pVariable->_s32 = 0; }
        break;
    case MENU_CNGTEX_TYPE__EQUIP__01: case MENU_CNGTEX_TYPE__EQUIP__02: case MENU_CNGTEX_TYPE__EQUIP__03: case MENU_CNGTEX_TYPE__EQUIP__04: case MENU_CNGTEX_TYPE__EQUIP__05: case MENU_CNGTEX_TYPE__EQUIP__06: case MENU_CNGTEX_TYPE__EQUIP__07: case MENU_CNGTEX_TYPE__EQUIP__08: case MENU_CNGTEX_TYPE__EQUIP__09: case MENU_CNGTEX_TYPE__EQUIP__10: case MENU_CNGTEX_TYPE__EQUIP__11: case MENU_CNGTEX_TYPE__EQUIP__12: case MENU_CNGTEX_TYPE__EQUIP__13:
    case MENU_CNGTEX_TYPE__EQUIP__14:
    case MENU_CNGTEX_TYPE__EQUIP__15:
    case MENU_CNGTEX_TYPE__EQUIP__16:
        switch (now_equip_button)
        {
        case MENU_EQUIP_BUTTON_BATU:
        case MENU_EQUIP_BUTTON_SANKAKU:
        case MENU_EQUIP_BUTTON_SIKAKU:
            *pVariable = GetItemData(id, MENU_ITEM_DATA_TYPE_NUM); break;
        case MENU_EQUIP_BUTTON_MARU:
            pVariable->_s32 = 0;
            break; }
        break;
    case MENU_CNGTEX_TYPE__ITEM__01: case MENU_CNGTEX_TYPE__ITEM__02: case MENU_CNGTEX_TYPE__ITEM__03: case MENU_CNGTEX_TYPE__ITEM__04: case MENU_CNGTEX_TYPE__ITEM__05: case MENU_CNGTEX_TYPE__ITEM__06: case MENU_CNGTEX_TYPE__ITEM__07: case MENU_CNGTEX_TYPE__ITEM__08: case MENU_CNGTEX_TYPE__ITEM__09: case MENU_CNGTEX_TYPE__ITEM__10: case MENU_CNGTEX_TYPE__ITEM__11: case MENU_CNGTEX_TYPE__ITEM__12: case MENU_CNGTEX_TYPE__ITEM__13: case MENU_CNGTEX_TYPE__ITEM__14: case MENU_CNGTEX_TYPE__ITEM__15: case MENU_CNGTEX_TYPE__ITEM__16: case MENU_CNGTEX_TYPE__BOOK__01: case MENU_CNGTEX_TYPE__BOOK__02: case MENU_CNGTEX_TYPE__BOOK__03: case MENU_CNGTEX_TYPE__BOOK__04: case MENU_CNGTEX_TYPE__BOOK__05: case MENU_CNGTEX_TYPE__BOOK__06: case MENU_CNGTEX_TYPE__BOOK__07: case MENU_CNGTEX_TYPE__BOOK__08: case MENU_CNGTEX_TYPE__BOOK__09: case MENU_CNGTEX_TYPE__BOOK__10: case MENU_CNGTEX_TYPE__BOOK__11: case MENU_CNGTEX_TYPE__BOOK__12: case MENU_CNGTEX_TYPE__BOOK__13:
    case MENU_CNGTEX_TYPE__BOOK__14:
    case MENU_CNGTEX_TYPE__BOOK__15:
    case MENU_CNGTEX_TYPE__BOOK__16:
        *pVariable = GetItemData(id, MENU_ITEM_DATA_TYPE_NUM);


        break;
    }
    pVariable->_s32 += 100600;
    pVariable->_pv = KnMsgMng_GetMsgStr(pVariable->_s32);

}
void MI_Init_Num(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Num(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }

static int s_next_ctrl_or_item = -10;

















void MI_Get_ItemStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_ItemStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_ItemStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_ItemStr(union _VARIABLE_UN *pVariable, int id)
{
    union _VARIABLE_UN vari;

    if (s_next_ctrl_or_item <= 0) s_next_ctrl_or_item++;
    switch (id) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 7:


        MI_Evrfrm_ItemStr(&vari, 8);
        book_doc_page++;
        if (book_doc_page >= vari._u32)
        {
            if (vari._u32 == 0) book_doc_page = 0;
            else book_doc_page = vari._u32 - 1;
        }
        else
        {
            Menu_SND_Play2D(20, 100, 0);
        }

        break;
    }
}
void MI_CntDown_ItemStr(union _VARIABLE_UN *pVariable, int id)
{
    union _VARIABLE_UN vari;

    switch (id) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 7:


        MI_Evrfrm_ItemStr(&vari, 8);
        if (book_doc_page > 0)
        {
            book_doc_page--;
            Menu_SND_Play2D(22, 100, 0);
        }

        break;
    }
}
void MI_Gene1_ItemStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_ItemStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_ItemStr(union _VARIABLE_UN *pVariable, int id)
{ int cur; int s;
    int b;
    int sid;
    int cur_ctrl_id;
    enum _MENU_ITEM_DATA_TYPE_EN data_type;
    unsigned char *pTmpChar;
    switch (id)
    {
    case 1: s = 26; b = 31; sid = MENU_CNGTEX_TYPE__EQUIP__04; cur_ctrl_id = 1; data_type = MENU_ITEM_DATA_TYPE_NAME; break;
    case 2: s = 26; b = 31; sid = MENU_CNGTEX_TYPE__EQUIP__04; cur_ctrl_id = 1; data_type = MENU_ITEM_DATA_TYPE_NOTE; break;
    case 3: s = 26; b = 33; sid = MENU_CNGTEX_TYPE__ITEM__05; cur_ctrl_id = 2; data_type = MENU_ITEM_DATA_TYPE_NAME; break;
    case 4: s = 26; b = 33; sid = MENU_CNGTEX_TYPE__ITEM__05; cur_ctrl_id = 2; data_type = MENU_ITEM_DATA_TYPE_NOTE; break;
    case 5: s = 26; b = 33; sid = MENU_CNGTEX_TYPE__BOOK__05; cur_ctrl_id = 3; data_type = MENU_ITEM_DATA_TYPE_NAME; break;
    case 6: s = 26; b = 33; sid = MENU_CNGTEX_TYPE__BOOK__05; cur_ctrl_id = 3; data_type = MENU_ITEM_DATA_TYPE_NOTE; break;
    case 7: s = 26; b = 33; sid = MENU_CNGTEX_TYPE__BOOK__05; cur_ctrl_id = 3; data_type = MENU_ITEM_DATA_TYPE_DOC; break;
    case 8: s = 26; b = 33; sid = MENU_CNGTEX_TYPE__BOOK__05; cur_ctrl_id = 3; data_type = MENU_ITEM_DATA_TYPE_PAGE; break;

    case 9:
        pTmpChar = (unsigned char *)ItemMng_GetItemName_Direct(s_get_item_id);
        if (pTmpChar) MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)pTmpChar);
        else MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)"");
        pVariable->_p8 = aTmpItemName;
        return;

    case 10:
        pTmpChar = (unsigned char *)ItemMng_GetItemNote_Direct(s_get_item_id);
        if (pTmpChar) MsgStrCpy((unsigned short *)aTmpItemNote, (unsigned short *)pTmpChar);
        else MsgStrCpy((unsigned short *)aTmpItemNote, (const unsigned short *)"");
        pVariable->_p8 = aTmpItemNote;
        return; default: pVariable->_s32 = 0;
        return;
    }


    cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, cur_ctrl_id);
    if (cur >= s && cur <= b)
    {
        *pVariable = GetItemData(sid + (cur - s), data_type);
    }
    else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1)) { char *pMsg;
        struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
        int equip_type;
        int equip_id;
        int equip_num;
        cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        if (cur == 12)
        {
            GetMyEquipInfo(lpMy, 0, &equip_type, &equip_id, &equip_num);
            if (equip_type == 1)
            {
                if (data_type == MENU_ITEM_DATA_TYPE_NAME)
                {
                    pMsg = ItemMng_GetItemName(3, equip_id);
                    if (pMsg) MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)pMsg);
                    else MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)"");
                    pVariable->_p8 = aTmpItemName;
                }
                else if (data_type == MENU_ITEM_DATA_TYPE_NOTE)
                {
                    pMsg = ItemMng_GetItemNote(3, equip_id);
                    if (pMsg) MsgStrCpy((unsigned short *)aTmpItemNote, (unsigned short *)pMsg);
                    else MsgStrCpy((unsigned short *)aTmpItemNote, (const unsigned short *)"");
                    pVariable->_p8 = aTmpItemNote;
                }
                else {
                    pVariable->_s32 = 0; } }
            else {
                pVariable->_s32 = 0; } }
        else if (cur == 13)
        {
            GetMyEquipInfo(lpMy, 1, &equip_type, &equip_id, &equip_num);
            if (equip_type == 1)
            {
                if (data_type == MENU_ITEM_DATA_TYPE_NAME)
                {
                    pMsg = ItemMng_GetItemName(3, equip_id);
                    if (pMsg) MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)pMsg);
                    else MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)"");
                    pVariable->_p8 = aTmpItemName;
                }
                else if (data_type == MENU_ITEM_DATA_TYPE_NOTE)
                {
                    pMsg = ItemMng_GetItemNote(3, equip_id);
                    if (pMsg) MsgStrCpy((unsigned short *)aTmpItemNote, (unsigned short *)pMsg);
                    else MsgStrCpy((unsigned short *)aTmpItemNote, (const unsigned short *)"");
                    pVariable->_p8 = aTmpItemNote;
                }
                else {
                    pVariable->_s32 = 0; } }
            else {
                pVariable->_s32 = 0; } }
        else if (cur == 21)
        {
            equip_type = 0;
            equip_id = GameSt.PlayerId * 3 + (GetMyWeaponId(lpMy) + 1);
            if (equip_type == 0)
            {
                if (data_type == MENU_ITEM_DATA_TYPE_NAME)
                {
                    pMsg = ItemMng_GetItemName(4, equip_id);
                    if (pMsg) MsgStrCpy((unsigned short *)aTmpItemName, (unsigned short *)pMsg);
                    else MsgStrCpy((unsigned short *)aTmpItemName, (const unsigned short *)"");
                    pVariable->_p8 = aTmpItemName;
                }
                else if (data_type == MENU_ITEM_DATA_TYPE_NOTE)
                {
                    pMsg = ItemMng_GetItemNote(4, equip_id);
                    if (pMsg) MsgStrCpy((unsigned short *)aTmpItemNote, (unsigned short *)pMsg);
                    else MsgStrCpy((unsigned short *)aTmpItemNote, (const unsigned short *)"");
                    pVariable->_p8 = aTmpItemNote;
                }
                else {
                    pVariable->_s32 = 0; } }
            else {
                pVariable->_s32 = 0; } }
        else {
            pVariable->_s32 = 0; } }
    else { pVariable->_s32 = 0; }


    if (id == 8)
    {

        if (book_doc_page >= pVariable->_u32 - 1)
        {
            if (s_next_ctrl_or_item >= -10 && s_next_ctrl_or_item < 0) { s_next_ctrl_or_item++; }
            else if (s_next_ctrl_or_item == 1)
            {
                int msg_id = 100071;
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7))
                    msg_id = 100071;
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1))
                    msg_id = 100076;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsgStr(MENU_DIALOG_RESULT__PAGE_CHECK, (unsigned char *)KnMsgMng_GetMsgStr(msg_id), 0, 0, 17, 0);
#else
                Menu_SetDialogMsgStr(MENU_DIALOG_RESULT__PAGE_CHECK, (unsigned char *)KnMsgMng_GetMsgStr(msg_id), 0, 0, 17);
#endif
                s_next_ctrl_or_item = 2;
            }
            else if (s_next_ctrl_or_item == 2)
            {

                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__PAGE_CHECK); /* derived name */
                if (result)
                {
                    if (result == 1) s_next_ctrl_or_item = 3;
                    if (result == 2) { book_doc_page = 0;
                        s_next_ctrl_or_item = -10; } }
            }
            else if (s_next_ctrl_or_item == 3)
            {
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7))
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__MAIN_MENU, 7, 10);
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1))
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__ITEM_MENU, 1, 10);
                s_next_ctrl_or_item = -10;
            }
        }
        else { s_next_ctrl_or_item = -10; }
    }

}
void MI_Init_ItemStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_ItemStr(union _VARIABLE_UN *pVariable, int id)
{

    pVariable->_s32 = 0;






















    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1))
    {
        if (book_doc_page == 0)
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_option |= 1;
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_left |= 1;
        }
    }

}

enum _MENU_MEMOCA_STATE_MSG_TYPE_EN s_memoca_state_msg_id = M_MMC_SM__OK;
static enum _MENU_MEMOCA_REAL_TIME_CHECK_STATE_EN s_memoca_real_time_check_state =
    MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
static int s_end_save = 0;
static int menu_load_ok = 0;
static int menu_save_ok = 0;
static int s_load_slot = 0;
static int s_load_offset = 0;
static int memoca_index_offset = 0;
static enum _MENU_MEMOCA_STATE_EN s_memoca_state = MENU_MEMOCA_STATE_00;
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static int s_memoca_state_init_checking = 0;
static int use_memoca_slot = 0;
/* The link removed these variables: their names, their types and that they had initialisers are .debug's,
   the values are in no image (docs/FINISHING.md, F19). */
static int select_memoca_slot = 0;
static int check_slot_0 = 0;
static int check_slot_1 = 0;
static int checking_on = 0;
static int s_mc_retry_num = 0;
static unsigned char s_now_mode = 0;
static unsigned char s_now_port = 0;
static unsigned char s_now_data = 0;

static struct {
    unsigned char state[2];         /* 0 */
    unsigned char mode_[2];         /* 2 */
    unsigned char checking_port;    /* 4 */
    unsigned char checking_port_ok; /* 5 */
    unsigned char data_index;       /* 6 */
    unsigned char list_ok;          /* 7 */
    unsigned char checking_on;      /* 8 */
} MemocaMng;



















































































void Menu_SetEndSave(int on_off)
{
    s_end_save = on_off;
}







void Menu_SetLoadSlotOffsetReset(void)
{
    s_load_slot = 0; s_load_offset = 0;
    memoca_index_offset = 0; }
int Menu_IsLoaded(void) { return menu_load_ok; }
void Menu_SetUnLoaded(void) { menu_load_ok = 0; }
int Menu_IsSaved(void) { return menu_save_ok; }
void Menu_SetUnSaved(void) { menu_save_ok = 0; }

static enum _MENU_MEMOCA_REAL_TIME_CHECK_STATE_EN s_check_next_state =
    MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN;
static int s_check_next_msg_id = 0;

enum _MENU_MEMOCA_DECIDE_STATE_EN s_memoca_decide_state_order = MENU_MEMOCA_DECIDE_STATE__DMY;
enum _MENU_MEMOCA_DECIDE_STATE_EN s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
int s_next_mode = 0;
int s_fixed_fail_msg_id = 0;
enum _MENU_MEMOCA_DECIDE_STATE_EN s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__DMY;

/* The message of a port.  A card that is not there puts the load list back to its start.
   Derived name: the image has no copy of this function. */
static int Menu_GetMemocaMsg(int port)
{
    int msg = GetMemoryCardMessage(port);

    if (msg == 2 || msg == 4 || msg == 22 || msg == 23)
        Menu_SetLoadSlotOffsetReset();
    return msg;
}

#define MEMOCA_USE_MSG() Menu_GetMemocaMsg(use_memoca_slot - 1) /* derived name */
#define MEMOCA_IS_EXTRACTED()                                   /* derived name */                 \
    (MEMOCA_USE_MSG() == 2 || MEMOCA_USE_MSG() == 4 || MEMOCA_USE_MSG() == 22 ||                   \
     MEMOCA_USE_MSG() == 23 || Menu_GetMemocaMsg(MemocaMng.checking_port) == 1)
#define MEMOCA_IS_LACKING() (MEMOCA_USE_MSG() == 30 || MEMOCA_USE_MSG() == 31) /* derived name */
#define MEMOCA_IS_UNFORMAT()                                                   /* derived name */  \
    (MEMOCA_USE_MSG() == 3 || MEMOCA_USE_MSG() == 4 || MEMOCA_USE_MSG() == 21 ||                   \
     MEMOCA_USE_MSG() == 4)

/* Derived names: the image has no copy of these three functions. */
static void Menu_MemocaCheckStart(int mode, int port)
{
    if (!MemoryCardStart(mode, port, 0))
    {
        MemocaMng.checking_port = port;
        MemocaMng.mode_[MemocaMng.checking_port] = mode;
        MemocaMng.checking_on = 1;
        MemocaMng.checking_port_ok = 1;
    }
}

static void Menu_SetMemocaPortState(void) /* derived name */
{
    if (Menu_GetMemocaMsg(MemocaMng.checking_port) != 1)
        MemocaMng.state[MemocaMng.checking_port] = 1;
    else
        MemocaMng.state[MemocaMng.checking_port] = 2;
}

static void Menu_MemocaCheckProc(int mode, int port, int *pRet) /* derived name */
{
    *pRet = MemoryCardProc();
    if (*pRet || !MemocaMng.checking_on)
    {
        if (MemocaMng.checking_port_ok && *pRet)
            Menu_SetMemocaPortState();
        Menu_MemocaCheckStart(mode, port);
    }
}

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps two
 * arrays of 512 unsigned ints that no function left owns. The place is one of 173 free lines; that
 * one function had both, the name and the uses of the arrays are derived.
 */
void GetPacketBuf(unsigned int **lpPacket1, unsigned int **lpPacket2) /* derived name */
{
    static unsigned int DMABuf1[512];
    static unsigned int DMABuf2[512];

    *lpPacket1 = DMABuf1;
    *lpPacket2 = DMABuf2;
}













/* Derived names: the image has no copy of these two. */
#define MEMOCA_DECIDE_PROC(Ret, now_mode)                                                          \
    {                                                                                              \
        Ret = MemoryCardProc();                                                                    \
        if (Ret)                                                                                   \
        {                                                                                          \
            MemocaMng.checking_on = 0;                                                             \
            if (Menu_GetMemocaMsg(MemocaMng.checking_port) != 1)                                   \
                MemocaMng.state[MemocaMng.checking_port] = 1;                                      \
            else                                                                                   \
                MemocaMng.state[MemocaMng.checking_port] = 2;                                      \
            if (!(s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_OK_CHECK_MC_IN || \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_OK_CHECK_MC ||    \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC_IN ||        \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC ||           \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__PLAY_LOAD_IN ||               \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__PLAY_LOAD ||                  \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__LOAD_LISTLOAD_CHECK_MC_IN ||  \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__LOAD_LISTLOAD_CHECK_MC ||     \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC_IN ||            \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC ||               \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__SAVE_LISTLOAD_CHECK_MC_IN ||  \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__SAVE_LISTLOAD_CHECK_MC ||     \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN ||            \
                  s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC))                \
            {                                                                                      \
                if (MEMOCA_IS_EXTRACTED() &&                                                       \
                    !(s_memoca_decide_state ==                                                     \
                          MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN ||           \
                      s_memoca_decide_state ==                                                     \
                          MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US))               \
                    s_memoca_decide_state =                                                        \
                        MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;               \
            }                                                                                      \
            now_mode = MemocaMng.mode_[MemocaMng.checking_port];                                   \
        }                                                                                          \
    }

#define MEMOCA_DECIDE_START(Ret) /* derived name */                                                \
    {                                                                                              \
        switch (s_memoca_decide_state)                                                             \
        {                                                                                          \
        case MENU_MEMOCA_DECIDE_STATE__DMY:                                                        \
        case MENU_MEMOCA_DECIDE_STATE__END_WAIT_IN:                                                \
        case MENU_MEMOCA_DECIDE_STATE__END_WAIT:                                                   \
        case MENU_MEMOCA_DECIDE_STATE__END_IN:                                                     \
        case MENU_MEMOCA_DECIDE_STATE__END:                                                        \
        case MENU_MEMOCA_DECIDE_STATE__CANCEL_IN:                                                  \
        case MENU_MEMOCA_DECIDE_STATE__CANCEL:                                                     \
            break;                                                                                 \
        case MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC_IN:                                        \
        case MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC:                                           \
        case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN:                                            \
        case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC:                                               \
        case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC_IN:                                            \
        case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC:                                               \
        case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_END_CHECK_US_IN:                                  \
        case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_END_CHECK_US:                                     \
        case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_END_CHECK_US_IN:                                  \
        case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_END_CHECK_US:                                     \
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN:                          \
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US:                             \
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN:                             \
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US:                                \
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN:                                       \
            if (!s_next_mode)                                                                      \
                break;                                                                             \
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US:                                          \
            if (!KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0) && !s_next_mode)             \
                break;                                                                             \
        default:                                                                                   \
            if (Ret || !MemocaMng.checking_on)                                                     \
            {                                                                                      \
                menu_load_ok = 0;                                                                  \
                if (!MemoryCardStart(s_next_mode, MemocaMng.checking_port, MemocaMng.data_index))  \
                {                                                                                  \
                    MemocaMng.mode_[MemocaMng.checking_port] = s_next_mode;                        \
                    MemocaMng.checking_on = 1;                                                     \
                    s_next_mode = 0;                                                               \
                }                                                                                  \
            }                                                                                      \
        }                                                                                          \
    }

void Menu_ClearMemocaMng(void)
{
    memset(&MemocaMng, 0, sizeof(MemocaMng));
    MemocaMng.state[0] = 2;
    MemocaMng.state[1] = 2;
    MemocaMng.checking_port_ok = 0;
}


static int Menu_CheckSetMemocaState(void)
{

    switch (Menu_GetMemocaMsg(MemocaMng.checking_port))
    {
    case 0: s_memoca_state_msg_id = M_MMC_SM__ERR; break;
    case 1: s_memoca_state_msg_id = MemocaMng.checking_port == 0 ? M_MMC_SM__SLOT1_NONE : M_MMC_SM__SLOT2_NONE; break;
    case 2: s_memoca_state_msg_id = M_MMC_SM__SLOT1_EXTRACTED + MemocaMng.checking_port; break;
    case 3: s_memoca_state_msg_id = M_MMC_SM__NON_FORMAT; break;
    case 4: s_memoca_state_msg_id = M_MMC_SM__SLOT1_EXTRACTED + MemocaMng.checking_port; break;
    case 20: s_memoca_state_msg_id = M_MMC_SM__ERR; break;
    case 21: s_memoca_state_msg_id = M_MMC_SM__NON_FORMAT; break;
    case 22: s_memoca_state_msg_id = M_MMC_SM__SLOT1_EXTRACTED + MemocaMng.checking_port; break;
    case 23: s_memoca_state_msg_id = M_MMC_SM__LACKING; break;
    case 30: s_memoca_state_msg_id = M_MMC_SM__LACKING; break;
    case 31: s_memoca_state_msg_id = M_MMC_SM__LACKING; break;
    case 40: s_memoca_state_msg_id = M_MMC_SM__LACKING; break;
    case 45: s_memoca_state_msg_id = M_MMC_SM__LACKING; break;
    case 46: s_memoca_state_msg_id = M_MMC_SM__ERR; break;
    case 50: s_memoca_state_msg_id = M_MMC_SM__FOMAT_FAILE; break;
    case 51: s_memoca_state_msg_id = M_MMC_SM__FORMAT_NOW; break;
    case 52: s_memoca_state_msg_id = M_MMC_SM__END_FORMAT; break;
    case 60: s_memoca_state_msg_id = M_MMC_SM__SAVE_NOW; break;
    case 61: s_memoca_state_msg_id = M_MMC_SM__SAVE_FAILE; break;
    case 62: s_memoca_state_msg_id = M_MMC_SM__SAVE_OK; break;
    case 70: s_memoca_state_msg_id = M_MMC_SM__LOAD_NOW; break;
    case 71: s_memoca_state_msg_id = M_MMC_SM__LOAD_FAILE; break;
    case 72: s_memoca_state_msg_id = M_MMC_SM__LOAD_OK; break;
    case 99: s_memoca_state_msg_id = M_MMC_SM__ERR; break;
    case 100: s_memoca_state_msg_id = M_MMC_SM__ERR; break;
    default: s_memoca_state_msg_id = M_MMC_SM__ERR;
        break; }
    return s_memoca_state_msg_id;
}

static int Menu_CallMemocaStateDialog(void)
{
    int dialog_arg = 0;



    switch (Menu_GetMemocaMsg(MemocaMng.checking_port)) { case 0: break;
    case 1: break;
    case 2: break;
    case 3: break;
    case 4: break;
    case 20: break;
    case 21: break;
    case 22: break;
    case 23:
        break;
    case 30:
        dialog_arg = GetNeedCluster(ExistKuonData()); break;
    case 31: dialog_arg = GetNeedCluster(ExistKuonData());
        break;
    case 40: break;
    case 45: break;
    case 46: break;
    case 50: break;
    case 51: break;
    case 52: break;
    case 60: break;
    case 61: break;
    case 62: break;
    case 70: break;
    case 71: break;
    case 72: break;
    case 99: break;
    case 100: break;
    default: break; }


    Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100500 + Menu_CheckSetMemocaState()),
#if defined(VERSION_USA) || defined(VERSION_PAL)
                      dialog_arg, 0, 0);
#else
                      dialog_arg, 0);
#endif
    return s_memoca_state_msg_id;
}















































void MI_Get_Memoca(union _VARIABLE_UN *pVariable, int id)
{
    int cur;




























    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
        KnMenuMng_GetCursorId(KUON_MENU__END_SAVE_MENU, 0);
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
        KnMenuMng_GetCursorId(KUON_MENU__SAVE_MENU, 0);
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
        KnMenuMng_GetCursorId(KUON_MENU__LOAD_MENU, 0);





    if (id == 1) { int Ret;
        switch (s_memoca_real_time_check_state)
        {

        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT:

            Menu_ClearMemocaMng();
            s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST_IN;
            break;

        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST_IN:
            Menu_MemocaCheckStart(0, 0);
            s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST0;
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0, MENU_DIALOG_CALL__NO_PAD, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0, MENU_DIALOG_CALL__NO_PAD);
#endif
            break;

        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST0:
            Menu_MemocaCheckProc(0, MemocaMng.checking_port == 0, &Ret);
            if (Ret) {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST1; }
            break;

        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST1:
            Menu_MemocaCheckProc(0, MemocaMng.checking_port == 0, &Ret);
            if (Ret)
            {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN;
                Menu_ResetDialog(MENU_DIALOG_RESULT__MEMOCA); } break;



        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN_FRONT:

            if (Menu_IsDialogUse() > 0)
                break;


            if (s_check_next_msg_id)
            {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(s_check_next_msg_id), 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(s_check_next_msg_id), 0, 0);
#endif
                s_check_next_msg_id = 0;
            }
            else {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN;
            }
            /* fall through */
        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN:
            if (Menu_IsDialogUse() > 0)
                break;




            Menu_MemocaCheckStart(0, 0);
            s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK;
            /* fall through */
        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK:


            Menu_MemocaCheckProc(0, MemocaMng.checking_port == 0, &Ret);

            break;

        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_DECIDE_WAIT:

            MemocaMng.list_ok = 0;
            if (!use_memoca_slot)
            {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100519), 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100519), 0, 0);
#endif
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN;
                break; }


            Menu_MemocaCheckProc(1, (unsigned char)(use_memoca_slot - 1), &Ret);
#if defined(VERSION_USA) || defined(VERSION_PAL)
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0, MENU_DIALOG_CALL__NO_PAD, 0);
#else
            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0, MENU_DIALOG_CALL__NO_PAD);
#endif
            if (Ret)
            {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_DECIDE_OK;
                if (s_end_save)


                    s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_UNFORMAT_CHECK_MC_IN;
            }



            break;

        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_DECIDE_OK:


            Ret = MemoryCardProc();
            if (Ret)
            {
                MemocaMng.checking_on = 0;
                if (!KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                    Menu_ResetDialog(MENU_DIALOG_RESULT__MEMOCA);
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
                {

                    if (Ret > 0 && ExistKuonData())
                    {
                        GetMemoryCardMessage(MemocaMng.checking_port);
                        MemocaMng.state[MemocaMng.checking_port] = MemocaMng.list_ok = 1;
                        if (s_end_save) menu_save_ok = KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 1) != 0;
                    }


                    else
                    {
                        int mc_msg = GetMemoryCardMessage(MemocaMng.checking_port);
                        MemocaMng.list_ok = 0;
                        MemocaMng.state[MemocaMng.checking_port] = 1;
                        if (mc_msg != 1 && !ExistKuonData())
                        {

                            s_check_next_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN_FRONT;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100519), 0, 0, 0);
                            s_check_next_msg_id = 0;
#elif defined(VERSION_JPN)
                            s_check_next_msg_id = 100519;
#else
                            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100519), 0, 0);
                            s_check_next_msg_id = 0;
#endif
                        }
                        else
                        {
                            if (mc_msg == 1)
                            {
                                s_check_next_state =
                                    MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN_FRONT;
                                s_check_next_msg_id = 100500 + Menu_CheckSetMemocaState();
                            }
#ifdef VERSION_JPN
                        }
#endif


                            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0, 0);
                        }
#elif defined(VERSION_JPN)
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0);
#else
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0);
                        }
#endif
























                        if (Menu_GetMemocaMsg(MemocaMng.checking_port) == 1) { MemocaMng.state[MemocaMng.checking_port] = 2; }
                    }
                }

                else
                {
                    if (Ret > 0)
                    {

                        if (s_end_save)
                        {
                            s_memoca_real_time_check_state =
                                MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_SAVE;
                            break;
                        }


                        GetMemoryCardMessage(MemocaMng.checking_port);
                        MemocaMng.list_ok = 1;
                        MemocaMng.state[MemocaMng.checking_port] = 1;

                    }


                    else
                    {
                        int mc_msg = GetMemoryCardMessage(MemocaMng.checking_port);
                        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                            Menu_ResetDialog(MENU_DIALOG_RESULT__MEMOCA);
                        MemocaMng.list_ok = 0;
                        MemocaMng.state[MemocaMng.checking_port] = 1;
                        if (MEMOCA_IS_LACKING())
                        {
                            s_check_next_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN_FRONT;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0, 0);
                            s_check_next_msg_id = 0;
#elif defined(VERSION_JPN)
                            s_check_next_msg_id = 100514;
#else
                            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0);
                            s_check_next_msg_id = 0;
#endif
                        }
                        else
                        {
                            if (mc_msg == 1)
                            {
                                s_check_next_state =
                                    MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN_FRONT;
                                s_check_next_msg_id = 100500 + Menu_CheckSetMemocaState();
                            }
#ifdef VERSION_JPN
                        }
#endif


                            Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0, 0);
                        }
#elif defined(VERSION_JPN)
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0);
#else
                                              (unsigned char *)KnMsgMng_GetMsgStr(100498), 0, 0);
                        }
#endif

























                        if (Menu_GetMemocaMsg(MemocaMng.checking_port) == 1) { MemocaMng.state[MemocaMng.checking_port] = 2; }
                    }
                }
                MemocaMng.checking_on = 0;
                Menu_CheckSetMemocaState();

                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                Menu_CheckSetMemocaState();
                if (MemocaMng.checking_on != 1 && use_memoca_slot && (use_memoca_slot != 1 || MemocaMng.state[0] == 1) &&
                    (use_memoca_slot != 2 || MemocaMng.state[1] == 1) && MemocaMng.list_ok == 1)
                {
                    s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_WAIT; s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
                        KnMenuMng_SetForceChangeCursorId(KUON_MENU__LOAD_MENU, 0, 33);
                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
                        KnMenuMng_SetForceChangeCursorId(KUON_MENU__SAVE_MENU, 0, 30);
                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                    {
                        menu_save_ok = 0;
                        s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_SAVE;
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__PLAY_SAVE_IN;
                    }
                }

                else
                {
                    s_memoca_real_time_check_state = s_check_next_state;
                    s_check_next_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN; }
            }
            break;




        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK_IN:

            if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100072), 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100072), 0, 0);
#endif
            else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100073), 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100073), 0, 0);
#endif
            else
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100074), 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100074), 0, 0);
#endif
            s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK;
            break;
        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK:
        {
            enum _KUON_MENU__TYPE_EN now_ctrl = KUON_MENU__DMY_MENU;

            Ret = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA);
            if (Ret)
            {
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                    now_ctrl = KUON_MENU__END_SAVE_MENU;
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
                    now_ctrl = KUON_MENU__SAVE_MENU;
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
                    now_ctrl = KUON_MENU__LOAD_MENU;


                if (Ret == 1)
                { if (now_ctrl != KUON_MENU__DMY_MENU) KnMenuMng_SetForceChangeCursorId(now_ctrl, 0, 0); }
                if (Ret == 2)
                    s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK;
            }
            break;
        }
        case MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_SAVE:


            MI_Evrfrm_Load(pVariable, 111);
            if (menu_save_ok == 1)
            {
                KnMenuMng_SetForceChangeCursorId(KUON_MENU__END_SAVE_MENU, 0, 30);
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_WAIT;
            }
            else if (s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__NOTHING || s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__END)
            {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK_IN;
            }
            break;
        }
    }







































    if (MemocaMng.state[0] != 1 && MemocaMng.state[1] != 1) s_memoca_state = MENU_MEMOCA_STATE_00;
    if (MemocaMng.state[0] == 1 && MemocaMng.state[1] != 1) s_memoca_state = MENU_MEMOCA_STATE_10;
    if (MemocaMng.state[0] != 1 && MemocaMng.state[1] == 1) s_memoca_state = MENU_MEMOCA_STATE_01;
    if (MemocaMng.state[0] == 1 && MemocaMng.state[1] == 1) s_memoca_state = MENU_MEMOCA_STATE_11;







    pVariable->_s32 = 0;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
        cur = KnMenuMng_GetCursorId(KUON_MENU__END_SAVE_MENU, 0);
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
        cur = KnMenuMng_GetCursorId(KUON_MENU__SAVE_MENU, 0);
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
        cur = KnMenuMng_GetCursorId(KUON_MENU__LOAD_MENU, 0);
    switch (id)
    {
    case 1: if (cur != 21 && s_memoca_state == MENU_MEMOCA_STATE_11) { pVariable->_s32 = id; return; } break;
    case 5: if (cur != 22 && s_memoca_state == MENU_MEMOCA_STATE_11) { pVariable->_s32 = id; return; } break;
    case 6: if (cur == 21 && s_memoca_state == MENU_MEMOCA_STATE_11) { pVariable->_s32 = id; return; } break;
    case 7: if (cur == 22 && s_memoca_state == MENU_MEMOCA_STATE_11) { pVariable->_s32 = id; return; } break;
    case 8: if (s_memoca_state == MENU_MEMOCA_STATE_11) { pVariable->_s32 = id; return; } break;
    case 9: if (s_memoca_state == MENU_MEMOCA_STATE_11) { pVariable->_s32 = id; return; } break;
    case 2: if (s_memoca_state == MENU_MEMOCA_STATE_10) { pVariable->_s32 = id; return; } break;
    case 3: if (s_memoca_state == MENU_MEMOCA_STATE_10) { pVariable->_s32 = id; return; }
        if (s_memoca_state == MENU_MEMOCA_STATE_01) { pVariable->_s32 = id; return; } break;
    case 4: if (s_memoca_state == MENU_MEMOCA_STATE_01) { pVariable->_s32 = id; return; }
        break;
    }

    {
        int cur = 0;



        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
            cur = KnMenuMng_GetCursorId(KUON_MENU__END_SAVE_MENU, 0);
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
            cur = KnMenuMng_GetCursorId(KUON_MENU__SAVE_MENU, 0);
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
            cur = KnMenuMng_GetCursorId(KUON_MENU__LOAD_MENU, 0);

        switch (s_memoca_state)
        {
        case MENU_MEMOCA_STATE_00: use_memoca_slot = 0; break;
        case MENU_MEMOCA_STATE_10: use_memoca_slot = 1; break;
        case MENU_MEMOCA_STATE_01: use_memoca_slot = 2; break;

        case MENU_MEMOCA_STATE_11:

            if (cur == 21) use_memoca_slot = 1;
            if (cur == 22) use_memoca_slot = 2;
            break;
        default: use_memoca_slot = 0;
            break; }
        switch (s_memoca_state) { case MENU_MEMOCA_STATE_00:
            use_memoca_slot = 0;
            break;
        case MENU_MEMOCA_STATE_10: use_memoca_slot = 1; break;
        case MENU_MEMOCA_STATE_01: use_memoca_slot = 2; break;

        case MENU_MEMOCA_STATE_11:

            if (cur == 21) use_memoca_slot = 1;
            if (cur == 22) use_memoca_slot = 2;
            break;
        default: use_memoca_slot = 0;
            break; }


        pVariable->_s32 = 0;
        return;
    }
}

void MI_Set_Memoca(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Memoca(union _VARIABLE_UN *pVariable, int id)
{
    int cur;

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
        cur = KnMenuMng_GetCursorId(KUON_MENU__END_SAVE_MENU, 0);
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0))
        cur = KnMenuMng_GetCursorId(KUON_MENU__SAVE_MENU, 0);
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0))
        cur = KnMenuMng_GetCursorId(KUON_MENU__LOAD_MENU, 0);

    switch (s_memoca_state)
    {
    case MENU_MEMOCA_STATE_00: use_memoca_slot = 0; break;
    case MENU_MEMOCA_STATE_10: use_memoca_slot = 1; break;
    case MENU_MEMOCA_STATE_01: use_memoca_slot = 2; break;

    case MENU_MEMOCA_STATE_11:

        if (cur == 21) use_memoca_slot = 1;
        if (cur == 22) use_memoca_slot = 2;
        break;
    default: use_memoca_slot = 0;
        break; }


    if (s_memoca_state == MENU_MEMOCA_STATE_00)
    {
        unsigned char aDmy[16] = "";
        unsigned char *pMemocaNothing = (unsigned char *)KnMsgMng_GetMsgStr(100527);
        s_memoca_state_msg_id = M_MMC_SM__SLOT12_NONE;
        if (!pMemocaNothing) pMemocaNothing = aDmy;
#if defined(VERSION_USA) || defined(VERSION_PAL)
        Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, pMemocaNothing, 0, 0, 0);
#else
        Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, pMemocaNothing, 0, 0);
#endif
        return;
    }







    MemocaMng.list_ok = 0;
    MemocaMng.checking_port = use_memoca_slot - 1;
    if (s_end_save) MemocaMng.mode_[MemocaMng.checking_port] = 4;
    else MemocaMng.mode_[MemocaMng.checking_port] = 1;
    MemoryCardStart(MemocaMng.mode_[MemocaMng.checking_port], MemocaMng.checking_port, 0);
    MemocaMng.checking_on = 1;



    if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK)
        s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_DECIDE_WAIT;


    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))


        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__PLAY_SAVE_IN;


    Menu_SND_Play2D(17, 100, 0);

}
void MI_CntUp_Memoca(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Memoca(union _VARIABLE_UN *pVariable, int id) {}


void MI_Gene1_Memoca(union _VARIABLE_UN *pVariable, int id)
{
    if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK)
        s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK_IN;
}
void MI_Gene2_Memoca(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_Memoca(union _VARIABLE_UN *pVariable, int id)
{

    MI_Get_Memoca(pVariable, id);
    menu_load_ok = 0;
    menu_save_ok = 0;



    if (!use_memoca_slot) s_memoca_state_msg_id = M_MMC_SM__SLOT12_NONE;
    else
        Menu_CheckSetMemocaState();
}
void MI_Init_Memoca(union _VARIABLE_UN *pVariable, int id) {}

void MI_Check_Memoca(union _VARIABLE_UN *pVariable, int id)
{
    pVariable->_s32 = 0;







    s_memoca_state_msg_id = M_MMC_SM__OK;


    if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK_IN ||
        s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK ||
        s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST_IN ||
        s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST0 ||
        s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST1 ||
        s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT)
    {
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_decide |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_cancel |= 1;
    }
    if (s_memoca_real_time_check_state != MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK)
    {
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_up |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_down |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_left |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_right |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_decide |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_cancel |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->item_option |= 1;
    }

}

/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static unsigned char s_aTmpMemocaPlayStateStr[512] = "";
static unsigned char aTmpMemocaData[4][5][64] = {0};
























int stg_str_key;
int stg_str_vib;
int stg_str_bgm;
int stg_str_se;
int stg_str_voice;
int stg_str_kido;
int stg_str_SndMode;
#ifndef VERSION_KOR
int stg_str_lang;
#endif

void MI_Get_Load(union _VARIABLE_UN *pVariable, int id)
{

    int data_index = id / 10 + memoca_index_offset;
    int data_type = id % 10;
    SAVE_DATA_HEADER *lpSaveData = GetSaveDataHeader(0);

    lpSaveData += data_index - 1;

    switch (data_type)
    {
    case 1:


#ifdef VERSION_JPN
        sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "%02d,", data_index); pVariable->_p8 = aTmpMemocaData[id / 10 - 1][data_type - 1]; break;
#else
        FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1], (unsigned char *)KnMsgMng_GetMsgStr(300017), data_index); pVariable->_p8 = aTmpMemocaData[id / 10 - 1][data_type - 1]; break;
#endif





    case 2:


#ifdef VERSION_JPN
        if (lpSaveData->Use) sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "%s", KnMsgMng_GetMsgStr(100200 + lpSaveData->Player));
        else sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "%s", "----");
#else
        if (lpSaveData->Use) FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1], (unsigned char *)KnMsgMng_GetMsgStr(300011), KnMsgMng_GetMsgStr(100200 + lpSaveData->Player));
        else FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1],
                              (unsigned char *)KnMsgMng_GetMsgStr(300011),
                              KnMsgMng_GetMsgStr(300014));
#endif
        pVariable->_p8 = aTmpMemocaData[id / 10 - 1][data_type - 1];


        break;



    case 3:
#ifdef VERSION_JPN
        if (lpSaveData->Use) sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "/%s", KnMsgMng_GetMsgStr(110000 + lpSaveData->Map));
        else sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "/%s", "----");
#else
        if (lpSaveData->Use) FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1], (unsigned char *)KnMsgMng_GetMsgStr(300012), KnMsgMng_GetMsgStr(110000 + lpSaveData->Map));
        else FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1],
                              (unsigned char *)KnMsgMng_GetMsgStr(300012),
                              KnMsgMng_GetMsgStr(300015));
#endif
        pVariable->_p8 = aTmpMemocaData[id / 10 - 1][data_type - 1];


        break;


    case 4:
        if (lpSaveData->Use)
        {




#ifdef VERSION_JPN
            sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "/%03d:%02d:%02d",
                    lpSaveData->Time / 216000, lpSaveData->Time / 3600 % 60,
                    lpSaveData->Time / 60 % 60);
#else
            FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1],
                              (unsigned char *)KnMsgMng_GetMsgStr(300013),
                              lpSaveData->Time / 216000, lpSaveData->Time / 3600 % 60,
                              lpSaveData->Time / 60 % 60);
#endif
        }
        else {
#ifdef VERSION_JPN
            sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "---:--:--");
#else
            FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1],
                              (unsigned char *)KnMsgMng_GetMsgStr(300016));
#endif
        }
        pVariable->_p8 = aTmpMemocaData[id / 10 - 1][data_type - 1];


        break;



    case 5:
#ifdef VERSION_JPN
        if (lpSaveData->Use) sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "/%s", KnMsgMng_GetMsgStr(100210 + lpSaveData->Level));
        else sprintf((char *)aTmpMemocaData[id / 10 - 1][data_type - 1], "/%s", "----");
#else
        if (lpSaveData->Use) FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1], (unsigned char *)KnMsgMng_GetMsgStr(300018), KnMsgMng_GetMsgStr(100210 + lpSaveData->Level));
        else FsFontReplaceText(aTmpMemocaData[id / 10 - 1][data_type - 1],
                              (unsigned char *)KnMsgMng_GetMsgStr(300019),
                              KnMsgMng_GetMsgStr(300019));
#endif
        pVariable->_p8 = aTmpMemocaData[id / 10 - 1][data_type - 1];

        break;



    default:
        pVariable->_s32 = 0;
        break;
    }
}

void MI_Set_Load(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Load(union _VARIABLE_UN *pVariable, int id)
{

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1))
    {
        if (s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__NOTHING)
        {
            s_memoca_decide_state_order = MENU_MEMOCA_DECIDE_STATE__PLAY_SAVE_IN;
        }
    }
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1))
    {
        if (s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__NOTHING)
        {
            s_memoca_decide_state_order = MENU_MEMOCA_DECIDE_STATE__PLAY_LOAD_IN;
        }
    }

}

void MI_CntUp_Load(union _VARIABLE_UN *pVariable, int id)
{

    if (id == 41) {
        if (memoca_index_offset < 4)
        {

            if (s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__NOTHING)
            {
                memoca_index_offset++;
                Menu_SND_Play2D(20, 100, 0); }
        }
    }
}
void MI_CntDown_Load(union _VARIABLE_UN *pVariable, int id)
{

    if (id == 11) {
        if (memoca_index_offset > 0)
        {

            if (s_memoca_decide_state == MENU_MEMOCA_DECIDE_STATE__NOTHING)
            {
                memoca_index_offset--;
                Menu_SND_Play2D(20, 100, 0); }
        }
    }
}

void MI_Gene1_Load(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Load(union _VARIABLE_UN *pVariable, int id) {}

void MI_Evrfrm_Load(union _VARIABLE_UN *pVariable, int id)
{
    int cur;

    int old_checking_on = MemocaMng.checking_on;

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__SAVE_MENU, 1);
        switch (cur) {
        case 51:
            MemocaMng.data_index = memoca_index_offset; break;
        case 52: MemocaMng.data_index = memoca_index_offset + 1; break;
        case 53: MemocaMng.data_index = memoca_index_offset + 2; break;
        case 54: MemocaMng.data_index = memoca_index_offset + 3;
            break;
        }
    }

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1))
    {
        cur = KnMenuMng_GetCursorId(KUON_MENU__LOAD_MENU, 1);
        switch (cur)
        {
        case 51: MemocaMng.data_index = memoca_index_offset; break;
        case 52: MemocaMng.data_index = memoca_index_offset + 1; break;
        case 53: MemocaMng.data_index = memoca_index_offset + 2; break;
        case 54: MemocaMng.data_index = memoca_index_offset + 3;
            break;
        }
    }

    MI_Get_Load(pVariable, id % 100);







































































































    if (id == 111)
    {
        int Ret_M = 0;
        int now_check_mode = -1;
        int brk;



        switch (s_memoca_decide_state)
        {
        case MENU_MEMOCA_DECIDE_STATE__DMY:
        case MENU_MEMOCA_DECIDE_STATE__END_WAIT_IN:
        case MENU_MEMOCA_DECIDE_STATE__END_WAIT:
        case MENU_MEMOCA_DECIDE_STATE__END_IN:
        case MENU_MEMOCA_DECIDE_STATE__END:
        case MENU_MEMOCA_DECIDE_STATE__CANCEL_IN:
        case MENU_MEMOCA_DECIDE_STATE__CANCEL:
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN:
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US:
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN:
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US:
            break;
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN:
        case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US:
            if (!KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                break;
        /* fall through */ default:

            MEMOCA_DECIDE_PROC(Ret_M, now_check_mode);
            break;
        }


        do
        {
            brk = 1;
            switch (s_memoca_decide_state)
            {
            case MENU_MEMOCA_DECIDE_STATE__NOTHING:

                if (old_checking_on == 1)
                {


                    if (Ret_M)
                    {
                        if (MEMOCA_IS_EXTRACTED())
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN; break;
                        }
                        else if (s_memoca_decide_state_order != MENU_MEMOCA_DECIDE_STATE__DMY)
                        {
                            s_memoca_decide_state = s_memoca_decide_state_order;
                            s_memoca_decide_state_order = MENU_MEMOCA_DECIDE_STATE__DMY;
                        }
                    }
                }
                else if (old_checking_on == 0)
                {
                    s_next_mode = 0;
                    if (s_memoca_decide_state_order != MENU_MEMOCA_DECIDE_STATE__DMY)
                    {
                        s_memoca_decide_state = s_memoca_decide_state_order;
                        s_memoca_decide_state_order = MENU_MEMOCA_DECIDE_STATE__DMY;
                    }
                }
                break;





            case MENU_MEMOCA_DECIDE_STATE__PLAY_SAVE_IN: s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__PLAY_SAVE:
                if (old_checking_on == 1)
                {

                    if (Ret_M)
                    {
                        if (MEMOCA_IS_EXTRACTED())
                        { s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN; }
                        else {
                            s_memoca_decide_state =
                                MENU_MEMOCA_DECIDE_STATE__SAVE_UNFORMAT_CHECK_MC_IN;


                            brk = 0;
                        }
                    }
                }
                else { s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_UNFORMAT_CHECK_MC_IN; }
                break;



            case MENU_MEMOCA_DECIDE_STATE__SAVE_UNFORMAT_CHECK_MC_IN:
                s_next_mode = 0;
                if (!KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
#if defined(VERSION_USA) || defined(VERSION_PAL)
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                    Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__SAVE_UNFORMAT_CHECK_MC:


                if (Ret_M)
                {
                    if (now_check_mode != 0)
                    {
                        if (s_next_mode != 0) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED()) {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            break; }
                    }

                    else
                    {
                        if (MEMOCA_IS_UNFORMAT())
                        { s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_PLAY_CHECK_US_IN; }
                        else if (Menu_GetMemocaMsg(MemocaMng.checking_port))
                        {

                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100498;
                            if (MEMOCA_IS_EXTRACTED())
                            { s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN; }
                            else if (MEMOCA_IS_LACKING())
                            {
#ifdef VERSION_JPN
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN;
#else
                                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN;
#endif
                            }






                            else
                            {
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                            }
                        }
                        else {
                            if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                            {
                                if (ExistKuonData())
                                    s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_SAVE_UPDATE_SAVE_CHECK_US_IN;
                                else
                                    s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC_IN;
                            }
                            else
                            {
                                if (ExistSaveData(MemocaMng.data_index))
                                    s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_UPDATE_SAVE_CHECK_US_IN;
                                else
                                    s_memoca_decide_state =
                                        MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN;
                            }
                        }
                        brk = 0;
                    }
                }


                break;




            case MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_PLAY_CHECK_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100504), 0, 0, 1);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100504), 0, 0);
#endif

                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_PLAY_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    if (result == 1)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_OK_CHECK_MC_IN;
                    if (result == 2)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__CANCEL_IN; }
            }
            break;




            case MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_OK_CHECK_MC_IN:

                s_next_mode = 5;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                  (unsigned char *)KnMsgMng_GetMsgStr(100505), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                s_memoca_decide_state++;
                /* fall through */

            case MENU_MEMOCA_DECIDE_STATE__SAVE_FORMAT_OK_CHECK_MC:
                if (Ret_M)
                {
                    if (now_check_mode != 5)
                    {
                        if (s_next_mode != 5) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED())
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            s_next_mode = 0;
                        }
                    }

                    else
                    {
                        if (MEMOCA_IS_EXTRACTED())
                        { s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN; break; }


#if defined(VERSION_USA) || defined(VERSION_PAL)
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                        if (Ret_M > 0 && MEMOCA_USE_MSG() == 52)
                        {
                            if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))


                                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC_IN;
                            else
                                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN;
                        }

                        if (Ret_M < 0)
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100507;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }
                break;




            case MENU_MEMOCA_DECIDE_STATE__END_SAVE_UPDATE_SAVE_CHECK_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100509), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100509), 0, 0);
#endif
                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__END_SAVE_UPDATE_SAVE_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    if (result == 1)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC_IN;
                    if (result == 2)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__CANCEL_IN; }
            }
            break;



            case MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC_IN:
                ItemMng_Add_Direct(14029, -1);
                s_next_mode = 4; s_memoca_decide_state++;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                  (unsigned char *)KnMsgMng_GetMsgStr(100510), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__END_SAVE_SAVE_MC:


                if (Ret_M)
                {
                    if (now_check_mode != 4)
                    {
                        if (s_next_mode != 4) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED())
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            s_next_mode = 0;
                        }
                    }





                    else
                    {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                        if (Ret_M > 0 && MEMOCA_USE_MSG() == 62)
                        {
                            menu_save_ok = KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1) != 0;
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_END_CHECK_US_IN;
                        }
                        else if (Ret_M)
                        {







                            ItemMng_Add_Direct(14029, 1);
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100513;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else if (MEMOCA_IS_LACKING())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }
                break;




            case MENU_MEMOCA_DECIDE_STATE__SAVE_UPDATE_SAVE_CHECK_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100509), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100509), 0, 0);
#endif
                s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__SAVE_UPDATE_SAVE_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    if (result == 1)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN;

                    if (result == 2)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__CANCEL_IN; }
            }
            break;



            case MENU_MEMOCA_DECIDE_STATE__SAVE_LISTLOAD_CHECK_MC_IN:
                s_next_mode = 1;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100510), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__SAVE_LISTLOAD_CHECK_MC:


                if (Ret_M)
                {
                    if (now_check_mode != 1)
                    {
                        if (s_next_mode != 1) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED()) {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            break; }
                    }




                    else
                    {
                        if (Ret_M > 0)
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN;
                        if (Ret_M < 0)
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100513;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }
                break;



            case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC_IN:
                ItemMng_Add_Direct(14029, -1);
                s_next_mode = 3; s_memoca_decide_state++;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                  (unsigned char *)KnMsgMng_GetMsgStr(100510), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                /* fall through */


            case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_MC:


                if (Ret_M)
                {
                    if (now_check_mode != 3)
                    {
                        if (s_next_mode != 3) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED())
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            s_next_mode = 0;
                        }
                    }





                    else
                    {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                        if (Ret_M > 0 && MEMOCA_USE_MSG() == 62)
                        {

                            s_load_slot = MemocaMng.checking_port;
                            s_load_offset = MemocaMng.data_index;
                            menu_save_ok = KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1) != 0;
                            s_memoca_decide_state =
                                MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_END_CHECK_US_IN;

                        }
                        else if (Ret_M)
                        {

                            ItemMng_Add_Direct(14029, 1);
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100513;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else if (MEMOCA_IS_LACKING())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }

                break;




            case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_END_CHECK_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100512), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100512), 0, 0);
#endif

                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__SAVE_SAVE_END_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    if (result == 1)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_IN;
                    if (result == 2)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_IN; }
            }
            break;







            case MENU_MEMOCA_DECIDE_STATE__PLAY_LOAD_IN:
                s_next_mode = 1;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__PLAY_LOAD:


                if (Ret_M)
                {
                    if (now_check_mode != 1)
                    {
                        if (s_next_mode != 1) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED()) {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            break; }
                    }




                    else
                    {
                        if (Ret_M > 0)
                        {
                            if (ExistSaveData(MemocaMng.data_index))
                                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__LOAD_UPDATE_LOAD_CHECK_US_IN;
                            else
                                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__LOAD_DATA_CHECK_US_IN;
                        }
                        if (Ret_M < 0)
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100498;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }
                break;



            case MENU_MEMOCA_DECIDE_STATE__LOAD_DATA_CHECK_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100519), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100519), 0, 0);
#endif
                s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__LOAD_DATA_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    if (MEMOCA_IS_EXTRACTED())
                    { s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN; }
                    else
                    {
                        if (result == 1)
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__CANCEL_IN;

                        if (result == 2)
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__CANCEL_IN; }
                }
            }
            break;


            case MENU_MEMOCA_DECIDE_STATE__LOAD_UPDATE_LOAD_CHECK_US_IN:

#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100515), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100515), 0, 0);
#endif

                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__LOAD_UPDATE_LOAD_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    if (result == 1)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC_IN;

                    if (result == 2)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__CANCEL_IN; }
            }
            break;



            case MENU_MEMOCA_DECIDE_STATE__LOAD_LISTLOAD_CHECK_MC_IN:
                s_memoca_decide_state++; s_next_mode = 1;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                  (unsigned char *)KnMsgMng_GetMsgStr(100516), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                /* fall through */

            case MENU_MEMOCA_DECIDE_STATE__LOAD_LISTLOAD_CHECK_MC:
                if (Ret_M)
                {
                    if (now_check_mode != 1)
                    {
                        if (s_next_mode != 1) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED()) {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            break; }
                    }




                    else
                    {
                        if (Ret_M > 0)
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC_IN;
                        if (Ret_M < 0)
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100518;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }
                break;



            case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC_IN:
                s_memoca_decide_state++; s_next_mode = 2;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
                                  (unsigned char *)KnMsgMng_GetMsgStr(100516), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                /* fall through */





            case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_MC:
                if (Ret_M)
                {
                    if (now_check_mode != 2)
                    {
                        if (s_next_mode != 2) s_memoca_decide_state--;
                        if (MEMOCA_IS_EXTRACTED())
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            s_next_mode = 0;
                        }
                    }





                    else
                    {
#if defined(VERSION_USA) || defined(VERSION_PAL)
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                        if (Ret_M > 0 && MEMOCA_USE_MSG() == 72)
                        {

                            s_load_slot = MemocaMng.checking_port;
                            s_load_offset = MemocaMng.data_index;
                            s_memoca_decide_state =
                                MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_END_CHECK_US_IN;

                        }
                        else if (Ret_M)
                        {
                            s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN;
                            s_fixed_fail_msg_id = 100518;
                            if (MEMOCA_IS_EXTRACTED())
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                            else
                                s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                        }
                    }
                }
                break;




            case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_END_CHECK_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(100517), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(100517), 0, 0);
#endif

                s_memoca_decide_state++;
            /* fall through */ case MENU_MEMOCA_DECIDE_STATE__LOAD_LOAD_END_CHECK_US:
            {
                int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA); /* derived name */
                if (result)
                {
                    menu_load_ok = KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1) != 0;
                    if (result == 1) {
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_IN;
                    }
                    if (result == 2)
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_IN; }
            }
            break;







            case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US_IN:

                if (MEMOCA_IS_EXTRACTED())
                { s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN; break; }


#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_CallMemocaStateDialog();

                s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_US:
                if (Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA))
                    s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
                break;



            case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US_IN:








#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif

                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  (unsigned char *)KnMsgMng_GetMsgStr(s_fixed_fail_msg_id), 0, 0, 0);
#else
                                  (unsigned char *)KnMsgMng_GetMsgStr(s_fixed_fail_msg_id), 0, 0);
#endif
                s_memoca_decide_state++;

                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_FAILE_FIXED_MSG_US: if (Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA))
                {
                    if (s_fixed_end_state == MENU_MEMOCA_DECIDE_STATE__DMY)


                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__FIXED_FAILE_AFTER_ADVANCE_IMPOSSIBLE_MC_IN;
                    else s_memoca_decide_state = s_fixed_end_state;
                    s_fixed_end_state = MENU_MEMOCA_DECIDE_STATE__DMY;
                }
                break;



            case MENU_MEMOCA_DECIDE_STATE__FIXED_FAILE_AFTER_ADVANCE_IMPOSSIBLE_MC_IN:
                s_next_mode = 0;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(120038), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  MENU_DIALOG_CALL__NO_PAD, 0);
#else
                                  MENU_DIALOG_CALL__NO_PAD);
#endif
                s_memoca_decide_state++; break;


            case MENU_MEMOCA_DECIDE_STATE__FIXED_FAILE_AFTER_ADVANCE_IMPOSSIBLE_MC:
                if (Ret_M)
                {
                    if (MEMOCA_IS_EXTRACTED())
                    {
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN;
                        break;
                    }
                    else
                    {
                        MEMOCA_USE_MSG();
                        s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
#if defined(VERSION_USA) || defined(VERSION_PAL)
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                        Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                    }
                }
                break;




            case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US_IN:
#if defined(VERSION_USA) || defined(VERSION_PAL)
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0, 0);
#else
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, 0, 0, 0);
#endif
                Menu_SetDialogMsg(MENU_DIALOG_RESULT__MEMOCA, (unsigned char *)KnMsgMng_GetMsgStr(100500 + (enum _MENU_MEMOCA_STATE_MSG_TYPE_EN)(M_MMC_SM__SLOT1_EXTRACTED + MemocaMng.checking_port)),
#if defined(VERSION_USA) || defined(VERSION_PAL)
                                  0, 0, 0);
#else
                                  0, 0);
#endif
                s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__SAVELOAD_ADVANCE_IMPOSSIBLE_US:
                if (Menu_GetDialogResult(MENU_DIALOG_RESULT__MEMOCA))
                {
                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                        s_memoca_real_time_check_state =
                            MENU_MEMOCA_REAL_TIME_CHECK_STATE_TOGGLE_CHECK;
                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1))
                        KnMenuMng_SetForceChangeCursorId(KUON_MENU__SAVE_MENU, 1, 0);

                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1))
                        KnMenuMng_SetForceChangeCursorId(KUON_MENU__LOAD_MENU, 1, 0);

                    s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_WAIT_IN;
                }
                break;


            case MENU_MEMOCA_DECIDE_STATE__END_WAIT_IN: s_memoca_decide_state++;


                break;
            case MENU_MEMOCA_DECIDE_STATE__END_WAIT:
                break;
            case MENU_MEMOCA_DECIDE_STATE__END_IN: s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__END:
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))


                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__END_SAVE_MENU, 0, 1);


                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1))
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__SAVE_MENU, 1, 1);

                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1))
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__LOAD_MENU, 1, 1);
                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__END_WAIT_IN;
                break;


            case MENU_MEMOCA_DECIDE_STATE__CANCEL_IN: s_memoca_decide_state++;
                /* fall through */
            case MENU_MEMOCA_DECIDE_STATE__CANCEL:
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0))
                {
                }



                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1))
                {
                }
                if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1))
                { }
                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;






                break;
            }
        } while (!brk);



        MEMOCA_DECIDE_START(Ret_M);



































    }



























}
void MI_Init_Load(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Load(union _VARIABLE_UN *pVariable, int id)
{



    pVariable->_s32 = 0;
    if (!menu_load_ok && !menu_save_ok)
    {
        ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
        ((struct _menu_item_wati_flag_tag *)pVariable)->through |= 1;
    }
    else
    {
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1))
        {
        }
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1))
        {
        }
    }

    if (s_memoca_decide_state != MENU_MEMOCA_DECIDE_STATE__NOTHING)
    {
        pVariable->_s32 = -1;
    }

    if (id == 41) {
        if (memoca_index_offset >= 4)
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_down |= 1; }
    }
    if (id == 11) {
        if (memoca_index_offset <= 0)
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->item_up |= 1; }
    }
}


void MI_Get_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}

void MI_Evrfrm_SL_Scrl(union _VARIABLE_UN *pVariable, int id)
{
    pVariable->_f32 = memoca_index_offset / 4.0f;
}
void MI_Init_SL_Scrl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_SL_Scrl(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }





void Menu_SettingStore(void)
{
    stg_str_key = GameSt.KeyConfType;
    stg_str_vib = GameSt.PadVib;
    stg_str_bgm = GetVagMasterVolume(0);
    stg_str_se = SND_GetVol(SND_VOLKIND_SE);
    stg_str_voice = GetVagMasterVolume(1);
    stg_str_kido = GameSt.Brightness;
    stg_str_SndMode = g_pSndMng->SndMode;
#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    stg_str_lang = GameSt.VoiceLanguage;
#endif
}
/* Puts back what Menu_SettingStore kept.  Derived name: the image has no copy of this function. */ void Menu_SettingRestore(void)
{
    GameSt.KeyConfType = stg_str_key;
    GameSt.PadVib = stg_str_vib;
    SetVagMasterVolume(0, stg_str_bgm);
    SND_SqSetVolume(stg_str_bgm / 16383.0f * 255.0f);
    SND_SetVol(SND_VOLKIND_SE, stg_str_se);
    SetVagMasterVolume(1, stg_str_voice);
    GameSt.Brightness = stg_str_kido;
    g_pSndMng->SndMode = stg_str_SndMode;
#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    GameSt.VoiceLanguage = stg_str_lang;
#endif
}
void MI_Get_Setting(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingStore();
}
void MI_Set_Setting(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingRestore();
}

void MI_Decide_Setting(union _VARIABLE_UN *pVariable, int id)
{
    KnMenuWindMng_SetTopWindRate();
}
void MI_CntUp_Setting(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Setting(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_Setting(union _VARIABLE_UN *pVariable, int id)
{

    GameSt.KeyConfType = 0;
    GameSt.PadVib = 1;
    SetVagMasterVolume(0, 16383);
    SND_SqSetVolume(255);
    SND_SetVol(SND_VOLKIND_SE, 127);
    SetVagMasterVolume(1, 16383);
    GameSt.Brightness = 0;
    g_pSndMng->SndMode = SND_MODE_SURROUND;
#if defined(VERSION_USA) || defined(VERSION_PAL)
    GameSt.VoiceLanguage = 1;
#endif
}
void MI_Gene2_Setting(union _VARIABLE_UN *pVariable, int id)
{

    Menu_SettingStore();
}
void MI_Evrfrm_Setting(union _VARIABLE_UN *pVariable, int id) {}
void MI_Init_Setting(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Setting(union _VARIABLE_UN *pVariable, int id) {}

enum _MENU_GOTO_TITLE_STATE_EN s_go_ttl_state = MENU_GOTO_TITLE_STATE__WAIT;












void MI_Get_GoTtl(union _VARIABLE_UN *pVariable, int id) {}



void MI_Set_GoTtl(union _VARIABLE_UN *pVariable, int id) {}

void MI_Decide_GoTtl(union _VARIABLE_UN *pVariable, int id)
{
    if (s_go_ttl_state == MENU_GOTO_TITLE_STATE__WAIT) s_go_ttl_state = MENU_GOTO_TITLE_STATE__CHECK_IN;
}
void MI_CntUp_GoTtl(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_GoTtl(union _VARIABLE_UN *pVariable, int id) {}



void MI_Gene1_GoTtl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_GoTtl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_GoTtl(union _VARIABLE_UN *pVariable, int id)
{

    switch (s_go_ttl_state)
    {
    case MENU_GOTO_TITLE_STATE__WAIT:
        break;
    case MENU_GOTO_TITLE_STATE__CHECK_IN:
        Menu_ResetDialog(MENU_DIALOG_RESULT__MEMOCA);
        Menu_SetDialogMsg(MENU_DIALOG_RESULT__GENE1, (unsigned char *)KnMsgMng_GetMsgStr(100075), 0,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                          0, 0);
#else
                          0);
#endif

        s_go_ttl_state = MENU_GOTO_TITLE_STATE__CHECK;
        break;


    case MENU_GOTO_TITLE_STATE__CHECK: { int result = Menu_GetDialogResult(MENU_DIALOG_RESULT__GENE1); /* derived name */
        if (result)
        {
            if (result == 1)
            {
                SetGoToTitleFlag();
                s_go_ttl_state = MENU_GOTO_TITLE_STATE__END;
            }
            else
            {
                s_go_ttl_state = MENU_GOTO_TITLE_STATE__WAIT; } }
        break;
    }
    case MENU_GOTO_TITLE_STATE__END:
        break;
    }
}
void MI_Init_GoTtl(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_GoTtl(union _VARIABLE_UN *pVariable, int id)
{

    if (s_go_ttl_state == MENU_GOTO_TITLE_STATE__CHECK_IN || s_go_ttl_state == MENU_GOTO_TITLE_STATE__CHECK) {
        ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide |= 1;
    }
}

static unsigned char aTmpHelpStr[128] = "";
static unsigned char aTmpHelpStr2[128] = "";
static unsigned char aTmpStr_Page[32];
#ifdef VERSION_JPN
static unsigned char aTmpBtnGuide[30][64] = {0};
#else
static unsigned char aTmpBtnGuide[30][128] = {0};
#endif
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static unsigned char aTmpBtnGuide2[256] = "";































































void MI_Get_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_HelpStr(union _VARIABLE_UN *pVariable, int id)
{

    int msg_id = 100399;
    int cur;

    if (id > 20000)
    {
        MsgStrCpy((unsigned short *)aTmpHelpStr2, (const unsigned short *)"");
        switch (id) {
        case 10001:
            MsgStrCpy((unsigned short *)aTmpHelpStr2, (const unsigned short *)"");
            break; }
        pVariable->_p8 = aTmpHelpStr2;
    }

    else if (id > 10000) {
        unsigned char *pTmpStr;
        switch (id)
        {
        case 10001: msg_id = 100062 + MemocaMng.checking_port;
            break;
        }
        pTmpStr = (unsigned char *)KnMsgMng_GetMsgStr(msg_id);
        if (pTmpStr)
        {
            MsgStrCpy((unsigned short *)aTmpHelpStr2, (unsigned short *)pTmpStr);
        }
        else { sprintf((char *)aTmpHelpStr2, ""); }

        pVariable->_p8 = aTmpHelpStr2;
    }

    else
    {
        cur = KnMenuMng_GetCursorId(id / 100, id % 100);
        switch (id / 100)
        {
        case KUON_MENU__MAIN_MENU:

            switch (id % 100)
            {
            case 0:

                switch (cur)
                {
                case 0: msg_id = 100301; break;
                case 6: msg_id = 100302; break;
                case 12: msg_id = 100303; break;
                case 18: msg_id = 100304; break;
                case 24: msg_id = 100305; break;
                case 30: msg_id = 100306;
                    break; }
                break;
            case 1:
            {
                int cancel_offset = 0;
                switch (cur) {
                case 11:
                    msg_id = 100311; break;
                case 12: msg_id = 100312; break;
                case 13: msg_id = 100313; break;
                case 21: msg_id = 100314; break;
                case 25:
                    if (now_equip_button == MENU_EQUIP_BUTTON_SIKAKU) cancel_offset = 1;
                    if (now_equip_button == MENU_EQUIP_BUTTON_SANKAKU) cancel_offset = 2;
                    if (now_equip_button == MENU_EQUIP_BUTTON_MARU) cancel_offset = 3;
                    msg_id = 100375 + cancel_offset; break;
                case 26: msg_id = 100316; break;
                case 27: msg_id = 100316; break;
                case 28: msg_id = 100316; break;
                case 29: msg_id = 100316; break;
                case 30: msg_id = 100316; break;
                case 31: msg_id = 100316;
                    break; }
                break; }
            case 2:

                switch (cur) {
                case 26:
                    msg_id = 100331; break;
                case 27: msg_id = 100331; break;
                case 28: msg_id = 100331; break;
                case 29: msg_id = 100331; break;
                case 30: msg_id = 100331; break;
                case 31: msg_id = 100331; break;
                case 32: msg_id = 100331; break;
                case 33: msg_id = 100331;
                    break; }
                break;
            case 3:

                switch (cur) {
                case 26:
                    msg_id = 100341; break;
                case 27: msg_id = 100341; break;
                case 28: msg_id = 100341; break;
                case 29: msg_id = 100341; break;
                case 30: msg_id = 100341; break;
                case 31: msg_id = 100341; break;
                case 32: msg_id = 100341; break;
                case 33: msg_id = 100341;
                    break; }
                break;
            case 4:
            case 5:
                break;



















            case 6:

                switch (cur)
                {
                case 9: msg_id = 100381; break;
                case 10: msg_id = 100382; break;
                case 11: msg_id = 100383;
                    break; }
                break;
            case 7:
                break;
            }
            break;

































        case KUON_MENU__SAVE_MENU:









            switch (id % 100)
            {
            case 0:






                msg_id = 100391;
                if (!use_memoca_slot) msg_id = 100527;

                if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST_IN || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST0 || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST1 || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT) msg_id = 100099;
                if (Menu_IsDialogUse()) msg_id = 100099;
                if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_WAIT || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK)
                {
                    msg_id = 100099; }
                break;
            case 1:

                switch (cur) {
                case 0:
                    msg_id = 100394; break;
                case 1: msg_id = 100394; break;
                case 51: msg_id = 100394; break;
                case 52: msg_id = 100394; break;
                case 53: msg_id = 100394; break;
                case 54: msg_id = 100394;
                    break;
                }
                break;
            }


            break;
        case KUON_MENU__END_SAVE_MENU:

            switch (id % 100)
            {
            case 0:

                switch (cur)
                {
                case 21: msg_id = 100391; break;
                case 22: msg_id = 100392;
                    break;
                }
                if (!use_memoca_slot) msg_id = 100527;

                if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST_IN || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST0 || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST1 || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT) msg_id = 100099;
                if (Menu_IsDialogUse()) msg_id = 100099;
                if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_WAIT || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK)
                {
                    msg_id = 100099; }
                break;
            }
            break;
        case KUON_MENU__LOAD_MENU:

            switch (id % 100)
            {
            case 0:






                msg_id = 100391;
                if (!use_memoca_slot) msg_id = 100527;

                if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST_IN || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST0 || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_FIRST1 || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT) msg_id = 100099;
                if (Menu_IsDialogUse()) msg_id = 100099;
                if (s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_WAIT || s_memoca_real_time_check_state == MENU_MEMOCA_REAL_TIME_CHECK_STATE_END_CHECK)
                {
                    msg_id = 100099;
                }
                break;
            case 1:

                switch (cur) {
                case 0:
                    msg_id = 100393; break;
                case 1: msg_id = 100393; break;
                case 51: msg_id = 100393; break;
                case 52: msg_id = 100393; break;
                case 53: msg_id = 100393; break;
                case 54: msg_id = 100393;
                    break;
                }
                break;
            }


            break;
        case KUON_MENU__SET_MENU:

            switch (id % 100)
            {
            case 0:

                switch (cur)
                {
                case 6: msg_id = 100361; break;
                case 7: msg_id = 100362; break;
                case 8: msg_id = 100363; break;
                case 9: msg_id = 100364; break;
                case 10: msg_id = 100365; break;
                case 11: msg_id = 100366; break;
                case 12: msg_id = 100367; break;
                case 16: msg_id = 100369; break;
                case 17: msg_id = 100370; break;
#ifdef VERSION_JPN
                case 18: msg_id = 100371;
                    break; }
#elif defined(VERSION_KOR)
                case 18: msg_id = 100371; break;
                }
#else
                case 18: msg_id = 100371; break;
                case 72: msg_id = 100368;
                    break; }
#endif
                break;
            case 1:

                switch (cur)
                {
                case 80: msg_id = Menu_GetMovementHelpId();
                    break;
                }
                break;
            }
            break;
        }

        {
            unsigned char *pTmpStr = (unsigned char *)KnMsgMng_GetMsgStr(msg_id);
            if (pTmpStr)
            {
                MsgStrCpy((unsigned short *)aTmpHelpStr, (unsigned short *)pTmpStr);
            }
            else { sprintf((char *)aTmpHelpStr, ""); }

            pVariable->_p8 = aTmpHelpStr; }
    } }
void MI_Init_HelpStr(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_HelpStr(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }







void MI_Get_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_BtnGuide(union _VARIABLE_UN *pVariable, int id)
{

    int msg_id = 100550 + id;
    union _VARIABLE_UN vari;
    int end_page = 0;
    int start_page = 0;

    switch (id) { case 21:
    case 22:
    case 23:

        MI_Evrfrm_ItemStr(&vari, 8);
        if (book_doc_page >= vari._u32 - 1) end_page = 1;
        if (book_doc_page == 0) start_page = 1;
        break;
    case 24: case 25:
    case 26:
        if (book_doc_page >= ItemMng_GetDocumentPageNum(s_get_item_id % 1000) - 1) end_page = 1;
        if (book_doc_page == 0) start_page = 1;
        break;
    }

































    switch (id)
    {
    case 20:

        pVariable->_s32 = 0;
        if (Menu_GetTexId_now() == 500 || Menu_GetTexId_now() == 501) {
            if (Menu_CheckVisitMap(Menu_GetTexId_now()))
                pVariable->_s32 = id; }
        return;


    case 5:
        if (Menu_GetMapTexSorL() != MENU_RELOAD_MAP_TYPE__SMAP)
            msg_id = 100560;

        if (!Menu_CheckVisitMap(Menu_GetTexId_now()) || Menu_GetTexId_now() == 501)
        {
            msg_id = 100577;
        }

        break;
    case 15:

        if (Menu_GetTexId_now() != 501)
            msg_id = 100569;
        break;

    case 14:
        if (s_get_item_id / 10000 % 10 != 2)
        {
            if (Menu_GetItemBufOn()) msg_id = 100578;
            else msg_id = 100566;
        }
        else { msg_id = 100567; }
        break;
    case 16:

        if (book_doc_page >= ItemMng_GetDocumentPageNum(s_get_item_id % 1000) - 1)
            msg_id = 100548;
        else msg_id = 100568;
        break;
    case 8:

        MI_Evrfrm_ItemStr(&vari, 8);
        if (book_doc_page >= vari._u32 - 1) msg_id = 100550;
        else msg_id = 100549;
        break;

    case 21:

        msg_id = 100571;
        if (end_page) msg_id = 100573;
        break;
    case 22:

        msg_id = 100572;
        if (start_page) msg_id = 100569;
        break;
    case 23:

        msg_id = 100575;
        break;
    case 24:

        msg_id = 100571;
        if (end_page) msg_id = 100574;
        break;
    case 25:

        msg_id = 100572;
        if (start_page) msg_id = 100569;
        break;
    case 26:

        msg_id = 100576;
        break;
    }


    {
        unsigned short **pTmpStr = (unsigned short **)KnMsgMng_GetMsgStr(msg_id);
        if (pTmpStr)
        {
            MsgStrCpy((unsigned short *)aTmpBtnGuide[id], (unsigned short *)pTmpStr);
        }
#ifdef VERSION_PAL
        else {
            aTmpBtnGuide[id][0] = 0;
            aTmpBtnGuide[id][1] = 0;
        }
#else
        else { sprintf((char *)aTmpBtnGuide[id], ""); }
#endif

        pVariable->_p8 = aTmpBtnGuide[id]; }
}
void MI_Init_BtnGuide(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_BtnGuide(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }





void MI_Get_Arrow(union _VARIABLE_UN *pVariable, int id)
{
    int scrl_on;

    pVariable->_s32 = id;


    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1))
    {
        KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 1);
        if (id == 1 && equip_offset == 0) pVariable->_s32 = 0;
        if (id == 2)
        {
            scrl_on = Menu_ScrlCheck_down(29);
            if (!scrl_on) pVariable->_s32 = 0;
        }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2))
    {
        KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 2);
        if (id == 1 && item_offset == 0) pVariable->_s32 = 0;
        if (id == 2)
        {
            scrl_on = Menu_ScrlCheck_down(50);
            if (!scrl_on) pVariable->_s32 = 0;
        }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3))
    {
        KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);
        if (id == 1 && book_offset == 0) pVariable->_s32 = 0;
        if (id == 2)
        {
            scrl_on = Menu_ScrlCheck_down(70);
            if (!scrl_on) pVariable->_s32 = 0;
        }
    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7)) {
        union _VARIABLE_UN vari;
        KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 3);



        MI_Evrfrm_ItemStr(&vari, 8);
        if (id == 1 && book_doc_page == 0) pVariable->_s32 = 0;
        if (id == 2)
        {
            if (book_doc_page >= vari._u32 - 1)
            {
                pVariable->_s32 = 0;
            }
        }
        if (id == 3)
        {

#ifdef VERSION_JPN
            sprintf((char *)aTmpStr_Page, "%d / %d ", book_doc_page + 1, vari._s32);
#else
            FsFontReplaceText(aTmpStr_Page, (unsigned char *)KnMsgMng_GetMsgStr(300020),
                              book_doc_page + 1, vari._s32);
#endif


            pVariable->_p8 = aTmpStr_Page;
        }

    }



    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1)) {
        union _VARIABLE_UN vari;
        KnMenuMng_GetCursorId(KUON_MENU__ITEM_MENU, 1);



        MI_Evrfrm_ItemStr(&vari, 8);
        if (id == 1 && book_doc_page == 0) pVariable->_s32 = 0;
        if (id == 2)
        {
            if (book_doc_page >= vari._u32 - 1)
            {
                pVariable->_s32 = 0;
            }
        }
        if (id == 3)
        {


#ifdef VERSION_JPN
            sprintf((char *)aTmpStr_Page, "%d / %d ", book_doc_page + 1, vari._s32);
#else
            FsFontReplaceText(aTmpStr_Page, (unsigned char *)KnMsgMng_GetMsgStr(300020),
                              book_doc_page + 1, vari._s32);
#endif


            pVariable->_p8 = aTmpStr_Page;
        }
    }


}

void MI_Set_Arrow(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_Arrow(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_Arrow(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_Arrow(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_Arrow(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_Arrow(union _VARIABLE_UN *pVariable, int id) {}

void MI_Evrfrm_Arrow(union _VARIABLE_UN *pVariable, int id)
{
    MI_Get_Arrow(pVariable, id);
}
void MI_Init_Arrow(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_Arrow(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }

#define MENU_MAP_TEX_NUM 6 /* derived name */

static struct _MM_TEX_INFO_ST s_tex_id_table[MENU_MAP_TEX_NUM] = {
#include "menu_util/s_tex_id_table.inc"
};

static struct _MENU_MAP_DATA_ST s_MapData;

static enum _MENU_RELOAD_MAP_TYPE_EN s_MapTex_SorL = MENU_RELOAD_MAP_TYPE__SMAP;
/* The link removed s_menu_map_now_map_id, _old_tex_id and _text_id and pMenuMapTexList: their names, their
   types and that they had initialisers are .debug's, the values are in no image (docs/FINISHING.md, F19). */
static int s_menu_map_now_map_id = 0;
static int s_menu_map_now_tex_id = 0;
static int s_menu_map_old_tex_id = 0;
static void *pMenuMapTexList = NULL;
static unsigned char s_menu_map_name[256] = "";
static int s_menu_map_text_id = 0;

/* derived name */
static float Menu_GetTexEdge(float *r, float *t, int a, int b)
{
    return r[b] - (r[b] - r[a]) * (t[b] / (t[b] - t[a]));
}














































enum _MENU_RELOAD_MAP_TYPE_EN Menu_GetMapTexSorL(void)
{
    return s_MapTex_SorL;
}






int Menu_CheckVisitMap(int tex_id)
{
    int ret = 0;

    switch (tex_id)
    {
    case 0: ret = ItemMng_GetItemNum_Direct(12031); break;
    case 200: ret = ItemMng_GetItemNum_Direct(12033); break;
    case 500: ret = ItemMng_GetItemNum_Direct(12032); break;
    case 501: ret = ItemMng_GetItemNum_Direct(12032); break;
    case 700: ret = ItemMng_GetItemNum_Direct(12034); break;
    case 800: ret = ItemMng_GetItemNum_Direct(12035);
        break;
    }
    if (ret > 0) ret = 1;



    return ret;
}

/* Derived name: the image has no copy of this function. */
static int Menu_GetTexIndex(int tex_id)
{
    int i;

    for (i = 0; i < MENU_MAP_TEX_NUM; i++)
    {
        if (tex_id == s_tex_id_table[i].tex_id)
            return i;
    }
    return -1;
}
void Menu_GetTexCenter(int tex_id, float *center)
{
    int index = Menu_GetTexIndex(tex_id); /* derived name */






















    sceVu0FVECTOR real_pos = {s_tex_id_table[index].ld_pos[0], s_tex_id_table[index].ru_pos[1], s_tex_id_table[index].ru_pos[0], s_tex_id_table[index].ld_pos[1]};
    sceVu0FVECTOR tex_pos = {s_tex_id_table[index].ld_tex[0], s_tex_id_table[index].ru_tex[1],
                             s_tex_id_table[index].ru_tex[0], s_tex_id_table[index].ld_tex[1]};

    if (tex_pos[2] - tex_pos[0] != 0.0f) {
        if (tex_pos[1] - tex_pos[3] != 0.0f)
        {

            float left = Menu_GetTexEdge(real_pos, tex_pos, 0, 2); float right = real_pos[0] + (real_pos[2] - real_pos[0]) * ((1024.0f - tex_pos[0]) / (tex_pos[2] - tex_pos[0]));
            float down = Menu_GetTexEdge(real_pos, tex_pos, 3, 1);
            float up = real_pos[3] + (real_pos[1] - real_pos[3]) *
                                         ((1024.0f - tex_pos[3]) / (tex_pos[1] - tex_pos[3]));


            center[0] = left + (right - left) / 2.0f;
            center[1] = down + (up - down) / 2.0f;
            center[2] = right - left;
            center[3] = up - down;
        }

    } }
int Menu_GetTexId_now(void) { return s_menu_map_now_tex_id; }

struct _MM_TEX_INFO_ST *Menu_GetTexInfo(int tex_id)
{
    int i;




    for (i = 0; i < MENU_MAP_TEX_NUM; i++)
    { if (tex_id == s_tex_id_table[i].tex_id) return &s_tex_id_table[i]; }


    return 0;
}

/* Derived name: the image has no copy of this function. */
static int Menu_GetNextTexId(int tex_id, enum _MENU_RELOAD_MAP_CHANGE_TYPE_EN cng_type)
{
    int index = Menu_GetTexIndex(tex_id);

    if (index == -1)
        return 0;
    if (s_tex_id_table[index].tex_id == -1)
        return -1;
    switch (cng_type)
    {
    case MENU_RELOAD_MAP_CHANGE_TYPE_NOW:
        return tex_id;
    case MENU_RELOAD_MAP_CHANGE_TYPE_UP:
    case MENU_RELOAD_MAP_CHANGE_TYPE_DOWN:
    case MENU_RELOAD_MAP_CHANGE_TYPE_LEFT:
    case MENU_RELOAD_MAP_CHANGE_TYPE_RIGHT:
    case MENU_RELOAD_MAP_CHANGE_TYPE_L:
    case MENU_RELOAD_MAP_CHANGE_TYPE_UG:
        tex_id = s_tex_id_table[index].udlr_tex_id[cng_type - 1];
        break;
    }
    return tex_id;
}









int Menu_GetNowMapTexId(int map_id)
{
    int tex_id = 0;
    if (0 <= map_id) tex_id = 0;
    if (20 <= map_id) tex_id = 200;
    if (30 <= map_id) tex_id = 0;
    if (40 <= map_id) tex_id = 500;
    if (70 <= map_id) tex_id = 700;
    if (80 <= map_id) tex_id = 800;
    if (map_id == 41) tex_id = 0;
    return tex_id;
}










































struct _MENU_MAP_DATA_ST *Menu_GetMapData(void)
{ return &s_MapData; }
void Menu_MapTexFree(void)
{
    int i;









    for (i = 0; i < MENU_MAP_TEX_NUM; i++)
    {
        FreeTexList(s_tex_id_table[i].pTexList);
        MemFree(s_tex_id_table[i].pTexList);
        s_tex_id_table[i].pTexList = 0;
        s_tex_id_table[i].pTexMng = 0;
    }
    Menu_ReLoadFile_MapIconData(0);


}


static int Menu_ReLoadSetTex(enum _MENU_RELOAD_MAP_TYPE_EN type,
                             enum _MENU_RELOAD_MAP_CHANGE_TYPE_EN cng_type)
{



    int next_tex_id = Menu_GetNextTexId(Menu_GetTexId_now(), cng_type);
    if (next_tex_id < 0)
    {

        return 0;
    }












    s_MapTex_SorL = type;
    FlushCache(0);
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100));


    Menu_MapTexFree();

    if (type == MENU_RELOAD_MAP_TYPE__FREE) return 1;

    if (!Menu_CheckVisitMap(next_tex_id))
    {
        s_MapTex_SorL = MENU_RELOAD_MAP_TYPE__LMAP;
        if (cng_type != MENU_RELOAD_MAP_CHANGE_TYPE_UG)
        { s_menu_map_now_tex_id = next_tex_id; }




        ReadTexList("menu/tex/map/map_nashi.tex", &Menu_GetTexInfo(s_menu_map_now_tex_id)->pTexList, FILETYPE_TEX_LIST, 0);
        while (FileCheckAsyncBusy() == 1) FileBackReadControl();
        Menu_GetTexInfo(s_menu_map_now_tex_id)->pTexMng =
            GetTexMngByBaseName(Menu_GetTexInfo(s_menu_map_now_tex_id)->pTexList, "map_nashi.t32");
    }

    else
    {
#ifdef VERSION_PAL
        char FileName[64];

        if (next_tex_id != 501)
        {
            switch (GameSt.TextLanguage)
            {
            case TEXT_FRENCH:
                sprintf(FileName, "menu/tex/map/map%02d_%02d_F.tex", next_tex_id / 10, next_tex_id % 10);
                break;
            case TEXT_GERMAN:
                sprintf(FileName, "menu/tex/map/map%02d_%02d_G.tex", next_tex_id / 10, next_tex_id % 10);
                break;
            default:
                sprintf(FileName, "menu/tex/map/map%02d_%02d.tex", next_tex_id / 10, next_tex_id % 10);
                break;
            }
        }
        else
        {
            sprintf(FileName, "menu/tex/map/map50_01.tex");
        }
        ReadTexList(FileName, &Menu_GetTexInfo(next_tex_id)->pTexList, FILETYPE_TEX_LIST, 0);
#else
        ReadTexList((char *)Menu_GetTexInfo(next_tex_id)->aTexListName, &Menu_GetTexInfo(next_tex_id)->pTexList, FILETYPE_TEX_LIST, 0);
#endif
        while (FileCheckAsyncBusy() == 1) FileBackReadControl();
        Menu_GetTexInfo(next_tex_id)->pTexMng =
            GetTexMngByBaseName(Menu_GetTexInfo(next_tex_id)->pTexList,
                                (char *)Menu_GetTexInfo(next_tex_id)->aTexFileName);
        s_menu_map_now_tex_id = next_tex_id;

        Menu_ReLoadFile_MapIconData(1);
    }

    return 1;

}






void MI_Get_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_MapTex(union _VARIABLE_UN *pVariable, int id)
{

    switch (id)
    {
    case MENU_RELOAD_MAP_CHANGE_TYPE_NOW:
        break;


    case MENU_RELOAD_MAP_CHANGE_TYPE_UP:
    case MENU_RELOAD_MAP_CHANGE_TYPE_DOWN:
    case MENU_RELOAD_MAP_CHANGE_TYPE_LEFT:
    case MENU_RELOAD_MAP_CHANGE_TYPE_RIGHT:
        if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP)
        {
            if (Menu_ReLoadSetTex(s_MapTex_SorL, id) == 1)
            {
                Menu_SetMmCamPos(s_menu_map_now_tex_id, s_menu_map_now_tex_id, 0);


                Menu_SND_Play2D(20, 100, 600);
            }
        }
        break;
    }
}
void MI_Gene2_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Evrfrm_MapTex(union _VARIABLE_UN *pVariable, int id)
{


    switch (id)
    {
    case 0:
    {
        TEX_MNG *pTexMng;
        PADDATA *lpPad = lpPadData[GameSt.padport];
        if (KnMenuMng_CheckCtrlPlayWait(KUON_MENU__MAP_MENU, 0) && !Menu_TD_IsPlay())
        {
            if (lpPad->edge.bit.Rup)
            {
                if (!Menu_CheckMapMove())
                {
                    int cursol_pos_on = 0;
                    int old_maptex_sorl = s_MapTex_SorL;


                    if (s_menu_map_now_tex_id == 501)
                        Menu_ReLoadSetTex(MENU_RELOAD_MAP_TYPE__LMAP, MENU_RELOAD_MAP_CHANGE_TYPE_L);
                    else
                        Menu_ReLoadSetTex(s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__SMAP ? MENU_RELOAD_MAP_TYPE__LMAP : MENU_RELOAD_MAP_TYPE__SMAP, MENU_RELOAD_MAP_CHANGE_TYPE_L);
                    if (old_maptex_sorl != s_MapTex_SorL)
                        Menu_SND_Play2D(21, 100, 600);
                    else
                        Menu_SND_Play2D(22, 100, 600);
                    if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__SMAP)
                        if (Menu_GetNowMapTexId(GameSt.sceneNo) == Menu_GetTexId_now()) cursol_pos_on = 2;

                    Menu_SetMmCamPos(s_menu_map_now_tex_id, s_menu_map_now_tex_id, cursol_pos_on);
                }

            }
            else if (lpPad->edge.bit.Rright)
            {
                if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__SMAP)
                {
                    if (Menu_GetNowMapTexId(GameSt.sceneNo) == Menu_GetTexId_now())
                    { Menu_SetMmCamPos(-1, s_menu_map_now_tex_id, 1); }
                    else {
                        Menu_SetMmCamPos(-1, s_menu_map_now_tex_id, 0); }
                }
                else if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP)
                {
                    s_menu_map_now_tex_id = Menu_GetNowMapTexId(GameSt.sceneNo);
                    Menu_SetMmCamPos(s_menu_map_now_tex_id, s_menu_map_now_tex_id, 0);
                    Menu_ReLoadSetTex(MENU_RELOAD_MAP_TYPE__LMAP, MENU_RELOAD_MAP_CHANGE_TYPE_NOW);
                }
            }
            else if (lpPad->edge.bit.Rleft)
            {
                if (!Menu_CheckMapMove())
                {
                    int old_tex_id = Menu_GetTexId_now(); /* derived name */
                    int cursol_pos_on = 0;



                    Menu_ReLoadSetTex(MENU_RELOAD_MAP_TYPE__LMAP, MENU_RELOAD_MAP_CHANGE_TYPE_UG);

                    if (old_tex_id != s_menu_map_now_tex_id && s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP)
                    {
                        if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__SMAP)
                            if (Menu_GetNowMapTexId(GameSt.sceneNo) == Menu_GetTexId_now()) cursol_pos_on = 2;
                        Menu_SND_Play2D(21, 100, 600);
                        Menu_SetMmCamPos(s_menu_map_now_tex_id, s_menu_map_now_tex_id,
                                         cursol_pos_on);
                    }
                }
            }
        }

        pTexMng = Menu_GetTexInfo(s_menu_map_now_tex_id)->pTexMng;
        if (!Menu_CheckVisitMap(s_menu_map_now_tex_id) || !pTexMng)
        {

            pVariable->_s32 = 0;
        }
        else {
            pVariable->_s32 = pTexMng->id;
        }
        break; }
    case 1:
    case 2:
    case 3:
    case 4:
        pVariable->_s32 = 0;

        if (!Menu_CheckMapMove()) {
            if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP) {
                if (Menu_GetNextTexId(Menu_GetTexId_now(), id) >= 0) {
                    pVariable->_s32 = id; } } }
        break;
    case 5:
    {
        int index = Menu_GetTexIndex(s_menu_map_now_tex_id); /* derived name */
        MsgStrCpy((unsigned short *)s_menu_map_name, (const unsigned short *)"");
        if (index != -1) {
            if (s_tex_id_table[index].tex_id != -1 && Menu_CheckVisitMap(s_menu_map_now_tex_id))
            {


                unsigned char *pTmpStr = (unsigned char *)KnMsgMng_GetMsgStr(s_tex_id_table[index].name_msg_id);
                if (pTmpStr) MsgStrCpy((unsigned short *)s_menu_map_name, (unsigned short *)pTmpStr); }
        }

        pVariable->_p8 = s_menu_map_name;
        break;
    }
    case 6:
    case 7:
        pVariable->_s32 = s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP ? 6 : 7;


        break;
    }
}
void MI_Init_MapTex(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_MapTex(union _VARIABLE_UN *pVariable, int id)
{
    pVariable->_s32 = 0;

    switch (id)
    {
    case 1:

        ((struct _menu_item_wati_flag_tag *)pVariable)->item_up &= 1;
        if (!Menu_CheckMapMove()) {
            if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP) {
                if (Menu_GetNextTexId(Menu_GetTexId_now(), id) >= 0) {
                    ((struct _menu_item_wati_flag_tag *)pVariable)->item_up &= 1; } } }
        break;
    case 2:

        ((struct _menu_item_wati_flag_tag *)pVariable)->item_down &= 1;
        if (!Menu_CheckMapMove()) {
            if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP) {
                if (Menu_GetNextTexId(Menu_GetTexId_now(), id) >= 0) {
                    ((struct _menu_item_wati_flag_tag *)pVariable)->item_down &= 1; } } }
        break;
    case 3:

        ((struct _menu_item_wati_flag_tag *)pVariable)->item_left &= 1;
        if (!Menu_CheckMapMove()) {
            if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP) {
                if (Menu_GetNextTexId(Menu_GetTexId_now(), id) >= 0) {
                    ((struct _menu_item_wati_flag_tag *)pVariable)->item_left &= 1; } } }
        break;
    case 4:

        ((struct _menu_item_wati_flag_tag *)pVariable)->item_right &= 1;
        if (!Menu_CheckMapMove()) {
            if (s_MapTex_SorL == MENU_RELOAD_MAP_TYPE__LMAP) {
                if (Menu_GetNextTexId(Menu_GetTexId_now(), id) >= 0) {
                    ((struct _menu_item_wati_flag_tag *)pVariable)->item_right &= 1; } } }
        break;
    case 9:

        if (Menu_IsDialogUse())
        {
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_decide &= 1;
            ((struct _menu_item_wati_flag_tag *)pVariable)->ctrl_cancel &= 1;
        }

        break;
    }

}

/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static unsigned char s_aTmpMsgDlgStr[512] = "";

/*
 * The link stripped this function: nothing calls it and the image has no code of it. That one stood
 * here is read from the pool of literals: "" is numbered between the jump tables of GetKeyState and
 * those of MI_Check_MapTex, and no function left between them has a string. s_aTmpMsgDlgStr is
 * declared here and nothing left in the image uses it. Its other text is not known.
 */
static void ClearTmpMsgDlgStr(void) /* derived name */
{
    MsgStrCpy((unsigned short *)s_aTmpMsgDlgStr, (const unsigned short *)"");
}
/* The stick moves the cursor once per push.  Derived name. */
#define SET_STICK_UDLR(type)                                                                       \
    if (s_stick_udlr_old != (type) || !s_stick_cursol_on)                                          \
    {                                                                                              \
        s_stick_udlr = (type);                                                                     \
        s_stick_cursol_on = 10;                                                                    \
    }
/* A key counts only while no message is open.  Derived names. */
#define KEY_ON(key)                                                                                \
    if ((key) && !Menu_IsDialogUse() && !Menu_TD_IsPlay())                                         \
    return 1
#define KEY_ON_DIALOG(key)                                                                         \
    if ((key) && !Menu_TD_IsPlay())                                                                \
    return 1
void MI_Get_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_Set_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_Decide_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntUp_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_CntDown_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene1_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_Gene2_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}



void MI_Evrfrm_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_Init_MsgDlg(union _VARIABLE_UN *pVariable, int id) {}
void MI_Check_MsgDlg(union _VARIABLE_UN *pVariable, int id) { pVariable->_s32 = 0; }
struct _MENU_ITEM_FUNC_TABLE_ST g_MapFuncTable[50] = {
    {"Dmy", MI_Get_Dmy, MI_Set_Dmy, MI_Decide_Dmy, MI_CntUp_Dmy, MI_CntDown_Dmy, MI_Gene1_Dmy, MI_Gene2_Dmy, MI_Evrfrm_Dmy, MI_Init_Dmy, MI_Check_Dmy},
    {"M00_C00", MI_Get_Test, MI_Set_Test, MI_Decide_Test, MI_CntUp_Test, MI_CntDown_Test, MI_Gene1_Test, MI_Gene2_Test, MI_Evrfrm_Test, MI_Init_Test, MI_Check_Test},
    {"Dmy1", MI_Get_Dmy, MI_Set_Dmy, MI_Decide_Dmy, MI_CntUp_Dmy, MI_CntDown_Dmy, MI_Gene1_Dmy, MI_Gene2_Dmy, MI_Evrfrm_Dmy, MI_Init_Dmy, MI_Check_Dmy},
    {"GoTtl", MI_Get_GoTtl, MI_Set_GoTtl, MI_Decide_GoTtl, MI_CntUp_GoTtl, MI_CntDown_GoTtl, MI_Gene1_GoTtl, MI_Gene2_GoTtl, MI_Evrfrm_GoTtl, MI_Init_GoTtl, MI_Check_GoTtl},
    {"Setting", MI_Get_Setting, MI_Set_Setting, MI_Decide_Setting, MI_CntUp_Setting, MI_CntDown_Setting, MI_Gene1_Setting, MI_Gene2_Setting, MI_Evrfrm_Setting, MI_Init_Setting, MI_Check_Setting},
    {"Arrow", MI_Get_Arrow, MI_Set_Arrow, MI_Decide_Arrow, MI_CntUp_Arrow, MI_CntDown_Arrow, MI_Gene1_Arrow, MI_Gene2_Arrow, MI_Evrfrm_Arrow, MI_Init_Arrow, MI_Check_Arrow},
    {"Ctrler", MI_Get_Ctrler, MI_Set_Ctrler, MI_Decide_Ctrler, MI_CntUp_Ctrler, MI_CntDown_Ctrler, MI_Gene1_Ctrler, MI_Gene2_Ctrler, MI_Evrfrm_Ctrler, MI_Init_Ctrler, MI_Check_Ctrler},
    {"Load", MI_Get_Load, MI_Set_Load, MI_Decide_Load, MI_CntUp_Load, MI_CntDown_Load, MI_Gene1_Load, MI_Gene2_Load, MI_Evrfrm_Load, MI_Init_Load, MI_Check_Load},
    {"Memoca", MI_Get_Memoca, MI_Set_Memoca, MI_Decide_Memoca, MI_CntUp_Memoca, MI_CntDown_Memoca, MI_Gene1_Memoca, MI_Gene2_Memoca, MI_Evrfrm_Memoca, MI_Init_Memoca, MI_Check_Memoca},
    {"ItemStr", MI_Get_ItemStr, MI_Set_ItemStr, MI_Decide_ItemStr, MI_CntUp_ItemStr, MI_CntDown_ItemStr, MI_Gene1_ItemStr, MI_Gene2_ItemStr, MI_Evrfrm_ItemStr, MI_Init_ItemStr, MI_Check_ItemStr},
    {"Num", MI_Get_Num, MI_Set_Num, MI_Decide_Num, MI_CntUp_Num, MI_CntDown_Num, MI_Gene1_Num, MI_Gene2_Num, MI_Evrfrm_Num, MI_Init_Num, MI_Check_Num},
    {"Equip", MI_Get_Equip, MI_Set_Equip, MI_Decide_Equip, MI_CntUp_Equip, MI_CntDown_Equip,
     MI_Gene1_Equip, MI_Gene2_Equip, MI_Evrfrm_Equip, MI_Init_Equip, MI_Check_Equip},
    {"ItemScrl", MI_Get_ItemScrl, MI_Set_ItemScrl, MI_Decide_ItemScrl, MI_CntUp_ItemScrl,
     MI_CntDown_ItemScrl, MI_Gene1_ItemScrl, MI_Gene2_ItemScrl, MI_Evrfrm_ItemScrl,
     MI_Init_ItemScrl, MI_Check_ItemScrl},
    {"ChangeTex", MI_Get_CngTex, MI_Set_CngTex, MI_Decide_CngTex, MI_CntUp_CngTex,
     MI_CntDown_CngTex, MI_Gene1_CngTex, MI_Gene2_CngTex, MI_Evrfrm_CngTex, MI_Init_CngTex,
     MI_Check_CngTex},
    {"SlideBar", MI_Get_SldBar, MI_Set_SldBar, MI_Decide_SldBar, MI_CntUp_SldBar, MI_CntDown_SldBar,
     MI_Gene1_SldBar, MI_Gene2_SldBar, MI_Evrfrm_SldBar, MI_Init_SldBar, MI_Check_SldBar},
    {"SL_Scrl", MI_Get_SL_Scrl, MI_Set_SL_Scrl, MI_Decide_SL_Scrl, MI_CntUp_SL_Scrl,
     MI_CntDown_SL_Scrl, MI_Gene1_SL_Scrl, MI_Gene2_SL_Scrl, MI_Evrfrm_SL_Scrl, MI_Init_SL_Scrl,
     MI_Check_SL_Scrl},
    {"KeyType", MI_Get_KeyType, MI_Set_KeyType, MI_Decide_KeyType, MI_CntUp_KeyType,
     MI_CntDown_KeyType, MI_Gene1_KeyType, MI_Gene2_KeyType, MI_Evrfrm_KeyType, MI_Init_KeyType,
     MI_Check_KeyType},
#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    {"LangType", MI_Get_LangType, MI_Set_LangType, MI_Decide_LangType, MI_CntUp_LangType,
     MI_CntDown_LangType, MI_Gene1_LangType, MI_Gene2_LangType, MI_Evrfrm_LangType,
     MI_Init_LangType, MI_Check_LangType},
#endif
    {"Vib", MI_Get_Vib, MI_Set_Vib, MI_Decide_Vib, MI_CntUp_Vib, MI_CntDown_Vib, MI_Gene1_Vib,
     MI_Gene2_Vib, MI_Evrfrm_Vib, MI_Init_Vib, MI_Check_Vib},
    {"Stereo", MI_Get_Stereo, MI_Set_Stereo, MI_Decide_Stereo, MI_CntUp_Stereo, MI_CntDown_Stereo,
     MI_Gene1_Stereo, MI_Gene2_Stereo, MI_Evrfrm_Stereo, MI_Init_Stereo, MI_Check_Stereo},
    {"HelpStr", MI_Get_HelpStr, MI_Set_HelpStr, MI_Decide_HelpStr, MI_CntUp_HelpStr,
     MI_CntDown_HelpStr, MI_Gene1_HelpStr, MI_Gene2_HelpStr, MI_Evrfrm_HelpStr, MI_Init_HelpStr,
     MI_Check_HelpStr},
    {"ChangeStr", MI_Get_CngStr, MI_Set_CngStr, MI_Decide_CngStr, MI_CntUp_CngStr,
     MI_CntDown_CngStr, MI_Gene1_CngStr, MI_Gene2_CngStr, MI_Evrfrm_CngStr, MI_Init_CngStr,
     MI_Check_CngStr},
    {"Stick", MI_Get_Stick, MI_Set_Stick, MI_Decide_Stick, MI_CntUp_Stick, MI_CntDown_Stick,
     MI_Gene1_Stick, MI_Gene2_Stick, MI_Evrfrm_Stick, MI_Init_Stick, MI_Check_Stick},
    {"MapTex", MI_Get_MapTex, MI_Set_MapTex, MI_Decide_MapTex, MI_CntUp_MapTex, MI_CntDown_MapTex,
     MI_Gene1_MapTex, MI_Gene2_MapTex, MI_Evrfrm_MapTex, MI_Init_MapTex, MI_Check_MapTex},
    {"MsgDlg", MI_Get_MsgDlg, MI_Set_MsgDlg, MI_Decide_MsgDlg, MI_CntUp_MsgDlg, MI_CntDown_MsgDlg,
     MI_Gene1_MsgDlg, MI_Gene2_MsgDlg, MI_Evrfrm_MsgDlg, MI_Init_MsgDlg, MI_Check_MsgDlg},
    {"Top", MI_Get_Top, MI_Set_Top, MI_Decide_Top, MI_CntUp_Top, MI_CntDown_Top, MI_Gene1_Top,
     MI_Gene2_Top, MI_Evrfrm_Top, MI_Init_Top, MI_Check_Top},
    {"BtnGuide", MI_Get_BtnGuide, MI_Set_BtnGuide, MI_Decide_BtnGuide, MI_CntUp_BtnGuide,
     MI_CntDown_BtnGuide, MI_Gene1_BtnGuide, MI_Gene2_BtnGuide, MI_Evrfrm_BtnGuide,
     MI_Init_BtnGuide, MI_Check_BtnGuide},
    {"test", MI_Get_Test, MI_Set_Test, MI_Decide_Test, MI_CntUp_Test, MI_CntDown_Test,
     MI_Gene1_Test, MI_Gene2_Test, MI_Evrfrm_Test, MI_Init_Test, MI_Check_Test},
};
/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug lists
 * MI_Set_Dmy and MI_Get_Dmy as variables, between lpPadData and s_MapData: a function that stood
 * between Menu_GetMapData and Menu_CallMenu named both, and only g_MapFuncTable does in what is
 * left. What it did with them is not known.
 */ int IsDmyFunc(int id) /* derived name */
{
    return g_MapFuncTable[id].GetDataFunc == MI_Get_Dmy && g_MapFuncTable[id].SetDataFunc == MI_Set_Dmy;
}
int GetMenuFuncId(unsigned char *pItemName) {
    int i;
    for (i = 0; i < 50; i++)
    {
        if (strcmp((char *)g_MapFuncTable[i].item_name, (char *)pItemName) == 0) return i;
    }

    return 0;
}
static int s_stick_cursol_on = 0;
static int s_stick_udlr = 0;
static int s_stick_udlr_old = 0;



int GetKeyState(enum _MENU__KEY_TYPE_EN key_type)
{

    PADDATA *lpPad = lpPadData[GameSt.padport];

    if (lpPad->l3v < 64 || lpPad->l3v > 192 || lpPad->l3h < 64 || lpPad->l3h > 192) {
        int v;
        int h;
        v = (int)lpPad->l3v - 128;
        h = lpPad->l3h - 128;
        if (abs(v) > abs(h))
        {
            if (v < 0) { SET_STICK_UDLR(MENU_UDLR_TYPE__UP) }
            else { SET_STICK_UDLR(MENU_UDLR_TYPE__DOWN) }
        }
        else
        {
            if (h < 0) { SET_STICK_UDLR(MENU_UDLR_TYPE__LEFT) }
            else { SET_STICK_UDLR(MENU_UDLR_TYPE__RIGHT) }
        }
    }
    else { s_stick_udlr = 0; s_stick_udlr_old = 0; }

    switch (key_type) {
    case MENU__KEY_TYPE__DECIDE:
        KEY_ON(lpPad->edge.bit.Rright); break;
    case MENU__KEY_TYPE__CANCEL: KEY_ON(lpPad->edge.bit.Rdown); break;
    case MENU__KEY_TYPE__UP: KEY_ON(lpPad->repeat.bit.Lup); break;
    case MENU__KEY_TYPE__DOWN: KEY_ON(lpPad->repeat.bit.Ldown); break;
    case MENU__KEY_TYPE__LEFT: KEY_ON(lpPad->repeat.bit.Lleft); break;
    case MENU__KEY_TYPE__RIGHT: KEY_ON(lpPad->repeat.bit.Lright); break;
    case MENU__KEY_TYPE__OPTION: KEY_ON(lpPad->edge.bit.Rup);
        break;

    case MENU__KEY_TYPE__CALL_MAIN_MENU:
        KEY_ON(lpPad->edge.bit.select);
        break;
    case MENU__KEY_TYPE__CALL_END_SAVE_MENU: KEY_ON(lpPad->edge.bit.Lup && lpPad->button.bit.start); break;
    case MENU__KEY_TYPE__CALL_SAVE_MENU: KEY_ON(lpPad->edge.bit.Rup && lpPad->button.bit.start);
        break;
    case MENU__KEY_TYPE__CALL_MAP_MENU: KEY_ON(lpPad->edge.bit.L1); break;
    case MENU__KEY_TYPE__CALL_ITEM_MENU: KEY_ON(lpPad->edge.bit.Ldown && lpPad->button.bit.start); break;
    case MENU__KEY_TYPE__CALL_SET_MENU: KEY_ON(lpPad->edge.bit.Lleft && lpPad->button.bit.start); break;
    case MENU__KEY_TYPE__DIALOG_OK: KEY_ON_DIALOG(lpPad->edge.bit.Rright); break;
    case MENU__KEY_TYPE__DIALOG_CANCEL: KEY_ON_DIALOG(lpPad->edge.bit.Rdown);
        break; }

    return 0;
}


int Menu_CallMenu(unsigned char *pMenuMng, int menu_id, unsigned int vari)
{
    return KnMenuMng_CallMenu(menu_id, pMenuMng, vari);
}
static int s_ctrl_func_menu_id = -1;
static int s_ctrl_func_ctrl_id = -1;

void SetCtrlFuncMenuId(int menu_id)
{
    s_ctrl_func_menu_id = menu_id;
}
void SetCtrlFuncCtrlId(int ctrl_id) { s_ctrl_func_ctrl_id = ctrl_id; }
int Memu_CtrlFunc(union _VARIABLE_UN *pVariable, int _state_id)
{

    enum _MENU_CTRL_STATE_EN state_id = _state_id;

    Menu_SetModelState(s_ctrl_func_menu_id, s_ctrl_func_ctrl_id, state_id, pVariable);

    if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START_INIT)
    {
        Menu_SetNoSndOff(1);
    }
    if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START_TERMINATE)
    {
        Menu_SetNoSndOff(0);
    }
    switch (s_ctrl_func_menu_id)
    {
    case KUON_MENU__TEST_MENU:
        break;
    case KUON_MENU__TITLE_MENU:
        break;
    case KUON_MENU__START_MENU:
        break;
















    case KUON_MENU__ITEM_MENU:
        switch (s_ctrl_func_ctrl_id)
        {
        case 0:

            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_ITEM, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_ITEM);
            }
            break;
        case 1:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_DOC, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_DOC);
                book_doc_page = 0;
            }
            break;
        }

        break;
    case KUON_MENU__MAIN_MENU:
        switch (s_ctrl_func_ctrl_id)
        {
        case 0:

            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_TOP, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_TOP);
                book_offset = 0;

                Menu_SettingStore();
            }
            break;


        case 1:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_EQUIP, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_EQUIP);
                equip_offset = 0;

                if (!CheckEventFlag(904))
                {
                    Menu_TD_CallOrder(120108, 904, 0);
                }
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                ChangeMyEquipSound();
            }
            break;


        case 2:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_ITEM, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_ITEM);
                item_offset = 0;

                if (!CheckEventFlag(905))
                {
                    Menu_TD_CallOrder(120084, 905, 0);
                }
            }
            break;



        case 3:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_BOOK, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_BOOK);

                if (!CheckEventFlag(906))
                {
                    Menu_TD_CallOrder(120087, 906, 0);
                }
            }
            break;


        case 6:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_END, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_END);

                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
                s_go_ttl_state = MENU_GOTO_TITLE_STATE__WAIT;
                Menu_ClearMemocaMng();
            }
            break;


        case 7:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_DOC, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_DOC);
                book_doc_page = 0;
            }
            break;
        }












        break;

    case KUON_MENU__MAP_MENU:
        switch (s_ctrl_func_ctrl_id)
        {

        case 0:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                s_MapTex_SorL = MENU_RELOAD_MAP_TYPE__SMAP;

                s_menu_map_now_tex_id = Menu_GetNowMapTexId(GameSt.sceneNo);
                Menu_SetMmCamPos(s_menu_map_now_tex_id, s_menu_map_now_tex_id, 2);



                Menu_ReLoadSetTex(MENU_RELOAD_MAP_TYPE__SMAP, MENU_RELOAD_MAP_CHANGE_TYPE_NOW);

                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_MAP, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_MAP);
                Menu_ReLoadFile_MapIconData(1);

                if (!CheckEventFlag(907))
                {
                    Menu_TD_CallOrder(120090, 907, 0);
                }
            }






            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                Menu_ReLoadSetTex(MENU_RELOAD_MAP_TYPE__FREE, MENU_RELOAD_MAP_CHANGE_TYPE_NOW);
                Menu_ReLoadFile_MapIconData(0);
            }
            break;
        }

        break;

    case KUON_MENU__LOAD_MENU:
        switch (s_ctrl_func_ctrl_id)
        {
        case 0:

            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_END, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_END);
                {
                    int slot = s_load_slot; /* derived name */

                    int next_id = 21;
                    if (slot == 0) next_id = 21;
                    if (slot == 1) next_id = 22;
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__LOAD_MENU, 0, next_id);
                }
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
                menu_load_ok = 0;
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT; }
            break;
        case 1:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_END, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_END);
                {
                    int next_id;
                    int memoca_offset = s_load_offset;

                    if (s_load_slot != MemocaMng.checking_port) memoca_offset = 0;
                    memoca_index_offset = memoca_offset;
                    if (memoca_offset > 4) memoca_index_offset = 4;
                    next_id = memoca_offset + 51 - memoca_index_offset;
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__LOAD_MENU, 1, next_id);
                }
                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                memoca_index_offset = 0;
            }
            break;
        }
        break;

    case KUON_MENU__SAVE_MENU:
        switch (s_ctrl_func_ctrl_id)
        {
        case 0:

            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_END, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_END);
                {
                    int slot = s_load_slot; /* derived name */

                    int next_id = 21;
                    if (slot == 0) next_id = 21;
                    if (slot == 1) next_id = 22;
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__SAVE_MENU, 0, next_id);
                }
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
            }
            break;
        case 1:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_END, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_END);
                {
                    int next_id;
                    int memoca_offset = s_load_offset;

                    if (s_load_slot != MemocaMng.checking_port) memoca_offset = 0;
                    memoca_index_offset = memoca_offset;
                    if (memoca_offset > 4) memoca_index_offset = 4;
                    next_id = memoca_offset + 51 - memoca_index_offset;
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__SAVE_MENU, 1, next_id);
                }
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
                s_memoca_decide_state = MENU_MEMOCA_DECIDE_STATE__NOTHING;
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                memoca_index_offset = 0;
            }
            break;
        }
        break;

    case KUON_MENU__END_SAVE_MENU:
        switch (s_ctrl_func_ctrl_id)
        {

        case 0:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_END, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_END);
                {
                    int slot = s_load_slot; /* derived name */

                    int next_id = 21;
                    if (slot == 0) next_id = 21;
                    if (slot == 1) next_id = 22;
                    KnMenuMng_SetForceChangeCursorId(KUON_MENU__END_SAVE_MENU, 0, next_id);
                }
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {
                s_memoca_real_time_check_state = MENU_MEMOCA_REAL_TIME_CHECK_STATE_INIT;
            }
            break;
        }
        break;

    case KUON_MENU__SET_MENU:
        switch (s_ctrl_func_ctrl_id)
        {
        case 0:

            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_SET, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_SET);
#if defined(VERSION_JPN) || defined(VERSION_KOR)
            }
#else
            }
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE)
            {


                if (Menu_GetLastReloadType() != KUON_MENU_RELOAD_FLAG_TITLE)
                {
                    ChangeLanguageSound();
                    while (FileCheckAsyncBusy() == 1) FileBackReadControl();
                    RestartMapSe();
                }
            }
#endif
            break;

        case 1:
            if (state_id == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT)
            {
                KnMenuModelMng_ReMakeMdl(0);
                KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_MM_SET, 1);

                KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_MM_SET);
                KnMenuModelMng_ResetCtrlerAnim(); }
            break;
        }
        break;
    }
    return 1;
}

static unsigned char *s_MenuFileList[40] = {
#include "menu_util/s_MenuFileList.inc"
};
static unsigned char s_FileType[40] = {
    0x83, 0x83, 0x83, 0x83, 0x83, 0x83, 0x83, 0x83, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03,
};
static unsigned char *s_MenuFileBuf[40] = {0};
static unsigned char *s_MenuFileBndBuf = NULL;
static enum _KUON_MENU__RELOAD_FLAG_EN s_last_reload_type = KUON_MENU_RELOAD_FLAG_TITLE;


















































































































int MenuReadFile(unsigned char **pOutputData, char *pFileName)
{
    int i;
    MEM_FREE(*pOutputData);
    for (i = 0; i < 40; i++)
    {
        if (strcmp(pFileName, (char *)s_MenuFileList[i]) == 0)
        {
            *pOutputData = s_MenuFileBuf[i];
            if (*pOutputData == NULL)
            {
                break;
            }

            s_MenuFileBuf[i] = NULL;
            return 1;
        }
    }

    return 0;
}

int Menu_FileReadCallBack(enum _KUON_MENU__RELOAD_FLAG_EN _type)
{
    int load_type = 0;
    if (_type == KUON_MENU_RELOAD_FLAG_TITLE) load_type = 1;
    if (_type == KUON_MENU_RELOAD_FLAG_GAME) load_type = 2;
    switch (_type)
    {
    case KUON_MENU_RELOAD_FLAG_TITLE:
    case KUON_MENU_RELOAD_FLAG_GAME:
    {
        int i;

        for (i = 0; i < 40; i++)
        {


            if (s_FileType[i] & 0x80) { FreeTexList(s_MenuFileBuf[i]); }

            if (s_MenuFileBuf[i])
            {
                s_MenuFileBuf[i] = NULL;
            }

            if (s_FileType[i] & load_type)
            {
                if (s_FileType[i] & 0x80)
                {


                    s_MenuFileBuf[i] = (unsigned char *)GetBindOffsetByName((BINDHEAD *)s_MenuFileBndBuf, (char *)s_MenuFileList[i]);
                    RemapMdlLink(s_MenuFileBuf[i]);
                    SetTexList(s_MenuFileBuf[i], 1);
                }
                else if (!(s_FileType[i] & 0x80))
                {

                    s_MenuFileBuf[i] = (unsigned char *)GetBindOffsetByName(
                        (BINDHEAD *)s_MenuFileBndBuf, (char *)s_MenuFileList[i]);
                }
            }

        }
        break;
    }
    }
    return 1;
}
enum _KUON_MENU__RELOAD_FLAG_EN Menu_GetLastReloadType(void)
{
    return s_last_reload_type; }
int MenuReLoadFile(enum _KUON_MENU__RELOAD_FLAG_EN _type)
{




    s_last_reload_type = _type;
    MEM_FREE(s_MenuFileBndBuf);
    switch (_type)
    {
    case KUON_MENU_RELOAD_FLAG_TITLE:

#ifdef VERSION_PAL
    {
        char FileName[32];

        switch (GameSt.TextLanguage)
        {
        case TEXT_FRENCH:
            strcpy(FileName, "menu\\m_title_F.bnd");
            break;
        case TEXT_GERMAN:
            strcpy(FileName, "menu\\m_title_G.bnd");
            break;
        default:
            strcpy(FileName, "menu\\m_title.bnd");
            break;
        }
        FileRead(FileName, -1, &s_MenuFileBndBuf, 0, -1, FILETYPE_MENU_BND, 0);
    }
#else
        FileRead("menu\\m_title.bnd", -1, &s_MenuFileBndBuf, 0, -1, FILETYPE_MENU_BND, 0);
#endif

        break;
    case KUON_MENU_RELOAD_FLAG_GAME:

#ifdef VERSION_PAL
    {
        char FileName[32];

        switch (GameSt.TextLanguage)
        {
        case TEXT_FRENCH:
            strcpy(FileName, "menu\\m_game_F.bnd");
            break;
        case TEXT_GERMAN:
            strcpy(FileName, "menu\\m_game_G.bnd");
            break;
        default:
            strcpy(FileName, "menu\\m_game.bnd");
            break;
        }
        FileRead(FileName, -1, &s_MenuFileBndBuf, 0, -1, FILETYPE_MENU_BND, 0);
    }
#else
        FileRead("menu\\m_game.bnd", -1, &s_MenuFileBndBuf, 0, -1, FILETYPE_MENU_BND, 0);
#endif

        break;



































    case KUON_MENU_RELOAD_FLAG_NONE: {
        int i;
        for (i = 0; i < 40; i++)
        {

            if (s_FileType[i] & 0x80) { FreeTexList(s_MenuFileBuf[i]); }

            s_MenuFileBuf[i] = NULL;

        }
        break; }
    }
    return 1;
}

static unsigned char s_aDialogMsg[256] = "";
static unsigned char s_aDialogResult[4] = {0};
static int s_now_dialog_id = 0;
static int s_dialog_state = 0;
static int s_DialogUseCounter = 0;
static int s_no_pad_check = 0;
#if defined(VERSION_USA) || defined(VERSION_PAL)
static int s_nokoribi = 0;
static int s_key_swap = 0; /* derived name */
#endif











void Menu_DialogUpdate(void)
{

    if (s_DialogUseCounter > 1) s_DialogUseCounter--;

    if (s_DialogUseCounter == 1) {
        if (!s_no_pad_check)
        {
#if defined(VERSION_USA) || defined(VERSION_PAL)
            int ok = GetKeyState(MENU__KEY_TYPE__DIALOG_OK);         /* derived name */
            int cancel = GetKeyState(MENU__KEY_TYPE__DIALOG_CANCEL); /* derived name */
#endif

#if defined(VERSION_USA) || defined(VERSION_PAL)
            if (s_key_swap)
            {
                int tmp = ok; /* derived name */
                ok = cancel;
                cancel = tmp;
            }
            if (ok)
#else
            if (GetKeyState(MENU__KEY_TYPE__DIALOG_OK))
#endif
            {
                s_dialog_state = 1;
                s_DialogUseCounter = 0;
                s_aDialogResult[s_now_dialog_id] = 1;
                Menu_SND_Play2D(17, 100, 0);
            }
#if defined(VERSION_USA) || defined(VERSION_PAL)
            else if (cancel)
#else
            else if (GetKeyState(MENU__KEY_TYPE__DIALOG_CANCEL))
#endif
            {
                s_dialog_state = 1;
                s_DialogUseCounter = 0;
                s_aDialogResult[s_now_dialog_id] = 2;
                Menu_SND_Play2D(19, 100, 0); }
        }
    }
}

#if !defined(VERSION_USA) && !defined(VERSION_PAL)
static int s_nokoribi = 0;
#endif

int Menu_GetDialogResult(enum _MENU_DIALOG_RESULT_ID id)
{
    return s_aDialogResult[id];
}
void Menu_ResetDialog(enum _MENU_DIALOG_RESULT_ID id) /* derived name */
{
    s_now_dialog_id = id;
    s_DialogUseCounter = 0;
}
int Menu_IsDialogUse(void) /* derived name */
{
    return s_DialogUseCounter;
}
void Menu_DialogDraw(void)
{
    unsigned char alpha = 127.0f * ((10 - s_DialogUseCounter) / 9.0f);

    if (s_nokoribi > 0 || s_DialogUseCounter > 0)
    {
        SPRITE Sp_black;


        sceVu0IVECTOR col = {0, 0, 0, 96};
        SetSprite(&Sp_black, -256, -224, 512, 448, col, 0, 0);
        MakeAndKickSpritePacket(&Sp_black);



        if (!s_DialogUseCounter) {
            if (s_nokoribi > 0)
                s_nokoribi--; }
    }
    if (s_DialogUseCounter > 0)
    {
        s_nokoribi = 2;
        FontDrawBegin(0);

        FsFontSetScale(0.6666667f, 0.8333333f);





        {
            float tex_data[4] = {0.0f, 0.0f, 0.859375f, 0.8515625f};
            SPRITE Sprite;
            sceVu0IVECTOR col = {127, 127, 127, alpha};

            TEX_MNG *pTexMng = GetTexMngByName(NULL, "fe_me_0019.tm2");
            int texW;
            int texH;
            SetSprite(&Sprite, -200, -125, 400, 250, col, pTexMng->id, 0);










            texW = 1 << pTexMng->lpTm2->tex0.TW;
            texH = 1 << pTexMng->lpTm2->tex0.TH;
            Sprite.tex0 = pTexMng->lpTm2->tex0;
            Sprite.tex1 = pTexMng->lpTm2->tex1;

            Sprite.uv[0][0] = (int)(tex_data[0] * texW) << 4;
            Sprite.uv[0][1] = (int)(tex_data[1] * texH) << 4;
            Sprite.uv[1][0] = ((int)(tex_data[0] * texW) + (int)(tex_data[2] * texW)) << 4;
            Sprite.uv[1][1] = (int)(tex_data[1] * texH) << 4;
            Sprite.uv[2][0] = (int)(tex_data[0] * texW) << 4;
            Sprite.uv[2][1] = ((int)(tex_data[1] * texH) + (int)(tex_data[3] * texH)) << 4;
            Sprite.uv[3][0] = ((int)(tex_data[0] * texW) + (int)(tex_data[2] * texW)) << 4;
            Sprite.uv[3][1] = ((int)(tex_data[1] * texH) + (int)(tex_data[3] * texH)) << 4;


            MenuItemMng_MakeAndKickSpritePacket(&Sprite, MENU_ITEM__RENDER_BREND_TYPE__ADD, 1);
        }

        {
            FONT_COLOR color;
#ifdef VERSION_JPN
            struct _FS_FONT_RECT_ST rect; /* derived name */
#else
            sceVu0FVECTOR rect; /* derived name */
#endif







            FsFontSetScale(0.8f, 1.0f);
            color.r = 0; color.g = 0; color.b = 0; color.a = alpha;
            SetFontColor(color);
            FsFontSetAlignment(160);
#ifdef VERSION_JPN
            rect.left = 22.0f;
            rect.top = 26.0f;
            rect.right = 600.0f + rect.left + 2.0f;
            rect.bottom = 400.0f + rect.top + 2.0f;
            FsFontDrawTextInRect(&rect, (unsigned short *)s_aDialogMsg);
#else
            rect[0] = 22.0f;
            rect[1] = 26.0f;
            rect[2] = 624.0f;
            rect[3] = 428.0f;
            FontPrintInRect(rect[0], rect[1], rect[2], rect[3], (char *)s_aDialogMsg);
#endif
            color.r = 127; color.g = 127; color.b = 127; color.a = alpha;
            SetFontColor(color);
#ifdef VERSION_JPN
            rect.left -= 2.0f; rect.top -= 2.0f;
            rect.right -= 2.0f; rect.bottom -= 2.0f;
            FsFontDrawTextInRect(&rect, (unsigned short *)s_aDialogMsg);
#else
            rect[0] -= 2.0f; rect[1] -= 2.0f;
            rect[2] -= 2.0f; rect[3] -= 2.0f;
            FontPrintInRect(rect[0], rect[1], rect[2], rect[3], (char *)s_aDialogMsg);
#endif
            FsFontSetAlignment(256);
        }



        FontDrawEnd();
    }
}
void Menu_SetDialogMsg(enum _MENU_DIALOG_RESULT_ID id, unsigned char *pMsgStr, int arg,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                       enum _MENU_DIALOG_CALL_TYPE_EN type, int key_swap)
#else
                       enum _MENU_DIALOG_CALL_TYPE_EN type)
#endif
{
#if defined(VERSION_USA) || defined(VERSION_PAL)
    Menu_SetDialogMsgStr(id, pMsgStr, arg, type, -1, key_swap);
#else
    Menu_SetDialogMsgStr(id, pMsgStr, arg, type, -1);
#endif
}
/* Derived names: the image has no copy of these functions. */
void Menu_SetDialogMsgStr(enum _MENU_DIALOG_RESULT_ID id, unsigned char *pMsgStr, int arg,
#if defined(VERSION_USA) || defined(VERSION_PAL)
                          enum _MENU_DIALOG_CALL_TYPE_EN type, int iSndId, int key_swap)
#else
                          enum _MENU_DIALOG_CALL_TYPE_EN type, int iSndId)
#endif
{
    unsigned char aTmpStr[1000];
    s_now_dialog_id = id;
    if (!pMsgStr)
    {
        s_DialogUseCounter = 0;
        return;
    }
    if (!s_DialogUseCounter)
    {
        Menu_SND_Play2D(iSndId, 100, 0);
        MsgStrCpy((unsigned short *)aTmpStr, (unsigned short *)pMsgStr);
        FsFontReplaceText(s_aDialogMsg, aTmpStr, arg);
        s_DialogUseCounter = 10;
        s_aDialogResult[id] = 0;
        s_no_pad_check = 0;
#if defined(VERSION_USA) || defined(VERSION_PAL)
        s_key_swap = key_swap;
#endif
        if (type & MENU_DIALOG_CALL__NO_PAD)
            s_no_pad_check = 1;
    }
}
void Menu_UtilUpdate(void)
{
    if (s_stick_cursol_on > 0) s_stick_cursol_on--;
    if (s_stick_udlr) s_stick_udlr_old = s_stick_udlr;

    s_stick_udlr = 0;
}
static int no_snd_counter = 0;
static int no_snd_on = 0;
void Menu_SetNoSndOff(int off)
{
    no_snd_on = off; }
int Menu_GetNoSndOff(void) { return no_snd_on; }
int Menu_SND_Play2D(int iSndId, short sVol, short sPitch)
{
    if (iSndId == -1) return 0;
    if (!no_snd_on)
    {
        if (no_snd_counter > 0) { no_snd_counter--; }
        else {
            return SND_Play2D(iSndId, sVol, sPitch); }
    }
    return 0;
}
static enum _MENU__KEY_TYPE_EN s_menu_break_key_type = MENU__KEY_TTPE__DUMMY;

void Menu_SetMenuBreakKeyType(enum _MENU__KEY_TYPE_EN key_type)
{
    s_menu_break_key_type = key_type;
}
enum _MENU__KEY_TYPE_EN Menu_GetMenuBreakKeyType(void) { return s_menu_break_key_type; }
