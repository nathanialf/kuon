#include "KuonMenu.h"
#include "Camera.h"
#include "Drama.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Fade.h"
#include "KnMenuModel.h"
#include "KnMenuWind.h"
#include "Main.h"
#include "Map.h"
#include "Memory.h"
#include "MemoryCard.h"
#include "Menu.h"
#include "My.h"
#include "Pad.h"
#include "PointLight.h"
#include "Riddle.h"
#include "Scene.h"
#include "SndVoice.h"
#include "TmpMenu.h"
#include "VagStm.h"
#include "fslibpa2.h"
#include "fslibvu0.h"
#include "menu_util.h"
#include "sce/stddef.h"
#define GAME_MODE_MENU 2    /* derived name: GameSt.GameMode while a menu is open */
#define GET_ITEM_BUF_NUM 10 /* derived name */
/* derived name: the next place in the ring of items waiting for their menu */
#define NEXT_ITEM_BUF(id) ((id)++, (id) %= GET_ITEM_BUF_NUM)
#define MENU_PATH "menu" /* derived name */
static int s_save_load_reset_off = 0;
int KnMenu_CheckSaveLoadSoftResetOff(void)
{
    return s_save_load_reset_off;
}
struct _KUON_MENU__STORE_DATA_ST {
    sceVu0FVECTOR cam_pos; /* 0 */
    sceVu0FVECTOR cam_ang; /* 16 */
    float cam_fov;         /* 32 */
    int game_mode_store;   /* 36 */
    int pad_analog_mode;   /* 40 */
    int dmy[1];            /* 44 */
    sceVu0FVECTOR anb_col; /* 48 */
    float AmbRate;         /* 64 */
} __attribute__((aligned(16)));

struct _KUON_MENU_MNG_ST {
    struct _MNG_STATE_ST mng_state;              /* 0 */
    struct _MENU_MNG_ST **pMenuMngList;          /* 32 */
    unsigned int menu_num;                       /* 36 */
    enum _KUON_MENU__TYPE_EN call_mode;          /* 40 */
    enum _KUON_MENU__TYPE_EN now_call_mode;      /* 42 */
    int call_timer;                              /* 44 */
    struct _KUON_MENU__STORE_DATA_ST store_data; /* 48 */
};

static struct _KUON_MENU_MNG_ST s_KnMenuMng;
static int s_now_play_menu_id = -1;
int s_get_item_buf[GET_ITEM_BUF_NUM][2] = {0};
int s_get_item_start = 0;
int s_get_item_end = 0;
static int KnMenuMng_CallMenu_(enum _KUON_MENU__TYPE_EN menu_id, unsigned char *pMenuMng_Open);
static void KnMenuMng_CallBackCallMenu(void);
static int KnMenuMng_Delete(void);
static int KnMenuMng_AllocList(void);
static void KnMenuMng_Store(void);
static void KnMenuMng_Restore(void);
static int KnMenuMng_SetCallMenu(enum _KUON_MENU__TYPE_EN menu_id, int timer);
static void KnMenuMng_EndSound(int fade_off);
static int KnMenuMng_DeleteMenu(enum _KUON_MENU__TYPE_EN menu_id);
static int KnMenuMng_MakeMenu(enum _KUON_MENU__TYPE_EN menu_id);
int KnMenuMng_Initialize(void)
{
    s_KnMenuMng.pMenuMngList = NULL;

    s_KnMenuMng.call_mode = KUON_MENU__DMY_MENU;
    s_KnMenuMng.now_call_mode = KUON_MENU__DMY_MENU;
    s_KnMenuMng.call_timer = 0;
    return 1;
}
int KnMenuMng_Crean(void)
{
    int i;
    s_KnMenuMng.call_mode = KUON_MENU__DMY_MENU;
    s_KnMenuMng.now_call_mode = KUON_MENU__DMY_MENU;
    s_KnMenuMng.call_timer = 0;
    for (i = 0; i < KUON_MENU__MENU_NUM; i++)
        if (s_KnMenuMng.pMenuMngList[i]) s_KnMenuMng.pMenuMngList[i]->now_ctrl_node = -1;
    return 1;
}
int KnMenuMng_Init(unsigned int menu_num)
{







    MngState_Init(&s_KnMenuMng.mng_state);
    s_KnMenuMng.menu_num = menu_num;
    KnMenuMng_Store();

    KnMenuModelMng_Init();
    KnMenuWindMng_Init();


    if (KnMenuMng_AllocList() != 1)
    {
        KnMenuMng_Delete();

        return 0;
    }


    s_KnMenuMng.mng_state.state = 2;


    return 1;

}

/* derived name */
static int KnMenuMng_FreeList(void)
{
    int i;

    if (s_KnMenuMng.pMenuMngList)
    {
        for (i = 0; i < s_KnMenuMng.menu_num; i++)
        {
            MenuMng_Delete(s_KnMenuMng.pMenuMngList[i]);
        }
    }

    MemFree(s_KnMenuMng.pMenuMngList);
    s_KnMenuMng.pMenuMngList = NULL;

    return 1;
}

/* derived name */
static int KnMenuMng_AllocList(void)
{
    int i;

    KnMenuMng_FreeList();

    if (!(s_KnMenuMng.pMenuMngList =
              _MemAlloc(s_KnMenuMng.menu_num * sizeof(struct _MENU_MNG_ST *))))
    {
        return 0;
    }
    for (i = 0; i < s_KnMenuMng.menu_num; i++)
    {
        s_KnMenuMng.pMenuMngList[i] = NULL;
    }

    return 1;
}

/* derived name */
static int KnMenuMng_Delete(void)
{
    KnMenuMng_FreeList();
    KnMenuWindMng_Delete();
    KnMenuModelMng_Delete();
    Menu_MapTexFree();
    s_KnMenuMng.mng_state.state = 0;

    return 1;
}



































int KnMenuMng_CallGetItemMenu(unsigned short item_id, int item_num)
{


    s_get_item_buf[s_get_item_end][0] = item_id;
    s_get_item_buf[s_get_item_end][1] = item_num;
    NEXT_ITEM_BUF(s_get_item_end);
    return 1;
}
int Menu_GetItemBufOn(void)
{ return s_get_item_start != s_get_item_end; }
int Menu_ItemDataRingBuf(void)
{
    if (s_get_item_start == s_get_item_end) return 0;

    Menu_SetGetItemId(s_get_item_buf[s_get_item_start][0]);
    Menu_SetGetItemNum(s_get_item_buf[s_get_item_start][1]);
    NEXT_ITEM_BUF(s_get_item_start);
    return 1;
}

int KnMenuMng_Update(int call_check)
{
    int item_menu_call_on;
    int i;
    int menu_mode_on;
    if (MngState_UpdateExeCheck(&s_KnMenuMng.mng_state) != 1) return 0;

    item_menu_call_on = 0;



    if (call_check && s_KnMenuMng.now_call_mode == KUON_MENU__DMY_MENU)
    {



























































        if (Menu_GetItemBufOn())
        {
            if (!KnMenuMng_SetCallMenu(KUON_MENU__ITEM_MENU, 10))
            {
                return 0;
            }


            SND_Play2D(9, 100, 0);
            Menu_ItemDataRingBuf();
            item_menu_call_on = 1;


        }

        if (!item_menu_call_on && !TmpMenuMng_CheckDraw(&g_TmpMenuMng) && !CheckNowFade(3) &&
            !CheckNowFade(6) && !CheckNowFade(8) && !CheckNowFade(10) &&
            !CheckMyMenuOpenDisable() && !CheckRiddleMode() && !GetDramaReadFlag() &&
            GameSt.GameMode == 0 && GameSt.Pause == 0 && GetCamCtrlMode() != 2)
        {











            if (GetKeyState(MENU__KEY_TYPE__CALL_MAIN_MENU))
            {
                if (!KnMenuMng_SetCallMenu(KUON_MENU__MAIN_MENU, 10))
                {
                    return 0;
                }


                Menu_SetMenuBreakKeyType(MENU__KEY_TYPE__CALL_MAIN_MENU);
                SND_Play2D(18, 100, 0);

            }























            else if (GetKeyState(MENU__KEY_TYPE__CALL_MAP_MENU))
            {



                if (!KnMenuMng_SetCallMenu(KUON_MENU__MAP_MENU, 10))
                {
                    return 0;
                }


                Menu_SetMenuBreakKeyType(MENU__KEY_TYPE__CALL_MAP_MENU);
                SND_Play2D(18, 100, 0);
            }
        }
    }

    s_save_load_reset_off = 0;



































    if (GameSt.GameMode != GAME_MODE_MENU)
    {
#if defined(VERSION_USA) || defined(VERSION_PAL)
        Menu_SetDialogMsg(0, 0, 0, 0, 0);
#else
        Menu_SetDialogMsg(0, 0, 0, 0);
#endif
        if (s_KnMenuMng.call_mode == KUON_MENU__DMY_MENU)
        {
            s_KnMenuMng.now_call_mode = KUON_MENU__DMY_MENU;
        }
    }




    else
    {
        menu_mode_on = 0;
        for (i = 0; i < KUON_MENU__MENU_NUM; i++)
        {
            SetCtrlFuncMenuId(i);
            s_now_play_menu_id = i;
            if (s_KnMenuMng.pMenuMngList[i] && MenuMng_Update(s_KnMenuMng.pMenuMngList[i]) == 1)
            {

                if (i == KUON_MENU__SAVE_MENU || i == KUON_MENU__LOAD_MENU || i == KUON_MENU__SAVE_MENU) {
                    s_save_load_reset_off = 1; }
                menu_mode_on = 1;
                GameSt.AmbRate = 1.0f;
            }

        }
        s_now_play_menu_id = -1;


        if (GameSt.GameMode == GAME_MODE_MENU)
        {
            KnMenuWindMng_Update();


            KnMenuModelMng_Update();


        }



        Menu_DialogUpdate();

        Menu_UtilUpdate();

        if (!menu_mode_on)
        {
            int SaveDramaPlay = 0;
            if (Menu_IsSaved())
            {
                SaveDramaPlay = SetSaveDrama();
                if (!SaveDramaPlay) SetSaveBoat();
            }
            if (Menu_IsLoaded())
            {
                SAVE_DATA *pSaveData = GetSaveData();
                GameSt.LoadStart = 1;
                SetSceneLoad(pSaveData->PlayerInfo.SceneNo, pSaveData->PlayerInfo.CameraNo);
            }

            KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_GAME);
            KnMenuModelMng_ReLoadMdl(KUON_MENU_RELOAD_FLAG_GAME, 1);


            KnMenuMng_Restore();
            KnMenuMng_EndSound(SaveDramaPlay);
        }
    }


    return 1;

}











int KnMenuMng_Draw(void)
{
    int i;


    if (MngState_DrawExeCheck(&s_KnMenuMng.mng_state) != 1) return 1;



    if (GameSt.GameMode == GAME_MODE_MENU)
    {



        if (GameSt.GameMode == GAME_MODE_MENU)
        {
            KnMenuModelMng_Draw();
        }





        for (i = 0; i < KUON_MENU__MENU_NUM; i++)
        {
            if (s_KnMenuMng.pMenuMngList[i]) {
                MenuMng_Draw(s_KnMenuMng.pMenuMngList[i]); }
        }



        Menu_DialogDraw();
    }

    return 1;

}

























































int KnMenuMng_ReLoadMenu(enum _KUON_MENU__RELOAD_FLAG_EN load_flag)
{







    KnMenuModelMng_ReLoadMdl(load_flag, 0);


    MenuReLoadFile(load_flag);

    return 1;

}









int KnMenuMng_ReMakeMenu(enum _KUON_MENU__TYPE_EN menu_id)
{
    int i;


    switch (menu_id)
    {
    case KUON_MENU__MAKE_GAME:

        KnMenuMng_MakeMenu(KUON_MENU__MAIN_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__SAVE_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__LOAD_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__MAP_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__ITEM_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__MSG_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__SET_MENU);
        KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_GAME);

        Menu_MapTexFree();
        break;

    case KUON_MENU__MAKE_TITLE:
        KnMenuMng_MakeMenu(KUON_MENU__LOAD_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__SET_MENU);
        KnMenuMng_MakeMenu(KUON_MENU__END_SAVE_MENU);
        KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_TITLE);

        Menu_MapTexFree();
        break;

    default:
        for (i = 0; i < KUON_MENU__MENU_NUM; i++)
            KnMenuMng_DeleteMenu(i);
        KnMenuModelMng_ReMakeMdl(KUON_MENU_RELOAD_FLAG_NONE);
        KnMenuMng_ReLoadMenu(KUON_MENU_RELOAD_FLAG_NONE);

        Menu_MapTexFree();
        break;
    }

    return 1;
}

/* derived name */
static int KnMenuMng_DeleteMenu(enum _KUON_MENU__TYPE_EN menu_id)
{
    if (menu_id < 0 || menu_id >= s_KnMenuMng.menu_num)
    {
        return 0;
    }
    if (s_KnMenuMng.pMenuMngList[menu_id])
    {
        if (!MenuMng_Delete(s_KnMenuMng.pMenuMngList[menu_id]))
        {
            return 0;
        }
    }
    MemFree(s_KnMenuMng.pMenuMngList[menu_id]);
    s_KnMenuMng.pMenuMngList[menu_id] = NULL;

    return 1;
}

/* derived name */
static int KnMenuMng_MakeMenu(enum _KUON_MENU__TYPE_EN menu_id)
{
    if (MngState_UpdateExeCheck(&s_KnMenuMng.mng_state) != 1)
    {
        return 0;
    }
    if (menu_id < 0 || menu_id >= s_KnMenuMng.menu_num)
    {
        return 0;
    }
    if (s_KnMenuMng.pMenuMngList[menu_id])
    {
        KnMenuMng_DeleteMenu(menu_id);
    }
    if (!(s_KnMenuMng.pMenuMngList[menu_id] = _MemAlloc(sizeof(struct _MENU_CTRL_MNG_ST))))
    {
        return 0;
    }
    MenuMng_Initialize(s_KnMenuMng.pMenuMngList[menu_id]);
    MenuMng_Init(s_KnMenuMng.pMenuMngList[menu_id], menu_id, (unsigned char *)MENU_PATH);

    return 1;
}

/* derived name */
static void KnMenuMng_SetPadRepeat(void)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        fspad_PadSetRepeat(i, 0, 0xF000, 45, 10);
        fspad_PadSetRepeat(i, 0, 0xF0, 30, 6);
        fspad_PadSetRepeat(i, 0, 0xF00, 30, 6);
    }
}

/* derived name */
static void KnMenuMng_Store(void)
{
    sceVu0FVECTOR col = {0.1f, 0.1f, 0.1f, 1.0f};

    s_KnMenuMng.store_data.game_mode_store = GameSt.GameMode;
    fsvu0_CopyVectorF(s_KnMenuMng.store_data.cam_pos, *GetCameraPos());
    fsvu0_CopyVectorF(s_KnMenuMng.store_data.cam_ang, *GetCameraAng());
    s_KnMenuMng.store_data.cam_fov = lpDrawMng->fov;
    KnMenuMng_SetPadRepeat();
    GetAmbientColor(&s_KnMenuMng.store_data.anb_col);
    SetAmbientColor(col);
    s_KnMenuMng.store_data.AmbRate = GameSt.AmbRate;
    Menu_SettingStore();
    Menu_ClearMemocaMng();
    PadVibAllClear();
    PadUpdate();
}

/* derived name */
static void KnMenuMng_Restore(void)
{
    GameSt.GameMode = s_KnMenuMng.store_data.game_mode_store;
    SetCameraPos(s_KnMenuMng.store_data.cam_pos);
    SetCameraAng(s_KnMenuMng.store_data.cam_ang);
    SetCameraFov(s_KnMenuMng.store_data.cam_fov);
    DrawCalcView();
    SetPadDefaultRepeat();
    SetAmbientColor(s_KnMenuMng.store_data.anb_col);
    SetPointLightOff(0);
    GameSt.AmbRate = s_KnMenuMng.store_data.AmbRate;
    Menu_SetMenuBreakKeyType(MENU__KEY_TTPE__DUMMY);
}

/* derived name */
static void KnMenuMng_SetCallFade(int timer)
{
    if (timer < 2)
    {
        timer = 2;
    }
    SetVagStmFade(0, 3, timer - 1);
    SetVagStmFade(1, 3, timer - 1);
    SetVagStmFade(2, 3, timer - 1);
    SetVagStmFade(3, 3, timer - 1);
    SetVagStmFade(4, 3, timer - 1);
    SetVagStmFade(5, 3, timer - 1);
    SetFadeMng(9, (int[4]){0, 0, 0, 0}, timer, NULL, KnMenuMng_CallBackCallMenu, 0, 0);
}

/* derived name */
static int KnMenuMng_SetCallMenu(enum _KUON_MENU__TYPE_EN menu_id, int timer)
{
    if (s_KnMenuMng.call_mode != KUON_MENU__DMY_MENU)
    {
        return 0;
    }
    s_KnMenuMng.call_mode = menu_id;
    s_KnMenuMng.now_call_mode = menu_id;
    s_KnMenuMng.call_timer = timer;
    KnMenuMng_SetCallFade(s_KnMenuMng.call_timer);
    if (!(s_KnMenuMng.now_call_mode == KUON_MENU__LOAD_MENU ||
          s_KnMenuMng.now_call_mode == KUON_MENU__SET_MENU ||
          s_KnMenuMng.now_call_mode == KUON_MENU__END_SAVE_MENU))
    {
        GameSt.Pause = 2;
    }

    return 1;
}













int KnMenuMng_CallMenu(enum _KUON_MENU__TYPE_EN menu_id, unsigned char *pMenuMng_Open,
                       unsigned int vari)
{


    SetVagStmFade(0, 3, 1);
    SetVagStmFade(1, 3, 1);
    SetVagStmFade(2, 3, 1);
    SetVagStmFade(3, 3, 1);
    SetVagStmFade(4, 3, 1);
    SetVagStmFade(5, 3, 1);

    if (pMenuMng_Open) s_KnMenuMng.now_call_mode = menu_id;
    return KnMenuMng_CallMenu_(menu_id, pMenuMng_Open);
}

/* derived name */
static float MenuCtrl_GetCalA(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng)
{
    return pMenuCtrlMng->MenuCtrlData.colA;
}

static int KnMenuMng_CallMenu_(enum _KUON_MENU__TYPE_EN menu_id, unsigned char *pMenuMng_Open)
{







    if (menu_id == KUON_MENU__END_SAVE_MENU)
    {
        Menu_SetEndSave(1);
    }
    else
    {
        Menu_SetEndSave(0);
    }

    if (menu_id < 0 || menu_id >= s_KnMenuMng.menu_num)
    {

        return 0;
    }

    if (!MenuMng_GetTexId(s_KnMenuMng.pMenuMngList[menu_id])) return 0;
    if (!MenuMng_PlayMenu(s_KnMenuMng.pMenuMngList[menu_id], (struct _MENU_MNG_ST *)pMenuMng_Open)) return 0;

    Menu_SetUnLoaded();
    Menu_SetUnSaved();


    if (GameSt.GameMode != GAME_MODE_MENU) KnMenuMng_Store();


    GameSt.GameMode = GAME_MODE_MENU;

    return 1;

}


int KnMenuMng_GetCursorId(enum _KUON_MENU__TYPE_EN menu_id, int ctrl)
{
    KnMenuMng_MenuIdCtrlIdCheck(menu_id, ctrl);


    if (MngState_UpdateExeCheck(&s_KnMenuMng.mng_state) != 1)
        return 0;




    return MenuMng_GetCursorId(s_KnMenuMng.pMenuMngList[menu_id], ctrl);
}

int KnMenuMng_CheckCtrlPlay(enum _KUON_MENU__TYPE_EN menu_id, int ctrl)
{


    KnMenuMng_MenuIdCtrlIdCheck(menu_id, ctrl);
    if (MngState_UpdateExeCheck(&s_KnMenuMng.mng_state) != 1)
        return 0;



    return MenuMng_CheckCtrlPlay(s_KnMenuMng.pMenuMngList[menu_id], ctrl);
}

int KnMenuMng_CheckCtrlPlayWait(enum _KUON_MENU__TYPE_EN menu_id, int ctrl)
{


    KnMenuMng_MenuIdCtrlIdCheck(menu_id, ctrl);
    if (MngState_UpdateExeCheck(&s_KnMenuMng.mng_state) != 1)
        return 0;



    return MenuMng_CheckCtrlPlayWait(s_KnMenuMng.pMenuMngList[menu_id], ctrl);
}


float KnMenuMng_GetCtrlCalA(enum _KUON_MENU__TYPE_EN menu_id, int ctrl)
{
    KnMenuMng_MenuIdCtrlIdCheck(menu_id, ctrl);
    return MenuCtrl_GetCalA(&s_KnMenuMng.pMenuMngList[menu_id]->pMenuCtrlMng[ctrl]);
}


void KnMenuMng_SetForceChangeCursorId(enum _KUON_MENU__TYPE_EN menu_id, int ctrl, int id)
{
    KnMenuMng_MenuIdCtrlIdCheck(menu_id, ctrl);
    MenuCtrlMng_SetForceChangeCursorId(&s_KnMenuMng.pMenuMngList[menu_id]->pMenuCtrlMng[ctrl], id);
}


int KnMenuMng_CallSave(void)
{
    if (GameSt.GameMode != GAME_MODE_MENU)
        return KnMenuMng_CallMenu(KUON_MENU__SAVE_MENU, NULL, 0);
    return 0;
}


sceVu0FVECTOR *KnMenuMng_GetDrawPos(enum _KUON_MENU__TYPE_EN menu_id, int ctrl, int item)
{
    KnMenuMng_MenuIdCtrlIdCheck(menu_id, ctrl);
    return MenuMng_GetDrawPos(s_KnMenuMng.pMenuMngList[menu_id], ctrl, item);
}

/* derived name */
static void KnMenuMng_EndSound(int fade_off)
{
    SetVagStmFade(0, 2, 10);
    SetVagStmFade(1, 2, 10);
    SetVagStmFade(2, 2, 10);
    SetVagStmFade(3, 2, 10);
    SetVagStmFade(4, 2, 10);
    SetVagStmFade(5, 2, 10);
    if (!fade_off)
    {
        SetFadeMng(11, (int[4]){0, 0, 0, 0}, 10, NULL, NULL, 0, 0);
    }
}




































































static void KnMenuMng_CallBackCallMenu(void)
{
    if (KnMenuMng_CallMenu_(s_KnMenuMng.call_mode, NULL))
    {




        s_KnMenuMng.call_mode = KUON_MENU__DMY_MENU;


        GameSt.Pause = 0;
    }
}

int KnMenuMng_GetPlayMenu_All(void)
{
    int i;

    for (i = 0; i < KUON_MENU__MENU_NUM; i++)
        if (KnMenuMng_GetPlayMenu(i)) return 1;
    return 0;
}
int KnMenuMng_GetPlayMenu(enum _KUON_MENU__TYPE_EN menu_id)
{
    if (s_KnMenuMng.pMenuMngList[menu_id] && s_KnMenuMng.pMenuMngList[menu_id]->now_ctrl_node >= 0)
        return 1;
    if (s_KnMenuMng.call_mode == menu_id)
        return 2;

    return 0;
}

int KnMenuMng_MenuIdCtrlIdCheck(enum _KUON_MENU__TYPE_EN menu_id, int ctrl)
{
    /* The cases and the switch on ctrl are derived: a switch emptied of its work leaves no bytes. */
    switch (menu_id)
    {
    case KUON_MENU__TEST_MENU:
        break;
    case KUON_MENU__TITLE_MENU:
        break;
    case KUON_MENU__START_MENU:
        break;
    case KUON_MENU__MAIN_MENU:
        switch (ctrl)
        {
        case 0:
            break;
        }
        break;
    case KUON_MENU__SAVE_MENU:
        break;
    case KUON_MENU__LOAD_MENU:
        break;
    case KUON_MENU__MAP_MENU:
        break;
    case KUON_MENU__ITEM_MENU:
        break;
    case KUON_MENU__MSG_MENU:
        break;
    case KUON_MENU__SET_MENU:
        break;
    case KUON_MENU__END_SAVE_MENU:
        break;
    case KUON_MENU__DEAD_MENU:
        break;
    }














    return 0;
}
