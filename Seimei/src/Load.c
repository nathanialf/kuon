#include "Load.h"
#include "Debug.h"
#include "Draw.h"
#include "Fade.h"
#include "File.h"
#include "Filter.h"
#include "Font.h"
#include "FsFont.h"
#include "Game.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MGLoad.h"
#include "Model.h"
#include "My.h"
#include "Packet.h"
#include "Pad.h"
#include "Param.h"
#include "Scene.h"
#include "Sound/Sec.h"
#include "Sound/Snd.h"
#include "Sprite.h"
#include "Tex.h"
#include "TmpMenu.h"
#include "Vram.h"
#include "sfx/Sfx.h"
#include "sce/stddef.h"
#include "sce/stdio.h"

static unsigned char LoadingTm2Buffer[2][263200] __attribute__((aligned(16)));
static char LoadingFileName[32];
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static int LoadMenuIndex = 0;
static TM2_PICTURE *lpLoading1Tm2 = (TM2_PICTURE *)LoadingTm2Buffer[0];
static TM2_PICTURE *lpLoading2Tm2 = (TM2_PICTURE *)LoadingTm2Buffer[1];

/* The scene and camera each player's story starts at. */
static int LoadSceneAndCamera[3][2] = {
    {36, 0},
    {90, 0},
    {87, 0},
};

/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static int LoadDefaultCamera[100] = {0};

static void DrawLoading(void);
static void DrawMapTitle(unsigned short MoveFontRange);






















































































































































































void LoadPrevGameLoop(int argc, char **argv)
{



    InitMyEquip();


    ReadMyMdl();
    SND_SecLoadPlayer(GameSt.PlayerId + 1);



    KnMenuMng_ReLoadMenu(KUON_MENU_RELOAD_FLAG_GAME);

}






void FreePrevGameLoop(void)
{



    KnMenuMng_ReMakeMenu(KUON_MENU__MAKE_NONE);


    FreeAllMyEquip();
    MyFree();
    SND_SecRemovePlayer();


    KnMsgMng_MsgAllClear();

    TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, TMP_MENU__UDDRAW_ORDER__OFF_FORCE);
}






void LoadPrevTitleLoop(int argc, char **argv)
{
    static int Load = 0;



    if (!Load) {

        ReadEneParam();


        LoadDebugParam();


        LoadGameTexture();












        Load = 1;
    }
}





























void FreePrevTitleLoop(void)
{
    SFX_DeleteAll(1);
}






void LoadMiniGameData(int argc, char **argv)
{















    MGLoadTexture();

    MGLoadModel();

    SND_SecLoadMap(1000);
}






void FreeMiniGameData(void)
{

    MGFreeTexture();

    MGFreeModel();

    SND_SecRemoveMap();
}






























































void SetInitLoadScene(int argc, char **argv)
{





























    SetSceneLoad(LoadSceneAndCamera[GameSt.PlayerId][0], LoadSceneAndCamera[GameSt.PlayerId][1]);
}

/* The link removed this function.  The debug information's order of the file's variables has a use of
   lpPadData here.  Name, member and the form of the statement are derived; the rest of its text is not
   known. */
void LoadMenuLoop(void) /* derived name */
{
    lpPadData[0]->edge.set = 0;


}























































































































































































































































































void LoadLoadingTexture(void)
{
    int TextureNo;





    if (GameSt.sceneNo == 90 || GameSt.sceneNo == 41 || GameSt.sceneNo == 36 || GameSt.GameMode == GAME_MODE_MINIGAME)
        TextureNo = 0;
    else if (GameSt.sceneNo >= 81) TextureNo = 7;
    else if (GameSt.sceneNo >= 71) TextureNo = 6;
    else if (GameSt.sceneNo >= 51) TextureNo = 5;
    else if (GameSt.sceneNo >= 40) TextureNo = 4;
    else if (GameSt.sceneNo >= 31) TextureNo = 3;
    else if (GameSt.sceneNo >= 21) TextureNo = 2;
    else TextureNo = 0;

#ifdef VERSION_PAL
    switch (GameSt.TextLanguage)
    {
    case TEXT_FRENCH:
        sprintf(LoadingFileName, "tex/load/F/load%03dF.tm2", TextureNo);
        break;
    case TEXT_GERMAN:
        sprintf(LoadingFileName, "tex/load/G/load%03dG.tm2", TextureNo);
        break;
    default:
        sprintf(LoadingFileName, "tex/load/load%03d.tm2", TextureNo);
        break;
    }
#else
    sprintf(LoadingFileName, "tex/load/load%03d.tm2", TextureNo);
#endif











    while (!FileRead(LoadingFileName, sizeof(LoadingTm2Buffer[0]), (unsigned char **)&lpLoading1Tm2,
                     1, -1, FILETYPE_LOAD_TEX, 0))
        ;
    lpLoading1Tm2->tex0.CLD = 1;
    SetTm2Data(NULL, lpLoading1Tm2, LoadingFileName);
    ResetVramAddr();


    if (!lpLoading2Tm2->size) { while (!FileRead("tex/load/load001.tm2", sizeof(LoadingTm2Buffer[1]), (unsigned char **)&lpLoading2Tm2, 1, -1, FILETYPE_LOAD_TEX, 0))
            ;
        lpLoading2Tm2->tex0.CLD = 1;
    }
    SetTm2Data(NULL, lpLoading2Tm2, "tex/load/load001.tm2");
    ResetVramAddr();





}






void FreeLoadingTexture(void)
{
    TEX_MNG *lpTexMng;


    lpTexMng = GetTexMngByName(NULL, LoadingFileName);
    if (lpTexMng) lpTexMng->bUse = 0;
    lpTexMng = GetTexMngByName(NULL, "tex/load/load001.tm2");
    if (lpTexMng) lpTexMng->bUse = 0;










}






void LoadingLoop(void)
{
    unsigned int State = 1;
    unsigned short MoveFontRange = 200;





    SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);


    do {
        KickMdlPacket();

        switch (State) {
        case 1:
            if (CheckFadeEnd()) State = 2;
            break;
        case 2:
            if (!FileCheckAsyncBusy()) {
                SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
                State = 3;
            }
            break;
        case 3:
            if (CheckFadeEnd()) {
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
                State = 0;
            }
            break;
        }


        PadUpdate();


        DrawLoading();


        DrawBrightnessFilter();


        if (GameSt.GameMode != GAME_MODE_MINIGAME) {
            DrawMapTitle(MoveFontRange);
            if (MoveFontRange > 2) MoveFontRange -= 2;
            else MoveFontRange = 0;
        }


        UpdateFadeMng();


        FileBackReadControl();







        SND_Update();










        DrawSynch();
    } while (State);
    InitFadeControl();
}






static void DrawLoading(void)
{
    SPRITE SpriteData;
    TEX_MNG *lpTexMng;
    int w, h;
    sceVu0IVECTOR col = {128, 128, 128, 128};
    unsigned int *lpPacket = lpMdlPacketMem;
    static float Scroll = 0.0f;


    *lpPacket++ = DMA_CNT(2);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(2);

    *lpPacket++ = GIF_EOP(1);
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_CLAMP_1;

    lpTexMng = GetTexMngByName(NULL, LoadingFileName);
    w = 1 << lpTexMng->lpTm2->tex0.TW;
    h = 1 << lpTexMng->lpTm2->tex0.TH;
    SetSprite(&SpriteData, -w / 2, -h / 2, w, h, col, lpTexMng->id, 0);
    lpPacket = MakeTexPacket(lpPacket, lpTexMng);
    lpPacket = MakeSpritePacketUseSpr(&SpriteData, lpPacket);

    col[3] = 64;
    Scroll += 0.001f;
    if (Scroll >= 1.0f) Scroll = 0.0f;

    lpTexMng = GetTexMngByName(NULL, "tex/load/load001.tm2");
    w = 1 << lpTexMng->lpTm2->tex0.TW;
    h = 1 << lpTexMng->lpTm2->tex0.TH;
    SetSprite(&SpriteData, -w / 2, -h / 2, w, h, col, lpTexMng->id, 1);
    lpPacket = MakeTexPacket(lpPacket, lpTexMng);
    SpriteData.Alpha = 2;
    SpriteData.st[0][0] += Scroll;
    SpriteData.st[0][1] -= Scroll;
    SpriteData.st[3][0] += Scroll;
    SpriteData.st[3][1] -= Scroll;
    lpPacket = MakeSpritePacketUseSpr(&SpriteData, lpPacket);

    lpMdlPacketMem = lpPacket;
}






static void DrawMapTitle(unsigned short MoveFontRange)
{
    unsigned short *lpMsg;
    FONT_COLOR Color = {127, 127, 127, 127};
    FONT_COLOR Shadow = {0, 0, 0, 127};
    unsigned char Alpha = MoveFontRange / 2;
    float w, h;















    if (Alpha < 127) {



        FontDrawBegin(0);
        FsFontSetScale(1.5f, 1.5f);
        Color.a = Shadow.a = 127 - Alpha;

        FsFontSetPiecesParam(2, MoveFontRange);
        if ((lpMsg = (unsigned short *)KnMsgMng_GetMapNameMsg()) != NULL) {

            FsFontGetSize(&w, &h, lpMsg, 0);
            SetFontColor(Shadow);
            FsFontSetDisableColor();
            FontPrintXY((512.0f - w) * 0.5f + 2.0f, 182.0f, (char *)lpMsg);
            FsFontSetEnableColor();
            SetFontColor(Color);
            FontPrintXY((512.0f - w) * 0.5f, 180.0f, (char *)lpMsg);
        }
        Color.a = 127;
        SetFontColor(Color);
        FsFontSetPiecesParam(0, 0);
        FontDrawEnd();
    } }
