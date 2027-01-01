#include "Game.h"
#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "Damage.h"
#include "Debug.h"
#include "DepthAlpha.h"
#include "Dizzy.h"
#include "Drama.h"
#include "Draw.h"
#include "DrawMng.h"
#include "DrawOT.h"
#include "Dss.h"
#include "Ene.h"
#include "EtcEvent.h"
#include "Event.h"
#include "Fade.h"
#include "File.h"
#include "Filter.h"
#include "Font.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "FsFont.h"
#include "Hmd.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Load.h"
#include "Main.h"
#include "Map.h"
#include "MenuTD.h"
#include "Mirror.h"
#include "Model.h"
#include "MovePath.h"
#include "My.h"
#include "Object.h"
#include "Pad.h"
#include "Peep.h"
#include "PointLight.h"
#include "Riddle.h"
#include "SandEffect.h"
#include "Scene.h"
#include "Script.h"
#include "Sound/Snd.h"
#include "Sound/SndSq.h"
#include "Sound/VagStm.h"
#include "Spirit.h"
#include "Sprite.h"
#include "Tex.h"
#include "TexEffect.h"
#include "TmpMenu.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/stddef.h"
#include "sfx/Sfx.h"
#include "sfx/SfxPostEffect.h"

#define FRAME_SEC 0.0166666f /* derived name */

static void *lpGameTexList;

static void DrawGamePause(void);












void InitGameData(void)
{

    SetObjFunc();


    InitLightMat();







    DssInit();


    InitDamageMng();


    InitPointLight();


    InitEneSave();


    InitDramaMng();


    SfxPostEffect_Initialize();








    InitHitLine();


    InitMovePath();


    InitSpiritMng();
}






void InitGameDataAfterLoad(void)
{





























    FECard_Initialize();

    SetLoadCamReserve(0xFFFF);
}






void LoadGameTexture(void)
{
    ReadTexList("tex/game.tex", &lpGameTexList, FILETYPE_GAME_TEX, 0);
}




















void ResetGameData(void)
{


    GameSt.ControlMode = 0;
    GameSt.Pause = 0;


    ResetDebug();


    InitPointLight();


    InitTextureScroll();



    SetMapModel();



    SND_SqPlay(0, 0);
    SND_SqFadeStart(0, 2);
    SND_SqPlay(1, 1);
    SND_SqFadeStart(1, 2);
    SND_SqPlay(2, 2);
    SND_SqFadeStart(2, 2);
    SND_SqPlay(3, 3);
    SND_SqFadeStart(3, 2);


#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
    GameSt.LastLanguage = GameSt.VoiceLanguage;
#endif



    InitMirror();


    InitCamera();


    InitSandEffect();



    MyReset(&MdlMng[MDLMNG_MY]);
    StabilizeMyCloth();



    InitObjFunc();


    InitBlast();


    InitDizzyFilter();



    InitGlareFilter();



    InitTVEffect();


    KnMsgMng_MsgAllClear();


    TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, TMP_MENU__UDDRAW_ORDER__OFF_FORCE);



    KnMenuMng_Crean();




    Menu_TD_Init();



    SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);


    GameSt.EnePause = 0;


    GameSt.PeepMask = 0;


    if (GameSt.sceneNo == 9 && !CheckEventFlag(1119)) {
        SetDramaData();
        SetEventFlag(1119);
    }
    else if (GameSt.sceneNo == 23 && !CheckEventFlag(216)) {
        SetDramaData();
        SetEventFlag(216);
    }
    else if (GameSt.PlayerId == 0 && GameSt.sceneNo == 33 && !CheckEventFlag(1088)) {
        SetDramaData();
        SetEventFlag(1088);
    }
    else if (GameSt.sceneNo == 36 && !CheckEventFlag(1007)) {
        SetDramaData();
        SetEventFlag(1007);
    }
    else if (GameSt.sceneNo == 37) {
        SetDramaData();
    }
    else if (GameSt.sceneNo == 71 && CheckEventFlag(272)) {
        SetDramaData();
    }
    else if (GameSt.sceneNo == 78 && !CheckEventFlag(324)) {
        SetDramaData();
        SetEventFlag(324);
    }
    else if (GameSt.sceneNo == 82 && !CheckEventFlag(323)) {
        SetDramaData();
        SetEventFlag(323);
    }
    else if (GameSt.PlayerId == 2 && GameSt.sceneNo == 87 && !CheckEventFlag(484)) {
        SetDramaData();
        SetEventFlag(484);
    }
    else if (GameSt.sceneNo == 90) {
        SetDramaData();
        SetEventFlag(1119);
    }
}






int GameLoop(void)
{
    struct _mdlmng *lpMdlMng;
    int GameLoopRet = 0;
    CAM_INFO *lpCamInfo;
    while (1) {
        ClearTime();
        GameSt.SystemCounter++;


        GameSt.GameModePrev = GameSt.GameMode;






        SetPcrtc();


        KickMdlPacket();


        PadControl();


        FileBackReadControl();



        CheckMyEquipUpdate();


        UpdateTextureScroll();


        ClearDrawOT();







        CheckTVEffect();

        switch (GameSt.GameMode) {
        case GAME_MODE_GAME:





            UpdateCamera();


            DrawCalcView();


            DamageProc();





            MyPlay(&MdlMng[MDLMNG_MY]);




            EnePlayAll();




            ObjPlayAll();




            ScriptProc();




            PlayEventFunc();




            CheckSaveEvent();



            KnMsgMng_Update();





            KnMenuMng_Update(1);



            Menu_TD_Update();




            CsMngUpdate();




            TmpMenuMng_Update(&g_TmpMenuMng);

            for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[MDLMNG_MAX]; lpMdlMng++) {
                if (lpMdlMng->bUse) {

                    PlayMi3(lpMdlMng);

                    SetDrawOTModel(lpMdlMng, lpMdlMng->Pos, lpMdlMng->Priority); }
            }



            UpdateMapSfx();
            if (!GameSt.Pause && !Menu_TD_IsPlay()) SFX_Action(FRAME_SEC);




            SfxPostEffect_Action(FRAME_SEC);


            EtcEventMng_EneExtGeneEvent_Update(&g_EtcEventMng);




            CsMngDraw();





            UpdatePointLight();



            break;




        case GAME_MODE_DRAMA:
            PlayDrama();

            ObjPlayAll();

            ScriptProc();


            if (GetDramaFreeFlag()) {
                lpCamInfo = GetGameCamInfo();

                SetCamEnv(lpCamInfo, lpCamInfo->nowIndex);
                UpdateCamera();
            }


            DrawCalcView();


            KnMsgMng_Update();


            KnMenuMng_Update(1);


            for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[MDLMNG_MAX]; lpMdlMng++) {
                if (lpMdlMng->bUse)
                    if (CheckDramaDrawModel(lpMdlMng)) {

                        if (!CheckDramaGameOver()) PlayMi3(lpMdlMng);

                        SetDrawOTModel(lpMdlMng, lpMdlMng->Pos, lpMdlMng->Priority); }
            }



            UpdateMapSfx();
            if (!GameSt.Pause && !Menu_TD_IsPlay()) SFX_Action(FRAME_SEC);




            SfxPostEffect_Action(FRAME_SEC);
            break;
        case GAME_MODE_MENU:





            KnMenuMng_Update(1);


            Menu_TD_Update();


            CsMngUpdate();
            break;





        case GAME_MODE_RIDDLE:
            UpdateCamera();

            DrawCalcView();


            KnMsgMng_Update();


            Menu_TD_Update();


            PlayRiddle();


            for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[MDLMNG_MAX]; lpMdlMng++) {
                if (lpMdlMng->bUse)
                    if (CheckRiddleDrawModel(lpMdlMng)) {

                        PlayMi3(lpMdlMng);

                        SetDrawOTModel(lpMdlMng, lpMdlMng->Pos, lpMdlMng->Priority); }
            }
            break;
        }

        switch (GameSt.GameMode) {
        case GAME_MODE_MENU:

            UpdateMapSe();
            SND_Update();









            KnMenuMng_Draw();



            Menu_TD_Draw();






            DrawBrightnessFilter();


            UpdateFadeMng();
            break;

        default:
            if (!GameSt.Pause && !Menu_TD_IsPlay()) FECard_Action(FRAME_SEC);




            UpdateMapSe();
            SND_Update();




            SFX_Draw();




            DrawByOT();




            SFX_DrawAfterOT();












            DrawGlareFilter();


            DrawBrightnessFilter();


            DrawFrameFilter();




            DrawDizzyFilter();
            DrawGameOver();




            DrawPhantomFilter();


            DrawBlurFilter();


            SfxPostEffect_Draw();


            DrawPeepHole();

            if (GameSt.NegaPosi) DrawNegaPosiFilter();


            if (GameSt.FadedTest) MakeFadedFilter();







            FECard_Draw();




            DrawDizzyMask();


            if (GameSt.FadedTest) DrawFadedFilter();


            TmpMenuMng_Draw(&g_TmpMenuMng);



            KnMenuMng_Draw();


            Menu_TD_Draw();







            KnMsgMng_Draw();


            UpdateBlast();






            UpdateFadeMng();


            DrawGamePause();


            if (GameSt.DepthTest) DrawDepthOfField();
            break; }
        while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
            ;













        DrawTVEffect();




        DrawSynch();

        lpDrawMng->frameTime = GetTime();

        FlushCache(0);


        CheckDramaFreeFlag();


        CheckRiddleFree();


        if (CheckSceneLoad()) {

            if (GameSt.LoadStart) GameLoopRet = 2;
            break;
        }


        if ((GameLoopRet = CheckResetPad()) != 0) {
            GameLoopRet = 1;
            break;
        }










        if (CheckGoToTitleFlag()) {
            GameLoopRet = 1;
            break;
        }







        if (CheckGoToEndingFlag()) {
            GameLoopRet = 3;
            break;
        }
    }


    PadVibAllClear();
    PadUpdate();


    SetVagStmFade(0, 1, 30);
    SetVagStmFade(1, 1, 30);
    SetVagStmFade(2, 1, 30);
    SetVagStmFade(3, 1, 30);
    SetVagStmFade(4, 1, 30);
    SetVagStmFade(5, 1, 30);


    CheckFreeDramaData();

    CheckFreeRiddleData();


    EtcEventMng_EneExtGeneEvent_End(&g_EtcEventMng);


    FECard_Enable_Draw(1);


    FreeSandEffect();


    Menu_TD_Init();

    return GameLoopRet;
}






void *GetGameTexList(void)
{
    return lpGameTexList;
}






static void DrawGamePause(void)
{
    unsigned short *lpMsg;
    SPRITE SpData;
    sceVu0IVECTOR Col = {0, 0, 0, 64};


    if (GameSt.Pause == 1) {




        SetSprite(&SpData, -256, -224, 512, 448, Col, 0, 0);
        lpMdlPacketMem = MakeSpritePacketUseSpr(&SpData, lpMdlPacketMem);

        FontDrawBegin(0);
        SetFontColor((FONT_COLOR){127, 127, 127, 127});
        FsFontSetScale(1.5f, 1.5f);
        if ((lpMsg = (unsigned short *)KnMsgMng_GetMapNameMsg()) != NULL) {
            float w, h;
            FsFontGetSize(&w, &h, lpMsg, 0);
            FontPrintXY((512.0f - w) * 0.5f, 150.0f, (char *)lpMsg);
        }
        FsFontSetScale(0.8f, 0.8f);
        if ((lpMsg = (unsigned short *)KnMsgMng_GetMsgStr(120034)) != NULL) {
            float w, h;
            FsFontGetSize(&w, &h, lpMsg, 0);
            FontPrintXY((512.0f - w) * 0.5f, 210.0f, (char *)lpMsg);
        }
        FontDrawEnd();
    }









}
