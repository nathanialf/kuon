/*
 * KnMenuModel.c
 *
 * The models the menus show: the player, the controller and the rows of the main menu, their light, and the
 * main menu's map with its icons.
 */
#include "KnMenuModel.h"
#include "Anim.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Event.h"
#include "File.h"
#include "Font.h"
#include "FsFont.h"
#include "KnMenuWind.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MathUtil.h"
#include "Memory.h"
#include "MenuCtrl.h"
#include "MenuTD.h"
#include "Model.h"
#include "Pad.h"
#include "PointLight.h"
#include "Script.h"
#include "Sprite.h"
#include "Tex.h"
#include "Vram.h"
#include "menu_util.h"
#include "msg_util.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/math.h"
#include "sce/stdlib.h"
#include "sfx/SfxDraw.h"
#include "util.h"

#define MENU_MODEL_NUM 15   /* derived name */
#define MENU_MODEL_MNG 754  /* derived name: the first model of the menus in MdlMng */
#define MENU_MODEL_DATA 272 /* derived name: the first model of the menus in MdlData */

struct _KMM_DATA_ST {
    int draw_on; /* 0 */
    int dmy[3];  /* 4 */
};

struct _KN_MENU_MODEL_MNG_ST {
    struct _MNG_STATE_ST mng_state;               /* 0 */
    unsigned char **pKnMenuModelFileBuf;          /* 32 */
    struct _KMM_DATA_ST KMM_Data[MENU_MODEL_NUM]; /* 36 */
};

static struct _KN_MENU_MODEL_MNG_ST s_KnMenuModelMng;
static struct _KN_MENU_MODEL_MNG_ST *pKnMenuModelMng = &s_KnMenuModelMng;

static sceVu0FVECTOR MenuModelDefPos[MENU_MODEL_NUM] = {0};

static int MenuModelPosState[MENU_MODEL_NUM] = {0, 3, 9, 8, 7, 6, 5, 4};

static sceVu0FVECTOR MenuModelTargetPosOffset[10] = {
    {0.0f, 0.0f, 0.0f, 0.0f},    {0.0f, 6.0f, 3.0f, 0.0f},     {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, -0.0f, -0.0f, 0.0f},  {0.0f, 0.0f, -512.0f, 0.0f},  {0.0f, 0.0f, -32.0f, 0.0f},
    {0.0f, 0.0f, -128.0f, 0.0f}, {0.0f, -10.0f, -16.0f, 0.0f}, {0.0f, 0.0f, -64.0f, 0.0f},
    {0.0f, 0.0f, -256.0f, 0.0f},
};

void *s_pClothMdlTexList = 0;
void *s_GetItemBG = 0;

static void KnMenuMedelDrawMap(void);















int KnMenuModelMng_Init(void)
{
    int i;
    if (pKnMenuModelMng == 0) { return 0; }








    MngState_Init(&pKnMenuModelMng->mng_state);
    for (i = 0; i < MENU_MODEL_NUM; i++)
    {
        pKnMenuModelMng->KMM_Data[i].draw_on = 0;
    }


    if (pKnMenuModelMng == 0)
    {
        if (pKnMenuModelMng != 0) { pKnMenuModelMng->mng_state.state = 0; }

        return 0;
    }



    pKnMenuModelMng->mng_state.state = 2;

    return 1;

}

static unsigned int s_ctrler_state_counter = 2;
static enum _MENU_SETTING_STICK_DATA_TYPE_EN s_ctrler_state = MSSDT_UP;
static int s_ctrler_state_init_on = 1;














sceVu0FVECTOR s_mm_cam_pos = {0};
sceVu0FVECTOR s_mm_cam_target_pos = {0};

/* derived name: move the point the map's camera goes to, and keep it on the map */
static void AddMmCamTargetPos(float x, float y)
{
    sceVu0FVECTOR center;

    Menu_GetTexCenter(Menu_GetTexId_now(), center);
    s_mm_cam_target_pos[0] += x;
    s_mm_cam_target_pos[1] += y;
    center[3] *= -1.0f;
    if (s_mm_cam_target_pos[0] - center[0] < -center[2] / 2.0f / 2.0f)
    {
        s_mm_cam_target_pos[0] = center[0] - center[2] / 2.0f / 2.0f;
    }
    if (s_mm_cam_target_pos[0] - center[0] > center[2] / 2.0f / 2.0f)
    {
        s_mm_cam_target_pos[0] = center[0] + center[2] / 2.0f / 2.0f;
    }
    if (s_mm_cam_target_pos[1] - center[1] < -center[3] / 2.0f / 2.0f)
    {
        s_mm_cam_target_pos[1] = center[1] - center[3] / 2.0f / 2.0f;
    }
    if (s_mm_cam_target_pos[1] - center[1] > center[3] / 2.0f / 2.0f)
    {
        s_mm_cam_target_pos[1] = center[1] + center[3] / 2.0f / 2.0f;
    }
}

/* derived name: move a row of the main menu towards its place */
#define MOVE_MODEL(id)                                                                             \
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 &&                                         \
        state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START)                                       \
    {                                                                                              \
        for (j = 0; j < 12; j++)                                                                   \
        {                                                                                          \
            MdlMng[MENU_MODEL_MNG + (id)].Pos[0] +=                                                \
                0.1f *                                                                             \
                (MenuModelDefPos[id][0] + MenuModelTargetPosOffset[MenuModelPosState[id]][0] -     \
                 MdlMng[MENU_MODEL_MNG + (id)].Pos[0]);                                            \
            MdlMng[MENU_MODEL_MNG + (id)].Pos[1] +=                                                \
                0.1f *                                                                             \
                (MenuModelDefPos[id][1] + MenuModelTargetPosOffset[MenuModelPosState[id]][1] -     \
                 MdlMng[MENU_MODEL_MNG + (id)].Pos[1]);                                            \
            MdlMng[MENU_MODEL_MNG + (id)].Pos[2] +=                                                \
                0.1f *                                                                             \
                (MenuModelDefPos[id][2] + MenuModelTargetPosOffset[MenuModelPosState[id]][2] -     \
                 MdlMng[MENU_MODEL_MNG + (id)].Pos[2]);                                            \
        }                                                                                          \
    }

void KnMenuModelMng_ResetCtrlerAnim(void)
{
    struct _mdlmng *pMdlMng = &MdlMng[MENU_MODEL_MNG + 14];
    s_ctrler_state_init_on = 1;
    switch (GameSt.KeyConfType)
    {
    case 0:

        s_ctrler_state = MSSDT_DOWN;
        ChangeAnimParam(pMdlMng, 5, 0.0f);
        fsvu0_CopyVectorF(pMdlMng->Pos, MenuModelDefPos[14]);
        fsvu0_CopyVectorF(pMdlMng->Ang, g_ZeroVec);
        CsMngRtaSetMat((unsigned int)pMdlMng, g_UnitMat, RTA_MNG__SET_MAT_TYPE__INIT);
        break;
    case 1:

        s_ctrler_state = MSSDT_UP;
        ChangeAnimParam(pMdlMng, 5, 0.0f);
        fsvu0_CopyVectorF(pMdlMng->Pos, MenuModelDefPos[14]);
        fsvu0_CopyVectorF(pMdlMng->Ang, g_ZeroVec);
        pMdlMng->Ang[1] = PI / 4.6f;
        break;
    }
}
int Menu_CheckMapMove(void)
{
    return 0; }
static int s_MoveMentHelpId = 100384;
int Menu_GetMovementHelpId(void) { return s_MoveMentHelpId; }

void Menu_SetMmCamPos(int pos_tex_id, int target_tex_id, int cursol_pos_on)
{
    if (pos_tex_id >= 0)
    {
        Menu_GetTexCenter(pos_tex_id, s_mm_cam_pos);
    }
    if (target_tex_id >= 0)
    {
        Menu_GetTexCenter(target_tex_id, s_mm_cam_target_pos);
    }
    if (cursol_pos_on > 0)
    {
        sceVu0FVECTOR my_pos;

        fsvu0_CopyVectorF(my_pos, MdlMng[MDLMNG_MY].Pos);
        if (GameSt.sceneNo >= 51 && GameSt.sceneNo < 60)
        {






            my_pos[0] -= -3.0037203f;
            my_pos[1] -= 0.595437f;
            my_pos[2] -= -43.002304f;
        }
        s_mm_cam_target_pos[0] = my_pos[0];
        s_mm_cam_target_pos[1] = my_pos[2];
        AddMmCamTargetPos(0.0f, 0.0f);
        if (cursol_pos_on > 1)
        {
            s_mm_cam_pos[0] = s_mm_cam_target_pos[0];
            s_mm_cam_pos[1] = s_mm_cam_target_pos[1];
        }
    }
}












enum _MENU_SETTING_STICK_DATA_TYPE_EN KnMenuModelMng_GetCtrlerState(void)
{
    return s_ctrler_state;
}


int KnMenuModelMng_Update(void)
{ int i;
    int on_off;
    struct _mdlmng *pMdlMng;
    if (pKnMenuModelMng == 0) { return 0; }

    if (MngState_UpdateExeCheck(&pKnMenuModelMng->mng_state) != 1) { return 0; }









    on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAP_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 6))


    { on_off = 0; } MdlMng[MENU_MODEL_MNG + 1].bErase = on_off;
    on_off = 1; if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 9].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0))
    { on_off = 0; } MdlMng[MENU_MODEL_MNG + 10].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 11].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 12].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 13].bErase = on_off;
    on_off = 1; if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 1)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 14].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 2].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 3].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 4].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 5].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 6].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { on_off = 0; } MdlMng[MENU_MODEL_MNG + 7].bErase = on_off; on_off = 1;
    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAP_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 6) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1) ||
        KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0))

    { on_off = 0; } MdlMng[MENU_MODEL_MNG + 0].bErase = on_off;



    for (i = 0; i < MENU_MODEL_NUM; i++)
    {
        pMdlMng = &MdlMng[MENU_MODEL_MNG + i];
        if (pMdlMng->bUse) {
            if (pMdlMng->bErase != 1)
            {

                switch (i) { case 0:
                    break;
                case 1:
                {
                    if (CheckAnimEndFrame(pMdlMng->lpAnimCtrl)) {
                        ChangeAnimParam(pMdlMng, pMdlMng->IndexAnim, 0.0f); } }
                break;
                case 2: case 3: case 4: case 5: case 6: case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                    break;
                case 14: { static unsigned char old_type;
                    if (GameSt.KeyConfType != old_type)
                    {
                        old_type = GameSt.KeyConfType;
                        KnMenuModelMng_ResetCtrlerAnim();
                    }
                    switch (GameSt.KeyConfType)
                    {
                    case 0:
                    {
                        if (s_ctrler_state_init_on == 1)
                        {
                            s_ctrler_state_counter = 2;
                            s_ctrler_state = MSSDT_DOWN;
                            s_ctrler_state_init_on = 0;
                            ChangeAnimParam(pMdlMng, 5, 0.0f);
                            fsvu0_CopyVectorF(pMdlMng->Pos, MenuModelDefPos[i]);
                            fsvu0_CopyVectorF(pMdlMng->Ang, g_ZeroVec);
                            CsMngRtaSetMat((unsigned int)pMdlMng, g_UnitMat,
                                           RTA_MNG__SET_MAT_TYPE__INIT);
                        }



                        if (CheckAnimEndFrame(pMdlMng->lpAnimCtrl))
                        {
                            if (s_ctrler_state_counter)
                            {
                                ChangeAnimParam(pMdlMng, pMdlMng->IndexAnim, 0.0f);
                                s_ctrler_state_counter--;
                            }
                            else
                            {
                                switch (s_ctrler_state)
                                {
                                case MSSDT_DOWN: { s_ctrler_state = MSSDT_LEFT; ChangeAnimParam(pMdlMng, 5, 0.0f); } break;
                                case MSSDT_LEFT: { s_ctrler_state = MSSDT_RIGHT; ChangeAnimParam(pMdlMng, 5, 0.0f); } break;
                                case MSSDT_RIGHT: { s_ctrler_state = MSSDT_DOWN; ChangeAnimParam(pMdlMng, 5, 0.0f); }
                                break; }
                                fsvu0_CopyVectorF(pMdlMng->Pos, MenuModelDefPos[i]);
                                fsvu0_CopyVectorF(pMdlMng->Ang, g_ZeroVec);
                                s_ctrler_state_counter = 2;
                            }
                        }
                        switch (s_ctrler_state) { case MSSDT_NONE:
                            break;
                        case MSSDT_UP:
                            break;
                        case MSSDT_DOWN: s_MoveMentHelpId = 100384; break;
                        case MSSDT_LEFT: s_MoveMentHelpId = 100385; break;
                        case MSSDT_RIGHT: s_MoveMentHelpId = 100386;
                            break;
                        }

                        switch (s_ctrler_state) { case MSSDT_NONE:
                            break;
                        case MSSDT_UP:
                            MdlMng[MENU_MODEL_MNG + i].Ang[1] = PI; break;
                        case MSSDT_DOWN: break;
                        case MSSDT_LEFT: MdlMng[MENU_MODEL_MNG + i].Ang[1] = PI / 2.0f; break;
                        case MSSDT_RIGHT: MdlMng[MENU_MODEL_MNG + i].Ang[1] = -PI / 2.0f; break; } } break;




                    case 1:
                    {
                        if (s_ctrler_state_init_on == 1)
                        {
                            s_ctrler_state_counter = 2;
                            s_ctrler_state = MSSDT_UP;
                            s_ctrler_state_init_on = 0;
                            ChangeAnimParam(pMdlMng, 5, 0.0f);
                            fsvu0_CopyVectorF(pMdlMng->Pos, MenuModelDefPos[i]);
                            fsvu0_CopyVectorF(pMdlMng->Ang, g_ZeroVec);
                            pMdlMng->Ang[1] = PI / 4.6f;
                            CsMngRtaSetMat((unsigned int)pMdlMng, g_UnitMat,
                                           RTA_MNG__SET_MAT_TYPE__INIT);
                        }



                        if (CheckAnimEndFrame(pMdlMng->lpAnimCtrl))
                        {
                            if (s_ctrler_state_counter)
                            {
                                ChangeAnimParam(pMdlMng, pMdlMng->IndexAnim, 0.0f);
                                s_ctrler_state_counter--;
                            }
                            else
                            {
                                switch (s_ctrler_state)
                                {
                                case MSSDT_UP: { s_ctrler_state = MSSDT_LEFT; ChangeAnimParam(pMdlMng, 5, 0.0f); } break;
                                case MSSDT_LEFT: { s_ctrler_state = MSSDT_RIGHT; ChangeAnimParam(pMdlMng, 5, 0.0f); } break;
                                case MSSDT_RIGHT: { s_ctrler_state = MSSDT_UP; ChangeAnimParam(pMdlMng, 5, 0.0f); }
                                break; }
                                fsvu0_CopyVectorF(pMdlMng->Pos, MenuModelDefPos[i]);
                                fsvu0_CopyVectorF(pMdlMng->Ang, g_ZeroVec);
                                pMdlMng->Ang[1] = PI / 4.6f;
                                s_ctrler_state_counter = 2;
                            }
                        }
                        switch (s_ctrler_state) {
                        case MSSDT_NONE:
                            break;
                        case MSSDT_UP: s_MoveMentHelpId = 100387; break;
                        case MSSDT_DOWN: break;
                        case MSSDT_LEFT: s_MoveMentHelpId = 100388; break;
                        case MSSDT_RIGHT: s_MoveMentHelpId = 100389;
                            break;
                        }

                        switch (s_ctrler_state) { case MSSDT_NONE: break;
                        case MSSDT_UP: break;
                        case MSSDT_DOWN:
                            break;
                        case MSSDT_LEFT:
                            MdlMng[MENU_MODEL_MNG + i].Ang[1] -= 0.01f * PI; break;
                        case MSSDT_RIGHT: MdlMng[MENU_MODEL_MNG + i].Ang[1] += 0.01f * PI;
                            break;
                        }
                    }
                    break;
                    }
                }
















                break;
                }
                MdlMng[MENU_MODEL_MNG + i].Pos[0] += 0.1f * (MenuModelDefPos[i][0] + MenuModelTargetPosOffset[MenuModelPosState[i]][0] - MdlMng[MENU_MODEL_MNG + i].Pos[0]);
                MdlMng[MENU_MODEL_MNG + i].Pos[1] += 0.1f * (MenuModelDefPos[i][1] + MenuModelTargetPosOffset[MenuModelPosState[i]][1] - MdlMng[MENU_MODEL_MNG + i].Pos[1]);
                MdlMng[MENU_MODEL_MNG + i].Pos[2] += 0.1f *
                                                     (MenuModelDefPos[i][2] + MenuModelTargetPosOffset[MenuModelPosState[i]][2] -
                                                      MdlMng[MENU_MODEL_MNG + i].Pos[2]);
                PlayMi3(pMdlMng); }
        }
    }

    {
        int i;


        for (i = 0; i < 2; i++)
        {
            s_mm_cam_pos[i] += 0.1f * (s_mm_cam_target_pos[i] - s_mm_cam_pos[i]);
            if (s_mm_cam_target_pos[i] - s_mm_cam_pos[i] >= 0.1f) { s_mm_cam_pos[i] += 0.1f; }
            else if (s_mm_cam_target_pos[i] - s_mm_cam_pos[i] <= -0.1f) { s_mm_cam_pos[i] -= 0.1f; }
            else { s_mm_cam_pos[i] = s_mm_cam_target_pos[i]; }
        }
    }

    if (Menu_GetMapTexSorL() == MENU_RELOAD_MAP_TYPE__SMAP && !Menu_TD_IsPlay())
    {



        PADDATA *lpPad = lpPadData[GameSt.padport];
        float v, h;

        float x = 0.0f, y = 0.0f;

        if (lpPad->l3v < 68 || lpPad->l3v > 188)
        {
            v = (float)(lpPad->l3v - 128);
            if (v < 0.0f) { v += 60.0f; }
            else if (v > 0.0f) { v -= 60.0f; }
            v /= 68.0f;
            y = -3.0f * v;
        }
        if (lpPad->l3h < 68 || lpPad->l3h > 188)
        {
            h = (float)(lpPad->l3h - 128);
            if (h < 0.0f) { h += 60.0f; }
            else if (h > 0.0f) { h -= 60.0f; }
            h /= 68.0f;
            x = 3.0f * h;
        }

        if (lpPad->button.bit.Lup) { y = 3.0f; }
        if (lpPad->button.bit.Ldown) { y = -3.0f; }
        if (lpPad->button.bit.Lleft) { x = -3.0f; }
        if (lpPad->button.bit.Lright) { x = 3.0f; }
        AddMmCamTargetPos(x, y);
    }



    return 1;

}














int KnMenuModelMng_Draw(void)
{
    int i;
    struct _mdlmng *pMdlMng;
    if (pKnMenuModelMng == 0) { return 0; }

    if (MngState_DrawExeCheck(&pKnMenuModelMng->mng_state) != 1) { return 1; } {
        static float posx;
        static float posy;
        static float posz = -0.0f;
        static float angx;
        static float angy;
        static float angz;
        sceVu0FVECTOR camPos = {posx, posy, posz, 1.0f};
        sceVu0FVECTOR camAng = {angx, angy, angz, 1.0f};
        float store_fov = lpDrawMng->fov;
        sceVu0FVECTOR pl_col = {0.5f, 0.35f, 0.1f, 1.0f};
        static sceVu0FVECTOR pl_pos = {-1.0f, 0.3f, 14.25f, 1.0f};


        if (GameSt.GameMode != GAME_MODE_MENU) { return 1; }


        SetCameraPos(camPos);
        SetCameraAng(camAng);
        SetCameraFov(25.0f / 180.0f * PI);


        DrawCalcView();

        {
            static float pl_size = 3.0f;
            static float pl_a;
            float tmp_f;
            int ctrl;
            int item;
            sceVu0FVECTOR *pDrawPos;
            int on_ok;
            enum _KUON_MENU__TYPE_EN menu;
            pl_a += 0.6f * (float)pow(0.01f * (rand() % 100), 4.0);
            if (pl_a > PI) { pl_a -= PI; }

            SetPointLightOn(0, pl_col, pl_size);
            tmp_f = sinf(pl_a);
            UpdatePointLightRadius(0, pl_size + 0.2f * (float)pow(tmp_f, 2.0));




            on_ok = 0;








            for (ctrl = 0, menu = KUON_MENU__MAIN_MENU; ctrl <= 13; ctrl++)
            {
                if (menu == KUON_MENU__MAIN_MENU && !(ctrl == 0 || ctrl == 1 || ctrl == 2 || ctrl == 3 || ctrl == 6 || ctrl == 7)) { continue; }
                if (KnMenuMng_CheckCtrlPlay(menu, ctrl)) {
                    break; } }
            if (ctrl < 13)
            {

                item = KnMenuMng_GetCursorId(menu, ctrl);

                pDrawPos = KnMenuMng_GetDrawPos(menu, ctrl, item);
                pl_pos[0] = 3.0f * (*pDrawPos)[0];
                pl_pos[1] = 3.0f * (*pDrawPos)[1];
                on_ok = 1;
            }

            if (!on_ok)
            {



                for (ctrl = 0, menu = KUON_MENU__SET_MENU; ctrl <= 2; ctrl++)
                { if (KnMenuMng_CheckCtrlPlay(menu, ctrl)) { break; } }
                if (ctrl < 2)
                {

                    item = KnMenuMng_GetCursorId(menu, ctrl);

                    pDrawPos = KnMenuMng_GetDrawPos(menu, ctrl, item);
                    pl_pos[0] = 3.0f * (*pDrawPos)[0];
                    pl_pos[1] = 3.0f * (*pDrawPos)[1];
                    on_ok = 1;
                }
            }
            if (!on_ok)
            {



                for (ctrl = 0, menu = KUON_MENU__LOAD_MENU; ctrl <= 2; ctrl++)
                { if (KnMenuMng_CheckCtrlPlay(menu, ctrl)) { break; } }
                if (ctrl < 2)
                {

                    item = KnMenuMng_GetCursorId(menu, ctrl);

                    pDrawPos = KnMenuMng_GetDrawPos(menu, ctrl, item);
                    pl_pos[0] = 3.0f * (*pDrawPos)[0];
                    pl_pos[1] = 3.0f * (*pDrawPos)[1];
                    on_ok = 1;
                }
            }
            if (!on_ok)
            {



                for (ctrl = 0, menu = KUON_MENU__SAVE_MENU; ctrl <= 2; ctrl++)
                { if (KnMenuMng_CheckCtrlPlay(menu, ctrl)) { break; } }
                if (ctrl < 2)
                {

                    item = KnMenuMng_GetCursorId(menu, ctrl);

                    pDrawPos = KnMenuMng_GetDrawPos(menu, ctrl, item);
                    pl_pos[0] = 3.0f * (*pDrawPos)[0];
                    pl_pos[1] = 3.0f * (*pDrawPos)[1];
                    on_ok = 1;
                }
            }
            if (!on_ok)
            {



                for (ctrl = 0, menu = KUON_MENU__END_SAVE_MENU; ctrl <= 1; ctrl++)
                { if (KnMenuMng_CheckCtrlPlay(menu, ctrl)) { break; } }
                if (ctrl < 1)
                {

                    item = KnMenuMng_GetCursorId(menu, ctrl);

                    pDrawPos = KnMenuMng_GetDrawPos(menu, ctrl, item);
                    pl_pos[0] = 3.0f * (*pDrawPos)[0];
                    pl_pos[1] = 3.0f * (*pDrawPos)[1];
                    on_ok = 1;
                }
            }
            if (!on_ok)
            {



                for (ctrl = 0, menu = KUON_MENU__ITEM_MENU; ctrl <= 2; ctrl++)
                { if (KnMenuMng_CheckCtrlPlay(menu, ctrl)) { break; } }
                if (ctrl < 2)
                {

                    item = KnMenuMng_GetCursorId(menu, ctrl);

                    pDrawPos = KnMenuMng_GetDrawPos(menu, ctrl, item);
                    pl_pos[0] = 3.0f * (*pDrawPos)[0];
                    pl_pos[1] = 3.0f * (*pDrawPos)[1];
                    on_ok = 1;
                }
            }
            if (!on_ok)
            {
                SetPointLightOff(0);
            }

            UpdatePointLightPos(0, pl_pos);

            for (i = 0; i < MENU_MODEL_NUM; i++)
            {
                pMdlMng = &MdlMng[MENU_MODEL_MNG + i];



                {
                    TEX_MNG *pTexMng_BookBG = 0;
                    sceVu0FVECTOR bg_pos = {256.0f, 224.0f, 0.0f, 0.0f};
                    sceVu0FVECTOR bg_size = {512.0f, 448.0f, 1.0f, 1.0f};
                    sceVu0FVECTOR bg_color = {1.0f, 1.0f, 1.0f, 1.0f};
                    int get_item_id = Menu_GetGetItemId();
                    int now_doc_id = Menu_GetNowDocId();



                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1))
                    {
                        if (get_item_id % 10000 == 45) { pTexMng_BookBG = GetTexMngByName(s_GetItemBG, "art_txt000.tm2"); }
                        else if (get_item_id % 10000 == 46) { pTexMng_BookBG = GetTexMngByName(s_GetItemBG, "art_txt001.tm2"); }
                    }
                    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7))
                    {
                        if (now_doc_id % 10000 == 45) { pTexMng_BookBG = GetTexMngByName(s_GetItemBG, "art_txt000.tm2"); }
                        else if (now_doc_id % 10000 == 46) { pTexMng_BookBG = GetTexMngByName(s_GetItemBG, "art_txt001.tm2"); }
                    }

                    if (pTexMng_BookBG)
                    {
                        u_long128 sb = SfxDraw_GetRenderStateBlock();
                        SfxDraw_SetBlendType(0);
                        SfxDraw_EnableZTest(0);
                        SfxDraw_SetTexture(pTexMng_BookBG);
                        SfxDraw_DrawSprite_Scr(bg_pos, &bg_size, 0.0f, &bg_color, 0);

                        SfxDraw_SetRenderStateBlock(sb);
                        ClearZBuffer();
                    }
                }

                if (pMdlMng->bUse) {
                    if (pMdlMng->bErase == 0)
                    {

                        pMdlMng->Alpha = 1.0f;

                        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAIN_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 1)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAIN_MENU, 1); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 2)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAIN_MENU, 2); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 3)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAIN_MENU, 3); }


                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAIN_MENU, 7); }






                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 6)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAIN_MENU, 6); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__ITEM_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__ITEM_MENU, 1); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__SAVE_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__END_SAVE_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__END_SAVE_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SAVE_MENU, 1)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__SAVE_MENU, 1); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__LOAD_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__LOAD_MENU, 1)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__LOAD_MENU, 1); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAP_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__MAP_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 0)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__SET_MENU, 0); }
                        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__SET_MENU, 1)) { pMdlMng->Alpha = KnMenuMng_GetCtrlCalA(KUON_MENU__SET_MENU, 1); }



                        if (i > 0 && i < 8)
                        {
                            static sceVu0FVECTOR pl_pos_c;
                            fsvu0_CopyVectorF(pl_pos_c, pl_pos);
                            pl_pos_c[2] = 21.0f;
                            UpdatePointLightPos(0, pl_pos_c);
                        }
                        else { UpdatePointLightPos(0, pl_pos); }


                        if (i == 14)
                        {

                            unsigned int *lpPacket = lpMdlPacketMem;
                            SPRITE Sprite;
                            sceVu0IVECTOR col = {0, 0, 0, 64};
                            static int depth = 630000;
                            SetSprite(&Sprite, -180, -97, 155, 192, col, 0, 0);
                            Sprite.ver[0][2] = depth;
                            Sprite.ver[1][2] = depth;
                            Sprite.ver[2][2] = depth;
                            Sprite.ver[3][2] = depth;
                            Sprite.test.ZTST = 2;

                            lpPacket = MakeSpritePacketUseSpr(&Sprite, lpPacket);
                            lpMdlPacketMem = lpPacket;
                        }



                        if (pMdlMng->lpMdlData)
                        {
                            sceVu0FVECTOR anb;
                            sceVu0FVECTOR player_anb = {0.4f, 0.4f, 0.4f, 1.0f};
                            GetAmbientColor(&anb);
                            if (i == 14)
                            {
                                sceVu0FVECTOR player_pl_col = {2.0f, 1.8f, 1.5f, 1.0f};
                                SetAmbientColor(player_anb);
                                UpdatePointLightColor(0, player_pl_col);


                            }













                            DrawModel(pMdlMng);
                            SetAmbientColor(anb);
                            if (i < 8)
                            {
#ifdef VERSION_JPN
                                ClearZBuffer();
#else
                                if (i < 8)
                                { ClearZBuffer(); }
#endif
                                UpdatePointLightColor(0, pl_col); } }
                    }
                }
            }
        }
        KnMenuMedelDrawMap();


        lpDrawMng->fov = store_fov;
        DrawSetViewRange();
        DrawCalcView();
    }
    return 1;

}

struct _MENU_MAP_ICON_DATA_HEADER_ST *s_pMenuMapIconDataHeader = 0;
void *s_pIconTexList = 0;






struct menu_map_icon_data_header_st {
    unsigned int dmy : 32; /* 0 */
};

struct _MENU_MAP_ICON_DATA_HEADER_ST {
    unsigned long magic_code;                       /* 0 */
    unsigned long file_size;                        /* 8 */
    unsigned short version_id;                      /* 16 */
    unsigned short dmy1;                            /* 18 */
    unsigned int info_num;                          /* 20 */
    unsigned int data_num;                          /* 24 */
    struct menu_map_icon_data_header_st mmidh_flag; /* 28 */
    unsigned char aFilename[32];                    /* 32 */
};

struct menu_map_icon_info_st {
    unsigned int dmy : 1; /* 0 */
};

struct _MENU_MAP_ICON_INFO_ST {
    int id;                                 /* 0 */
    struct menu_map_icon_info_st mmii_flag; /* 4 */
    int tex_size_x;                         /* 8 */
    int tex_size_y;                         /* 12 */
    int pos_x;                              /* 16 */
    int pos_y;                              /* 20 */
    int size_x;                             /* 24 */
    int size_y;                             /* 28 */
    unsigned char aTexName[32];             /* 32 */
};

struct menu_map_icon_data_st {
    unsigned int tex_to_world : 1;      /* 0 */
    unsigned int no_use : 1;            /* 0 */
    unsigned int ignore_event_flag : 1; /* 0 */
    unsigned int dmy : 29;              /* 0 */
};

struct _MENU_MAP_ICON_DATA_ST {
    int id;                                 /* 0 */
    int icon_info_id;                       /* 4 */
    int map_id;                             /* 8 */
    int event_flag;                         /* 12 */
    float pos_x;                            /* 16 */
    float pos_y;                            /* 20 */
    float ang;                              /* 24 */
    struct menu_map_icon_data_st mmid_flag; /* 28 */
    int icon_data_id[3];                    /* 32 */
    short icon_data_id_icon_offset_x;       /* 44 */
    short icon_data_id_icon_offset_y;       /* 46 */
};

int Menu_ReLoadFile_MapIconData(int flag)
{


    FreeTexList(s_pIconTexList);
    MemFree(s_pIconTexList);
    s_pIconTexList = 0;
    MemFree(s_pMenuMapIconDataHeader);
    s_pMenuMapIconDataHeader = 0;

    if (flag)
    {
        FileRead("menu\\vari\\mmi_01.mmi", -1, (unsigned char **)&s_pMenuMapIconDataHeader, 1, 0, FILETYPE_MAP_ICON, 0);
        if (s_pMenuMapIconDataHeader == 0) { return 0; }
        ReadTexList((char *)s_pMenuMapIconDataHeader->aFilename, &s_pIconTexList, FILETYPE_TEX_LIST, 0);
        while (FileCheckAsyncBusy() == 1) { FileBackReadControl(); }
    }

    return 1;
}



static void KnMenuMedelDrawMap(void)
{





    u_long128 sb = SfxDraw_GetRenderStateBlock();

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAP_MENU, 0))
    {

        SfxDraw_SetBlendType(0);
        SfxDraw_EnableZTest(0);






        {
            sceVu0FVECTOR color = {0.8f, 0.8f, 0.8f, 1.0f};
            sceVu0FVECTOR color_pnt = {0.8f, 0.8f, 0.8f, 1.0f};
            sceVu0FVECTOR aPos[2] = {{256.0f, 256.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f, 1.0f}};
            sceVu0FVECTOR tex_pos_offset;
            float flicker_speed;
            static float flicker_timer;
            static float flicker;
            Menu_GetMapData();






            flicker_speed = 0.05f * (0.01f * (float)MdlMng[MDLMNG_MY].Hp);


            flicker = sinf(flicker_timer);
            flicker_timer += flicker_speed; if (flicker_timer > PI) { flicker_timer -= PI; }
            color_pnt[3] *= 0.4f + 0.4f * flicker;





            {
                TEX_MNG *pTex = Menu_GetTexInfo(Menu_GetTexId_now())->pTexMng;

                sceVu0FVECTOR size_ = {512.0f, 512.0f, 1.0f, 1.0f};
                sceVu0FVECTOR pos;



                if (Menu_GetMapTexSorL() == MENU_RELOAD_MAP_TYPE__SMAP)
                {
                    size_[0] *= 2.0f;
                    size_[1] *= 2.0f;
                }

                Menu_GetTexCenter(Menu_GetTexId_now(), tex_pos_offset);
                if (!Menu_CheckVisitMap(Menu_GetTexId_now()))
                {
                    s_mm_cam_pos[0] = tex_pos_offset[0];
                    s_mm_cam_pos[1] = tex_pos_offset[1];
                }
                tex_pos_offset[0] = (tex_pos_offset[0] - s_mm_cam_pos[0]) / tex_pos_offset[2];
                tex_pos_offset[0] *= 512.0f;
                tex_pos_offset[1] = (tex_pos_offset[1] - s_mm_cam_pos[1]) / tex_pos_offset[3];
                tex_pos_offset[1] *= 512.0f;

                if (Menu_GetMapTexSorL() == MENU_RELOAD_MAP_TYPE__SMAP)
                {
                    tex_pos_offset[0] *= 2.0f;
                    tex_pos_offset[1] *= 2.0f;
                }

                pos[0] = 256.0f + tex_pos_offset[0];
                pos[1] = 256.0f + tex_pos_offset[1];
                pos[2] = aPos[1][2];
                pos[3] = aPos[1][3];

                SfxDraw_SetTexture(pTex);


                SfxDraw_DrawSprite_Scr(pos, &size_, 0.0f, &color, 0);
            }





















            if (!Menu_CheckVisitMap(Menu_GetTexId_now()))
            {
                unsigned char *pStr = (unsigned char *)KnMsgMng_GetMsgStr(120039);
                unsigned char aMsg[128] = {0};
                if (pStr) { MsgStrCpy((unsigned short *)aMsg, (unsigned short *)pStr); }

                FontDrawBegin(0);
                SetFontColorRGBA(0x7f7f7f7f);
                FsFontSetScale(1.0f, 1.0f);
#ifdef VERSION_JPN
                FsFontDrawText(155.0f, 220.0f, (unsigned short *)aMsg);
#else
                FontPrintXY(85.0f, 220.0f, (char *)aMsg);
#endif
                SetFontColorRGBA(0x7f7f7f7f);
                FontDrawEnd();

                SfxDraw_SetRenderStateBlock(sb);
            }


            if (Menu_CheckVisitMap(Menu_GetTexId_now())) {
                if (s_pMenuMapIconDataHeader)
                {
                    struct _MENU_MAP_ICON_INFO_ST *pMenuMapIconInfo = (struct _MENU_MAP_ICON_INFO_ST *)(s_pMenuMapIconDataHeader + 1);
                    struct _MENU_MAP_ICON_INFO_ST *pTexInfo;
                    struct _MENU_MAP_ICON_DATA_ST *pMenuMapIconData = (struct _MENU_MAP_ICON_DATA_ST *)(pMenuMapIconInfo +
                                                                                                        s_pMenuMapIconDataHeader->info_num);
                    int i;
                    sceVu0FVECTOR color_icon = {1.0f, 1.0f, 1.0f, 1.0f};
                    int idic;

                    for (idic = 0; idic < 2; idic++)
                    {
                        for (i = 0; i < s_pMenuMapIconDataHeader->data_num; i++)
                        {


                            pTexInfo = &pMenuMapIconInfo[pMenuMapIconData[i].icon_info_id];
                            if (idic == 1)
                            {
                                if (pMenuMapIconData[i].icon_data_id[GameSt.PlayerId] == -1) { continue; }
                                pTexInfo = &pMenuMapIconInfo[pMenuMapIconData[i]
                                                                 .icon_data_id[GameSt.PlayerId]];
                            }
                            if (pMenuMapIconData[i].mmid_flag.no_use == 1) {
                                continue; }
                            if (!CheckEventFlag(pMenuMapIconData[i].event_flag) && !pMenuMapIconData[i].mmid_flag.ignore_event_flag) { continue; }
                            if (pMenuMapIconData[i].mmid_flag.tex_to_world == 1 &&
                                pMenuMapIconData[i].map_id == Menu_GetTexId_now())
                            {
                                TEX_MNG *pIconTex;


                                sceVu0FVECTOR size_ = {(float)(pTexInfo->size_x / 2), (float)(pTexInfo->size_y / 2), 1.0f, 1.0f};
                                sceVu0FVECTOR pos;
                                sceVu0FVECTOR tex_rect;
                                float rad;
                                pIconTex =
                                    GetTexMngByName(s_pIconTexList, (char *)pTexInfo->aTexName);
                                Menu_GetTexCenter(Menu_GetTexId_now(), tex_pos_offset);
                                tex_pos_offset[0] = (pMenuMapIconData[i].pos_x - s_mm_cam_pos[0]) / tex_pos_offset[2];
                                tex_pos_offset[0] *= 512.0f;
                                tex_pos_offset[1] = (pMenuMapIconData[i].pos_y - s_mm_cam_pos[1]) / tex_pos_offset[3];
                                tex_pos_offset[1] *= 512.0f;

                                if (pMenuMapIconData[i].mmid_flag.tex_to_world == 1)
                                {

                                    Menu_GetTexCenter(pMenuMapIconData[i].map_id, tex_pos_offset);

                                    tex_pos_offset[0] = (tex_pos_offset[0] + (tex_pos_offset[2] * (pMenuMapIconData[i].pos_x / 1024.0f) - tex_pos_offset[2] / 2.0f) - s_mm_cam_pos[0]) / tex_pos_offset[2];
                                    tex_pos_offset[0] *= 512.0f;

                                    tex_pos_offset[1] = (tex_pos_offset[1] + (tex_pos_offset[3] * (pMenuMapIconData[i].pos_y / 1024.0f) - tex_pos_offset[3] / 2.0f) - s_mm_cam_pos[1]) / tex_pos_offset[3];
                                    tex_pos_offset[1] *= 512.0f;
                                }

                                if (Menu_GetMapTexSorL() == MENU_RELOAD_MAP_TYPE__SMAP)
                                {
                                    tex_pos_offset[0] *= 2.0f;
                                    tex_pos_offset[1] *= 2.0f;
                                    size_[0] *= 2.0f;
                                    size_[1] *= 2.0f;
                                }

                                pos[0] = 256.0f + tex_pos_offset[0];
                                pos[1] = 256.0f + tex_pos_offset[1];
                                pos[2] = aPos[1][2];
                                pos[3] = aPos[1][3];

                                tex_rect[0] = (float)pTexInfo->pos_x / (float)pTexInfo->tex_size_x;
                                tex_rect[1] = (float)pTexInfo->pos_y / (float)pTexInfo->tex_size_y;
                                tex_rect[2] = tex_rect[0] + (float)pTexInfo->size_x / (float)pTexInfo->tex_size_x;
                                tex_rect[3] = tex_rect[1] +
                                              (float)pTexInfo->size_y / (float)pTexInfo->tex_size_y;

                                if (pIconTex == 0) { SfxDraw_SetRenderStateBlock(sb); return; }
                                SfxDraw_SetTexture(pIconTex);



                                rad = (float)pMenuMapIconData[i].ang * 0.01745f;
                                if (idic == 1)
                                {
                                    pos[0] += (float)pMenuMapIconData[i].icon_data_id_icon_offset_x;
                                    pos[1] += (float)pMenuMapIconData[i].icon_data_id_icon_offset_y;
                                    rad = 0.0f;
                                }
                                SfxDraw_DrawSprite_Scr(pos, &size_, rad, &color_icon, &tex_rect);
                            }
                        }
                    }
                }
            }

            if ((Menu_CheckVisitMap(Menu_GetTexId_now()) &&
                 Menu_GetNowMapTexId(GameSt.sceneNo) == Menu_GetTexId_now()) ||
                (Menu_GetTexId_now() == 501 && GameSt.sceneNo == 87 &&
                 Menu_CheckVisitMap(Menu_GetTexId_now())))
            {




                struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

                TEX_MNG *pTex = GetTexMngByName(0, "point00.tm2");

                sceVu0FVECTOR size_ = {32.0f, 32.0f, 1.0f, 1.0f};
                sceVu0FVECTOR pos;
                sceVu0FVECTOR my_pos;
                fsvu0_CopyVectorF(my_pos, lpMy->Pos);
                Menu_GetTexCenter(Menu_GetTexId_now(), tex_pos_offset);
                if (GameSt.sceneNo >= 51 && GameSt.sceneNo < 60)
                {
                    my_pos[0] -= -3.0037203f;
                    my_pos[1] -= 0.595437f;
                    my_pos[2] -= -43.002304f;
                }
                tex_pos_offset[0] = (my_pos[0] - s_mm_cam_pos[0]) / tex_pos_offset[2];
                tex_pos_offset[0] *= 512.0f;
                tex_pos_offset[1] = (my_pos[2] - s_mm_cam_pos[1]) / tex_pos_offset[3];
                tex_pos_offset[1] *= 512.0f;

                if (Menu_GetMapTexSorL() == MENU_RELOAD_MAP_TYPE__SMAP)
                {
                    tex_pos_offset[0] *= 2.0f;
                    tex_pos_offset[1] *= 2.0f;
                }

                pos[0] = 256.0f + tex_pos_offset[0];
                pos[1] = 256.0f + tex_pos_offset[1];
                pos[2] = aPos[1][2];
                pos[3] = aPos[1][3];


                if (pTex == 0) { SfxDraw_SetRenderStateBlock(sb); return; }
                SfxDraw_SetTexture(pTex);


                SfxDraw_DrawSprite_Scr(pos, &size_, PI + lpMy->Ang[1], &color_pnt, 0);
            }




            SfxDraw_SetRenderStateBlock(sb); } }
}










int KnMenuModelMng_Delete(void)
{


    if (pKnMenuModelMng == 0) { return 0; }
















    pKnMenuModelMng->mng_state.state = 0;
    return 1;

}



/* derived name: place a model of the menus and hide it */
#define SET_MODEL_DEF_POS(id, x, y, z, rate)                                                       \
    if (pMdlMng[id].bUse)                                                                          \
    {                                                                                              \
        MenuModelDefPos[id][0] = x;                                                                \
        MenuModelDefPos[id][1] = y;                                                                \
        MenuModelDefPos[id][2] = z;                                                                \
        MenuModelDefPos[id][2] *= rate;                                                            \
        MenuModelDefPos[id][3] = 1.0f;                                                             \
        fsvu0_CopyVectorF(pMdlMng[id].Pos, MenuModelDefPos[id]);                                   \
        pMdlMng[id].bErase = 1;                                                                    \
    }

/* derived name: make a model that wears cloth */
#define MAKE_CLOTH_MODEL(id, data)                                                                 \
    SetMdlMng(&pMdlMng[id], &MdlData[data]);                                                       \
    CsMngMakeRtaData((unsigned int)&pMdlMng[id]);

int KnMenuModelMng_ReLoadMdl(enum _KUON_MENU__RELOAD_FLAG_EN load_flag, int async_wait_on)
{
    int i;





    if (MngState_DrawExeCheck(&pKnMenuModelMng->mng_state) != 1) { return 1; }






    FlushCache(0);
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) { }

    for (i = 0; i < MENU_MODEL_NUM; i++)
    {
        FreeMdlData(&MdlData[MENU_MODEL_DATA + i], 1);
    }

    FreeTexList(s_pClothMdlTexList);
    MemFree(s_pClothMdlTexList); s_pClothMdlTexList = 0;
    FreeTexList(s_GetItemBG);
    MemFree(s_GetItemBG);
    s_GetItemBG = 0;

    Menu_ReLoadFile_MapIconData(0);


















    switch (load_flag)
    {
    case KUON_MENU_RELOAD_FLAG_MM_TOP:
    {


        ReadMdlBndFile("menu/bnd/cloth_sample07.bnd", MENU_MODEL_DATA + 13, 0);

        ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
        ReadTexList("menu/tex/ClothCng.tex", &s_pClothMdlTexList, FILETYPE_TEX_LIST, 0);
    }



    break;

    case KUON_MENU_RELOAD_FLAG_MM_EQUIP:
    {
        ReadMdlBndFile("menu/bnd/fe_me_re_0000.bnd", MENU_MODEL_DATA + 8, 0);

        ReadMdlBndFile("menu/bnd/cloth00.bnd", MENU_MODEL_DATA + 2, 0);

        ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
    }




    break;
    case KUON_MENU_RELOAD_FLAG_MM_ITEM:
    {

        ReadMdlBndFile("menu/bnd/fe_me_re_0001.bnd", MENU_MODEL_DATA + 9, 0);

        ReadMdlBndFile("menu/bnd/cloth01.bnd", MENU_MODEL_DATA + 3, 0);

        ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
    }




    break;
    case KUON_MENU_RELOAD_FLAG_MM_BOOK:
    {

        ReadMdlBndFile("menu/bnd/fe_me_re_0002.bnd", MENU_MODEL_DATA + 10, 0);

        ReadMdlBndFile("menu/bnd/cloth02.bnd", MENU_MODEL_DATA + 4, 0);

        ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
    }




    break;
    case KUON_MENU_RELOAD_FLAG_DOC:
    {

        int get_item_id = Menu_GetGetItemId();
        int now_doc_id = Menu_GetNowDocId();
        if (KnMenuMng_CheckCtrlPlay(KUON_MENU__ITEM_MENU, 1) &&
            (get_item_id % 10000 == 45 || get_item_id % 10000 == 46))
        {







#ifdef VERSION_PAL
            switch (GameSt.TextLanguage)
            {
            case TEXT_FRENCH:
                if (get_item_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00_F.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                else if (get_item_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01_F.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                break;
            case TEXT_GERMAN:
                if (get_item_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                else if (get_item_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01_G.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                break;
            default:
                if (get_item_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                else if (get_item_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                break;
            }
#else
            if (get_item_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
            else if (get_item_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
#endif
        }
        else if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 7) &&
                 (now_doc_id % 10000 == 45 || now_doc_id % 10000 == 46))
        {







#ifdef VERSION_PAL
            switch (GameSt.TextLanguage)
            {
            case TEXT_FRENCH:
                if (now_doc_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00_F.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                else if (now_doc_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01_F.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                break;
            case TEXT_GERMAN:
                if (now_doc_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                else if (now_doc_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01_G.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                break;
            default:
                if (now_doc_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                else if (now_doc_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
                break;
            }
#else
            if (now_doc_id % 10000 == 45) { ReadTexList("menu/tex/arttxt00.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
            else if (now_doc_id % 10000 == 46) { ReadTexList("menu/tex/arttxt01.tex", &s_GetItemBG, FILETYPE_TEX_LIST, 0); }
#endif
        }
        else
        {
            ReadMdlBndFile("menu/bnd/fe_me_re_0002.bnd", MENU_MODEL_DATA + 10, 0);

            ReadMdlBndFile("menu/bnd/cloth02.bnd", MENU_MODEL_DATA + 4, 0);

            ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
        }
    }




    break;
    case KUON_MENU_RELOAD_FLAG_MM_MAP:
    { }
    break;
    case KUON_MENU_RELOAD_FLAG_MM_SET:
    {

        ReadMdlBndFile("menu/bnd/fe_me_re_0003.bnd", MENU_MODEL_DATA + 11, 0);
        ReadMdlBndFile("menu/bnd/fe_me_re_0004.bnd", MENU_MODEL_DATA + 12, 0);

        ReadMdlBndFile("menu/bnd/cloth04.bnd", MENU_MODEL_DATA + 6, 0);

        ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
    }





    break;


    case KUON_MENU_RELOAD_FLAG_MM_END:
    {
        ReadMdlBndFile("menu/bnd/cloth05.bnd", MENU_MODEL_DATA + 7, 0);

        ReadMdlBndFile("menu/bnd/fe_me_0011.bnd", MENU_MODEL_DATA + 0, 0);
    }
    break;

    case KUON_MENU_RELOAD_FLAG_GAME:
    {
    }
    break;
    case KUON_MENU_RELOAD_FLAG_TITLE:
    {
    }
    break;
    }

    if (async_wait_on) { while (FileCheckAsyncBusy() == 1) { FileBackReadControl(); } }



    return 1;

}









int KnMenuModelMng_ReMakeMdl(enum _KUON_MENU__RELOAD_FLAG_EN load_flag)
{
    int i;
    struct _mdlmng *pMdlMng;




    if (MngState_DrawExeCheck(&pKnMenuModelMng->mng_state) != 1) { return 1; }








    FlushCache(0);
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) { }

    for (i = 0; i < MENU_MODEL_NUM; i++)
    {
        pMdlMng = &MdlMng[MENU_MODEL_MNG + i];
        FreeMdlMng(pMdlMng);
        pMdlMng->bUse = 0;
        CsMngFreeRtaData((unsigned int)pMdlMng);
    }


    pMdlMng = &MdlMng[MENU_MODEL_MNG];

    switch (load_flag) {
    case KUON_MENU_RELOAD_FLAG_NONE:
    case KUON_MENU_RELOAD_FLAG_TITLE_:
    case KUON_MENU_RELOAD_FLAG_START:
    case KUON_MENU_RELOAD_FLAG_MAIN:
    case KUON_MENU_RELOAD_FLAG_SAVE:
    case KUON_MENU_RELOAD_FLAG_LOAD:
    case KUON_MENU_RELOAD_FLAG_DEAD:
        break;
    case KUON_MENU_RELOAD_FLAG_MM_TOP:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        MAKE_CLOTH_MODEL(2, MENU_MODEL_DATA + 13);
        MAKE_CLOTH_MODEL(3, MENU_MODEL_DATA + 13);
        MAKE_CLOTH_MODEL(4, MENU_MODEL_DATA + 13);
        MAKE_CLOTH_MODEL(5, MENU_MODEL_DATA + 13);
        MAKE_CLOTH_MODEL(6, MENU_MODEL_DATA + 13);
        MAKE_CLOTH_MODEL(7, MENU_MODEL_DATA + 13);



        SetMdlShiftTexPacket(&pMdlMng[3], 0, "cloth_sample01.tm2");
        SetMdlShiftTexPacket(&pMdlMng[4], 0, "cloth_sample02.tm2");
        SetMdlShiftTexPacket(&pMdlMng[5], 0, "cloth_sample03.tm2");
        SetMdlShiftTexPacket(&pMdlMng[6], 0, "cloth_sample04.tm2");
        SetMdlShiftTexPacket(&pMdlMng[7], 0, "cloth_sample05.tm2");
    }

    break;
    case KUON_MENU_RELOAD_FLAG_MM_EQUIP:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        SetMdlMng(&pMdlMng[9], &MdlData[MENU_MODEL_DATA + 8]);
        MAKE_CLOTH_MODEL(1, MENU_MODEL_DATA + 2); }
    break;
    case KUON_MENU_RELOAD_FLAG_MM_ITEM:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        SetMdlMng(&pMdlMng[10], &MdlData[MENU_MODEL_DATA + 9]);
        MAKE_CLOTH_MODEL(1, MENU_MODEL_DATA + 3); }
    break;
    case KUON_MENU_RELOAD_FLAG_MM_BOOK:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        SetMdlMng(&pMdlMng[11], &MdlData[MENU_MODEL_DATA + 10]);
        MAKE_CLOTH_MODEL(1, MENU_MODEL_DATA + 4); }
    break;
    case KUON_MENU_RELOAD_FLAG_DOC:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        SetMdlMng(&pMdlMng[11], &MdlData[MENU_MODEL_DATA + 10]);
        MAKE_CLOTH_MODEL(1, MENU_MODEL_DATA + 4); }
    break;
    case KUON_MENU_RELOAD_FLAG_MM_MAP:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]); }
    break;
    case KUON_MENU_RELOAD_FLAG_MM_SET:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        SetMdlMng(&pMdlMng[12], &MdlData[MENU_MODEL_DATA + 11]);
        SetMdlMng(&pMdlMng[13], &MdlData[MENU_MODEL_DATA + 12]);
        MAKE_CLOTH_MODEL(14, 0);
        MAKE_CLOTH_MODEL(1, MENU_MODEL_DATA + 6); }
    break;
    case KUON_MENU_RELOAD_FLAG_MM_END:
    {
        SetMdlMng(&pMdlMng[0], &MdlData[MENU_MODEL_DATA + 0]);
        MAKE_CLOTH_MODEL(1, MENU_MODEL_DATA + 7);
    }
    break;
    case KUON_MENU_RELOAD_FLAG_GAME:
        break;
    case KUON_MENU_RELOAD_FLAG_TITLE:
        break;
    }
    pMdlMng->bErase = 1;




    SET_MODEL_DEF_POS(1, 0.05f, -3.7f, 12.2f, 1.9f);
    SET_MODEL_DEF_POS(9, -1.9f, 0.3f, 7.8f, 1.9f);
    SET_MODEL_DEF_POS(10, -0.6f, 0.3f, 7.8f, 1.9f);
    SET_MODEL_DEF_POS(11, -0.6f, 0.3f, 7.8f, 1.9f);
    SET_MODEL_DEF_POS(12, 2.45f, 0.0f, 7.8f, 1.9f);
    SET_MODEL_DEF_POS(13, -2.05f, 0.0f, 7.8f, 1.9f);
    SET_MODEL_DEF_POS(0, 0.0f, 0.0f, 10.5f, 3.8f);
    SET_MODEL_DEF_POS(14, -1.2f, 0.7f, 8.0f, 1.9f);
    SET_MODEL_DEF_POS(2, -5.0f, -3.4f, 12.2f, 1.9f);
    SET_MODEL_DEF_POS(3, -3.0f, -3.5f, 12.3f, 1.9f);
    SET_MODEL_DEF_POS(4, -1.0f, -3.4f, 12.4f, 1.9f);
    SET_MODEL_DEF_POS(5, 1.0f, -3.5f, 12.4f, 1.9f);
    SET_MODEL_DEF_POS(6, 3.0f, -3.4f, 12.3f, 1.9f);
    SET_MODEL_DEF_POS(7, 5.0f, -3.5f, 12.2f, 1.9f);





    return 1;

}


void Menu_SetModelState(int menu_id, int ctrl_id, int state, union _VARIABLE_UN *pVariable)
{



    int cur = KnMenuMng_GetCursorId(KUON_MENU__MAIN_MENU, 0); unsigned int j;
    if (state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[1] = 1; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[2] = !(pVariable->_s32 >= 0 && cur == 0); }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[3] = !(pVariable->_s32 >= 0 && cur == 6); }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[4] = !(pVariable->_s32 >= 0 && cur == 12); }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[5] = !(pVariable->_s32 >= 0 && cur == 18); }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[6] = !(pVariable->_s32 >= 0 && cur == 24); }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT) { MenuModelPosState[7] = !(pVariable->_s32 >= 0 && cur == 30); }

    if (state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[1] = 3; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[2] = 9; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[3] = 8; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[4] = 7; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[5] = 6; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[6] = 5; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE) { MenuModelPosState[7] = 4; }

    if (state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[1] = 0; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[2] = 0; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[3] = 0; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[4] = 0; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[5] = 0; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[6] = 0; }
    if (menu_id == KUON_MENU__MAIN_MENU && ctrl_id == 0 && state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) { MenuModelPosState[7] = 0; }




    MOVE_MODEL(2);
    MOVE_MODEL(3);
    MOVE_MODEL(4);
    MOVE_MODEL(5);
    MOVE_MODEL(6);
    MOVE_MODEL(7);


}
