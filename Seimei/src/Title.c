#include "Title.h"
#include "Anim.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Fade.h"
#include "File.h"
#include "Filter.h"
#include "Font.h"
#include "FsFont.h"
#include "FsFontRect.h"
#include "Game.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Memory.h"
#include "MemoryCard.h"
#include "Model.h"
#include "Movie.h"
#include "My.h"
#include "Packet.h"
#include "Pad.h"
#include "PointLight.h"
#include "Scene.h"
#include "Sound/Snd.h"
#include "Sound/SndVoice.h"
#include "Sound/VagStm.h"
#include "Sprite.h"
#include "Tex.h"
#include "fslibpa2.h"
#include "menu/KnMenuWind.h"
#include "menu/KuonMenu.h"
#include "menu/menu_util.h"
#ifdef VERSION_PAL
#include "sce/eeregs.h"
#include "sce/libgraph.h"
#endif
#include "sce/math.h"
#include "sce/stdio.h"
#include "sce/stdlib.h"
#include "sce/string.h"
#include "util.h"

#define PI 3.14159265f                     /* derived name */
#define ABS(x) (((x) < 0.0f) ? -(x) : (x)) /* derived name */
#define DEG2RAD(x) ((x) / 180.0f * PI)     /* derived name */

/* TitleMng's State. Derived names. */
#define TITLE_LOGO1_IN 0
#define TITLE_LOGO1 1
#define TITLE_LOGO1_OUT 2
#ifdef VERSION_JPN
#define TITLE_LOGO3_IN 3
#define TITLE_LOGO3 4
#define TITLE_LOGO3_OUT 5
#define TITLE_IN 9
#define TITLE_START 10
#define TITLE_OUT 11
#define TITLE_SELECT_IN 12
#define TITLE_SELECT 13
#define TITLE_SELECT_OUT 14
#define TITLE_LOAD_MENU 15
#define TITLE_OPTION_MENU 16
#define TITLE_END_SAVE_MENU 17
#define TITLE_CHAPTER_IN 21
#define TITLE_CHAPTER 22
#define TITLE_CHAPTER_OUT 23
#define TITLE_MODE_IN 24
#define TITLE_MODE 25
#define TITLE_MODE_YESNO 26
#define TITLE_MODE_OUT 27
#define TITLE_BRIGHTNESS_IN 28
#define TITLE_BRIGHTNESS 29
#define TITLE_BRIGHTNESS_YESNO 30
#define TITLE_BRIGHTNESS_OUT 31
#define TITLE_STORY_IN 32
#define TITLE_STORY 33
#define TITLE_STORY_OUT 34
#define TITLE_SAVED_IN 35
#define TITLE_SAVED 36
#define TITLE_SAVED_OUT 37
#define TITLE_CARD_CHECK 38
#define TITLE_CARD_CHECK_WAIT 39
#define TITLE_CARD_SYSTEM_WAIT 40
#define TITLE_CARD_YESNO 41
#define TITLE_CLEAR_CHECK 42
#define TITLE_CLEAR_CHECK_WAIT 43
#define TITLE_CLEAR_SYSTEM_WAIT 44
#define TITLE_FILE_WAIT 46
#define TITLE_END 47
#else
#define TITLE_LOGO2_IN 3
#define TITLE_LOGO2 4
#define TITLE_LOGO2_OUT 5
#define TITLE_LOGO3_IN 6
#define TITLE_LOGO3 7
#define TITLE_LOGO3_OUT 8
#define TITLE_IN 12
#define TITLE_START 13
#define TITLE_OUT 14
#define TITLE_SELECT_IN 15
#define TITLE_SELECT 16
#define TITLE_SELECT_OUT 17
#define TITLE_LOAD_MENU 18
#define TITLE_OPTION_MENU 19
#define TITLE_END_SAVE_MENU 20
#define TITLE_CHAPTER_IN 24
#define TITLE_CHAPTER 25
#define TITLE_CHAPTER_OUT 26
#define TITLE_MODE_IN 27
#define TITLE_MODE 28
#define TITLE_MODE_YESNO 29
#define TITLE_MODE_OUT 30
#define TITLE_BRIGHTNESS_IN 31
#define TITLE_BRIGHTNESS 32
#define TITLE_BRIGHTNESS_YESNO 33
#define TITLE_BRIGHTNESS_OUT 34
#define TITLE_STORY_IN 35
#define TITLE_STORY 36
#define TITLE_STORY_OUT 37
#define TITLE_SAVED_IN 38
#define TITLE_SAVED 39
#define TITLE_SAVED_OUT 40
#define TITLE_CARD_CHECK 41
#define TITLE_CARD_CHECK_WAIT 42
#define TITLE_CARD_SYSTEM_WAIT 43
#define TITLE_CARD_YESNO 44
#define TITLE_CLEAR_CHECK 45
#define TITLE_CLEAR_CHECK_WAIT 46
#define TITLE_CLEAR_SYSTEM_WAIT 47
#define TITLE_FILE_WAIT 49
#define TITLE_END 50
#endif

/* Where a picture is drawn and what part of its texture it is. */
typedef struct {
    short x;
    short y;
    short w;
    short h;
    short u;
    short v;
    unsigned char Mode;
    unsigned char unused[3];
} TEXPOS; /* derived name */

typedef struct {
    short X;
    short Y;
    int MsgID;
} TITLE_MESSAGE; /* derived name */

/* A place of the title's menu, for each of its three pictures. */
typedef struct {
    short Pos[3][2];
    float Scale;
    unsigned char Alpha;
} CURSOR_INFO; /* derived name */

typedef struct {
    unsigned char State;
    unsigned char NextState;
    short Counter;
    unsigned char TitleNo;
    unsigned char BGMStart;
    unsigned char Select;
    unsigned char Port;
    unsigned char MaxChapter;
    unsigned char MaxLevel[3];
    unsigned char MaxEquip;
    unsigned char MaxPenance;
    unsigned char SelectMode;
    unsigned char MoviePlay;
    unsigned char Flicker;
    unsigned char LogoAlpha;
    unsigned char StartAlpha;
    unsigned char SelectFlag;
    float SelectRate;
    float SelectAlpha;
    float ChapterScale[3];
    unsigned char ChapterAlpha[3];
    unsigned char ChapterShadow[3];
    unsigned char ChapterLight[3];
    unsigned char MaruAlpha;
    unsigned char LoadModel;
    unsigned char YesNo;
    unsigned char MsgNo;
#ifdef VERSION_PAL
    unsigned char DemoPlay; /* derived name */
    unsigned char unused[2];
#else
    unsigned char unused[3];
#endif
    float WinkRate;
} TITLE_MNG; /* derived name */

/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static int EasyTitleIndex = 0;
#ifdef VERSION_PAL
/* The lines of the story by GameSt.TextLanguage. */
static unsigned char StoryLineNum[3] = {26, 26, 16}; /* derived name */
#endif
static int MemoryCardCheck = 1;
static int BrightnessSet = 0;
static char BrightnessBK = 0;
static unsigned char MiniGameReturn = 0;
#ifdef VERSION_PAL
static unsigned char TitleLanguageSet = 1; /* derived name */
#endif

#ifdef VERSION_JPN
static TEXPOS TexPosInfo[99] = {
#else
static TEXPOS TexPosInfo[119] = {
#endif
#include "Title/TexPosInfo.inc"
};

#ifdef VERSION_JPN
static TITLE_MESSAGE TitleMessageInfo[63] = {
#elif defined(VERSION_KOR)
static TITLE_MESSAGE TitleMessageInfo[78] = {
#else
static TITLE_MESSAGE TitleMessageInfo[65] = {
#endif
#include "Title/TitleMessageInfo.inc"
};

static CURSOR_INFO CursorInfo[5] = {
#ifdef VERSION_JPN
    {{{338, 151}, {423, 62}, {317, 58}}, 0.81f, 0},
    {{{409, 135}, {473, 82}, {377, 80}}, 0.81f, 64},
    {{{480, 119}, {523, 102}, {437, 102}}, 1.0f, 128},
    {{{540, 140}, {563, 125}, {497, 87}}, 0.81f, 64},
    {{{600, 161}, {603, 148}, {557, 72}}, 0.81f, 0},
#elif defined(VERSION_KOR)
    {{{475, 96}, {438, 33}, {480, 84}}, 0.81f, 0},
    {{{465, 120}, {445, 55}, {449, 127}}, 0.81f, 64},
    {{{446, 167}, {458, 99}, {426, 170}}, 1.0f, 128},
    {{{471, 220}, {484, 148}, {411, 213}}, 0.81f, 64},
    {{{484, 247}, {497, 173}, {404, 256}}, 0.81f, 0},
#else
    {{{475, 96}, {438, 33}, {480, 84}}, 0.81f, 0},
    {{{458, 120}, {433, 56}, {442, 127}}, 0.81f, 64},
    {{{437, 167}, {440, 99}, {416, 170}}, 1.0f, 128},
    {{{464, 220}, {472, 149}, {404, 213}}, 0.81f, 64},
    {{{484, 247}, {497, 173}, {404, 256}}, 0.81f, 0},
#endif
};

static void *lpTitleTexList[3];
static TITLE_MNG TitleMng;

#ifdef VERSION_PAL
static void SetTitleLanguage(unsigned char Language);
#endif
static void TitleControl(void);
static void CheckMCResult(void);
static void UpdateChapterCursor(void);
static void TitleDraw(void);
static unsigned int *DrawSelectCursor(unsigned int *lpPacket, TEX_MNG *lpTexMng, int Cursor);
static unsigned int *DrawTexture(unsigned int *lpPacket, TEX_MNG *lpTexMng, TEXPOS *lpTexPos,
                                 float Scale, unsigned char Alpha, unsigned short Mode);
static unsigned int *DrawFullTexture(unsigned int *lpPacket, TEX_MNG *lpTexMng);
static unsigned int *DrawBlackSprite(unsigned int *lpPacket);
static void DrawMessage(int MsgInfoNo);
static void LoadTitleModel(void);
static void SetCharaPos(int Mode);
static void FreeTitleModel(void);
static void DrawTitleModel(void);
static void SetPointLight(int Type);
static void SetScreenPointLight(int Type, TEXPOS *lpTexPos);
static int CheckSkip(void);
static int CheckDecide(void);
static int CheckCancel(void);
static int CheckStart(void);
#ifdef VERSION_PAL
static int DecideLanguage(PADDATA *lpPad);
static int DecideDisplay(PADDATA *lpPad);
static void DrawSelectLanguage(void);
static void DrawSelectDisplay(void);
static void DrawDisplay(void);
static void DrawSelectString(unsigned char *lpString, float Y);
#endif
/* Where the groups of pictures start in TexPosInfo. Derived names. */
#ifdef VERSION_PAL
#define TEXPOS_TITLE(n) (1 + (n))
#define TEXPOS_MODE(n) (52 + (n))
#define TEXPOS_MENU(n) (86 + (n))
#elif defined(VERSION_JPN)
#define TEXPOS_TITLE(n) (n)
#define TEXPOS_MODE(n) (47 + (n))
#define TEXPOS_MENU(n) (66 + (n))
#else
#define TEXPOS_TITLE(n) (1 + (n))
#define TEXPOS_MODE(n) (58 + (n))
#define TEXPOS_MENU(n) (86 + (n))
#endif






































































































































































































































































































































































































































































































































#ifdef VERSION_PAL
/* The places of the pictures that are not the same in French and German. */
static void SetTitleLanguage(unsigned char Language) /* derived name */
{
    TEXPOS *lpTexPosInfo;
    CURSOR_INFO *lpCursorInfo;
    int i;

    if (Language != TEXT_ENGLISH) {
        lpTexPosInfo = &TexPosInfo[10];
        lpTexPosInfo->x = 428;
        lpTexPosInfo->w = 190;
        lpTexPosInfo = &TexPosInfo[11];
        lpTexPosInfo->x = 434;
        lpTexPosInfo->w = 190;
        lpTexPosInfo = &TexPosInfo[12];
        lpTexPosInfo->x = 363;
        lpTexPosInfo->y = 173;
        lpTexPosInfo->w = 190;
        lpTexPosInfo = &TexPosInfo[13];
        for (i = 0; i < 4; i++, lpTexPosInfo++) {
            lpTexPosInfo->w = 256;
            lpTexPosInfo->h = 55;
            lpTexPosInfo->v += lpTexPosInfo->v / 10;
        }
        lpCursorInfo = &CursorInfo[1];
        lpCursorInfo->Pos[0][0] = 410;
        lpCursorInfo->Pos[0][1] = 120;
        lpCursorInfo->Pos[1][0] = 364;
        lpCursorInfo->Pos[1][1] = 52;
        lpCursorInfo->Pos[2][0] = 410;
        lpCursorInfo->Pos[2][1] = 119;
        lpCursorInfo++;
        lpCursorInfo->Pos[0][0] = 373;
        lpCursorInfo->Pos[0][1] = 165;
        lpCursorInfo->Pos[1][0] = 370;
        lpCursorInfo->Pos[1][1] = 95;
        lpCursorInfo->Pos[2][0] = 361;
        lpCursorInfo->Pos[2][1] = 164;
        lpCursorInfo++;
        lpCursorInfo->Pos[0][0] = 410;
        lpCursorInfo->Pos[0][1] = 216;
        lpCursorInfo->Pos[1][0] = 413;
        lpCursorInfo->Pos[1][1] = 150;
        lpCursorInfo->Pos[2][0] = 363;
        lpCursorInfo->Pos[2][1] = 214;
        switch (Language) {
        case TEXT_FRENCH:
            lpTexPosInfo = &TexPosInfo[37];
            lpTexPosInfo->x = 170;
            lpTexPosInfo = &TexPosInfo[38];
            lpTexPosInfo->x = 493;
            lpTexPosInfo = &TexPosInfo[39];
            lpTexPosInfo->x = 312;
            lpTexPosInfo = &TexPosInfo[40];
            lpTexPosInfo->x = 86;
            lpTexPosInfo = &TexPosInfo[41];
            lpTexPosInfo->x = 408;
            lpTexPosInfo = &TexPosInfo[42];
            lpTexPosInfo->x = 230;
            lpTexPosInfo = &TexPosInfo[71];
            lpTexPosInfo->x = 140;
            lpTexPosInfo = &TexPosInfo[72];
            lpTexPosInfo->x = 129;
            lpTexPosInfo = &TexPosInfo[73];
            lpTexPosInfo->x = 123;
            lpTexPosInfo = &TexPosInfo[74];
            lpTexPosInfo->x = 56;
            lpTexPosInfo = &TexPosInfo[75];
            lpTexPosInfo->x = 44;
            lpTexPosInfo = &TexPosInfo[76];
            lpTexPosInfo->x = 41;
            break;
        case TEXT_GERMAN:
            lpTexPosInfo = &TexPosInfo[36];
            lpTexPosInfo->x = 20;
            lpTexPosInfo->w = 194;
            lpTexPosInfo->v = 2;
            lpTexPosInfo = &TexPosInfo[37];
            lpTexPosInfo->x = 95;
            lpTexPosInfo->y = 238;
            lpTexPosInfo = &TexPosInfo[38];
            lpTexPosInfo->x = 414;
            lpTexPosInfo->y = 223;
            lpTexPosInfo = &TexPosInfo[39];
            lpTexPosInfo->x = 228;
            lpTexPosInfo->y = 332;
            lpTexPosInfo->w = 82;
            lpTexPosInfo->v = 42;
            lpTexPosInfo = &TexPosInfo[40];
            lpTexPosInfo->x = 143;
            lpTexPosInfo->y = 238;
            lpTexPosInfo = &TexPosInfo[41];
            lpTexPosInfo->x = 485;
            lpTexPosInfo->y = 223;
            lpTexPosInfo = &TexPosInfo[42];
            lpTexPosInfo->y = 334;
            lpTexPosInfo = &TexPosInfo[43];
            lpTexPosInfo->x = 103;
            lpTexPosInfo->y = 228;
            lpTexPosInfo->w = 122;
            lpTexPosInfo->v = 44;
            lpTexPosInfo = &TexPosInfo[44];
            lpTexPosInfo->x = 436;
            lpTexPosInfo->y = 218;
            lpTexPosInfo->w = 122;
            lpTexPosInfo->v = 44;
            lpTexPosInfo = &TexPosInfo[45];
            lpTexPosInfo->x = 252;
            lpTexPosInfo->y = 332;
            lpTexPosInfo->w = 122;
            lpTexPosInfo->v = 44;
            lpTexPosInfo = &TexPosInfo[71];
            lpTexPosInfo->x = 62;
            lpTexPosInfo->y = 94;
            lpTexPosInfo = &TexPosInfo[72];
            lpTexPosInfo->x = 50;
            lpTexPosInfo->y = 94;
            lpTexPosInfo = &TexPosInfo[73];
            lpTexPosInfo->x = 48;
            lpTexPosInfo->y = 94;
            lpTexPosInfo->w = 82;
            lpTexPosInfo->v = 42;
            lpTexPosInfo = &TexPosInfo[74];
            lpTexPosInfo->x = 102;
            lpTexPosInfo->y = 94;
            lpTexPosInfo = &TexPosInfo[75];
            lpTexPosInfo->x = 113;
            lpTexPosInfo->y = 94;
            lpTexPosInfo = &TexPosInfo[76];
            lpTexPosInfo->x = 115;
            lpTexPosInfo->y = 94;
            break;
        }
    }

    switch (Language) {
    case TEXT_FRENCH:
        TitleMessageInfo[64].X = 380;
        TitleMessageInfo[63].X = 380;
        break;
    case TEXT_GERMAN:
        TitleMessageInfo[64].X = 370;
        TitleMessageInfo[63].X = 370;
        break;
    }
}
#endif

void LoadTitleTexture(void)
{
    unsigned char Select = MemoryCardCheck == 0 ? TitleMng.Select : 1; /* derived name */
    char FileName[32];

#ifdef VERSION_PAL
    if (TitleLanguageSet) {
        SetTitleLanguage(GameSt.TextLanguage);
        TitleLanguageSet = 0;
    }
#endif
    memset(&TitleMng, 0, sizeof(TitleMng));
    TitleMng.TitleNo = rand() % 3;
    TitleMng.Select = Select;

    if (MiniGameReturn) {
        GameSt.Brightness = BrightnessBK;
        MiniGameReturn = 0;
    }





#ifdef VERSION_PAL
    switch (GameSt.TextLanguage) {
    case TEXT_FRENCH: ReadTexList("tex/title_F.tex", &lpTitleTexList[0], FILETYPE_TEX_LIST, 0); break;
    case TEXT_GERMAN: ReadTexList("tex/title_G.tex", &lpTitleTexList[0], FILETYPE_TEX_LIST, 0); break;
    default: ReadTexList("tex/title_us.tex", &lpTitleTexList[0], FILETYPE_TEX_LIST, 0); break;
    }
#elif defined(VERSION_JPN)
    ReadTexList("tex/title.tex", &lpTitleTexList[0], FILETYPE_TEX_LIST, 0);
#elif defined(VERSION_KOR)
    ReadTexList("tex/title_kr.tex", &lpTitleTexList[0], FILETYPE_TEX_LIST, 0);
#else
    ReadTexList("tex/title_us.tex", &lpTitleTexList[0], FILETYPE_TEX_LIST, 0);
#endif
    sprintf(FileName, "tex/title%d.tex", TitleMng.TitleNo);
    ReadTexList(FileName, &lpTitleTexList[1], FILETYPE_TEX_LIST, 0);

#ifdef VERSION_PAL
    switch (GameSt.TextLanguage) {
    case TEXT_FRENCH: ReadTexList("tex/select_F.tex", &lpTitleTexList[2], FILETYPE_TEX_LIST, 0); break;
    case TEXT_GERMAN: ReadTexList("tex/select_G.tex", &lpTitleTexList[2], FILETYPE_TEX_LIST, 0); break;
    default: ReadTexList("tex/select_us.tex", &lpTitleTexList[2], FILETYPE_TEX_LIST, 0); break;
    }
#elif defined(VERSION_JPN)
    ReadTexList("tex/select.tex", &lpTitleTexList[2], FILETYPE_TEX_LIST, 0);
#elif defined(VERSION_KOR)
    ReadTexList("tex/select_kr.tex", &lpTitleTexList[2], FILETYPE_TEX_LIST, 0);
#else
    ReadTexList("tex/select_us.tex", &lpTitleTexList[2], FILETYPE_TEX_LIST, 0);
#endif


    KnMenuMng_ReLoadMenu(KUON_MENU_RELOAD_FLAG_TITLE);

    FileReadControl(0);





    GameSt.Pause = 0;
}






void FreeTitleTexture(void)
{
    if (lpTitleTexList[0]) {
        FreeTexList(lpTitleTexList[0]);
        MemFree(lpTitleTexList[0]);
        lpTitleTexList[0] = NULL;
    }
    if (lpTitleTexList[1]) {
        FreeTexList(lpTitleTexList[1]);
        MemFree(lpTitleTexList[1]);
        lpTitleTexList[1] = NULL;
    }
    if (lpTitleTexList[2]) {
        FreeTexList(lpTitleTexList[2]);
        MemFree(lpTitleTexList[2]);
        lpTitleTexList[2] = NULL;
    }


    KnMenuMng_ReMakeMenu(KUON_MENU__MAKE_NONE);
}







void TitleLoop(int AfterClear)
{







    ReadMyMdl();


    InitFadeControl();


    SetPadDefaultRepeat();


    SetGlareFilter(1);






    if (MemoryCardCheck) {
        TitleMng.State = TITLE_CARD_CHECK;
        TitleMng.Port = 0;
        TitleMng.Select = 1;
        MemoryCardCheck = 0;
    }
    else if (AfterClear) {

        KnMenuMng_CallMenu(KUON_MENU__END_SAVE_MENU, NULL, 0);
        GameSt.GameMode = GAME_MODE_MENU;
        TitleMng.State = TITLE_END_SAVE_MENU;

        GameSt.ClearCount[GameSt.PlayerId] = 1;
        if (GameSt.PenanceMode == 1) {
            GameSt.ExtraClear = 1;
        }
    }

    else {
        SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
        TitleMng.State = TITLE_IN;
        TitleMng.BGMStart = 0;
        TitleMng.LogoAlpha = 128;
        TitleMng.StartAlpha = 0;
        TitleMng.SelectFlag = 0;
        TitleMng.SelectRate = 0.0f;
        TitleMng.SelectAlpha = 0.0f;
        TitleMng.WinkRate = 0.1f * (rand() % 480 + 120);
    }






    while (TitleMng.State != TITLE_END) {

        KickMdlPacket();


        PadUpdate();


        switch (TitleMng.State) {
        case TITLE_CHAPTER_IN:
        case TITLE_CHAPTER:
        case TITLE_CHAPTER_OUT:
        case TITLE_MODE_IN:
        case TITLE_MODE:
        case TITLE_MODE_YESNO:
        case TITLE_MODE_OUT:


            if (!TitleMng.LoadModel) {
                LoadTitleModel();
                TitleMng.LoadModel = 1;
            }
            break;
        default:
            if (TitleMng.LoadModel == 2) {
                FreeTitleModel();
                TitleMng.LoadModel = 0;
            }

            if (TitleMng.LoadModel == 1)
                TitleMng.LoadModel = 2;
            break;
        }


        TitleControl();


        if (TitleMng.LoadModel == 1) {
            DrawTitleModel();
            DrawBilinerFilter();
            DrawGlareFilter();
        }


        TitleDraw();


        DrawBrightnessFilter();


        UpdateFadeMng();



















        if (TitleMng.State < TITLE_OUT)
            FileBackReadControl();






        SND_Update();

        DrawSynch();


        if (TitleMng.MoviePlay) {
            SetKuonMovie(0);
            TitleMng.MoviePlay = 0;
        }
#ifdef VERSION_PAL
        if (TitleMng.DemoPlay) {
            SetKuonMovie(5);
            TitleMng.DemoPlay = 0;
        }
#endif

    }





    InitFadeControl();


    MyFree();


    FreeTitleModel();

    ResetMdlPacketMem();


    if (TitleMng.Select != 3) {
        GameSt.GameMode = GAME_MODE_GAME; }
    else {
        GameSt.GameMode = GAME_MODE_MINIGAME;
        BrightnessBK = GameSt.Brightness;
        MiniGameReturn = 1;
        GameSt.Brightness = 0;
    }
}






static void TitleControl(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport]; /* derived name */
    int MaxMode;                                /* derived name */
    int Ret;
    switch (TitleMng.State) {

    case TITLE_LOGO1_IN:
#ifdef VERSION_PAL
        TitleMng.DemoPlay = 1;
        TitleMng.State = TITLE_LOGO2_IN;
#else
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_LOGO1;
            TitleMng.Counter = 0;
        }
        else if (CheckSkip()) {
            goto LOGO1_END;
        }
#endif
        break;
    case TITLE_LOGO1:
        if (++TitleMng.Counter >= 180) {
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_LOGO1_OUT;
        }
        else if (CheckSkip()) {
            goto LOGO1_END;
        }
        break;
    case TITLE_LOGO1_OUT:
        if (CheckFadeEnd()) {
        LOGO1_END: /* derived name */

            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
#ifdef VERSION_JPN
            TitleMng.State = TITLE_LOGO3_IN;
#else
            TitleMng.State = TITLE_LOGO2_IN;
#endif




        }
        else if (CheckSkip()) {
            goto LOGO1_END;
        }
        break;



#ifndef VERSION_JPN
    case TITLE_LOGO2_IN:
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_LOGO2;
            TitleMng.Counter = 0;
        }
        else if (CheckSkip()) {
            goto LOGO2_END;
        }
        break;
    case TITLE_LOGO2:
        if (++TitleMng.Counter >= 180) {
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_LOGO2_OUT;
        }
        else if (CheckSkip()) {
            goto LOGO2_END;
        }
        break;
    case TITLE_LOGO2_OUT:
        if (CheckFadeEnd()) {
        LOGO2_END: /* derived name */

            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_IN;
            TitleMng.BGMStart = 0;
            TitleMng.LogoAlpha = 128;
            TitleMng.StartAlpha = 0;
            TitleMng.SelectFlag = 0;
            TitleMng.SelectRate = 0.0f;
            TitleMng.SelectAlpha = 0.0f;
            TitleMng.WinkRate = 0.1f * (rand() % 480 + 120);

#ifndef VERSION_PAL
            TitleMng.MoviePlay = 1;
#endif





        }
        else if (CheckSkip()) {
            goto LOGO2_END;
        }
        break;
#endif



    case TITLE_LOGO3_IN:
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_LOGO3;
            TitleMng.Counter = 0;
        }
        break;
    case TITLE_LOGO3:
        if (++TitleMng.Counter >= 180 || CheckSkip()) {
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_LOGO3_OUT;
        }
        break;




















    case TITLE_LOGO3_OUT:
        if (CheckFadeEnd()) {
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_IN;
            TitleMng.BGMStart = 0;
            TitleMng.LogoAlpha = 128;
            TitleMng.StartAlpha = 0;








            TitleMng.SelectFlag = 0;
            TitleMng.SelectRate = 0.0f;
            TitleMng.SelectAlpha = 0.0f;

            TitleMng.WinkRate = 0.1f * (rand() % 480 + 120);

#ifndef VERSION_PAL
            TitleMng.MoviePlay = 1;
#endif
        }

        break;


    case TITLE_IN:
    case TITLE_SELECT_IN:
        if (CheckFadeEnd()) {
            if (TitleMng.State == TITLE_IN)
                TitleMng.State = TITLE_START;
            else
                TitleMng.State = TITLE_SELECT;
            TitleMng.NextState = 0;
            TitleMng.Counter = 0;
        }
        break;
    case TITLE_START:
    case TITLE_SELECT:



        TitleMng.WinkRate -= 0.1f;
        if (TitleMng.WinkRate <= -1.0f)
            TitleMng.WinkRate = 0.1f * (rand() % 480 + 120);
        if (TitleMng.LogoAlpha < 125)
            TitleMng.LogoAlpha += 3;
        else
            TitleMng.LogoAlpha = 128;
        if (TitleMng.State == TITLE_START) {
            if (!TitleMng.Flicker) {
                if (TitleMng.StartAlpha < 127)
                    TitleMng.StartAlpha++;
                else {
                    TitleMng.StartAlpha = 128;
                    TitleMng.Flicker = 1;
                }
            }
            else {
                if (TitleMng.StartAlpha > 33)
                    TitleMng.StartAlpha--;
                else {
                    TitleMng.StartAlpha = 32;
                    TitleMng.Flicker = 0;
                }
            }

            if (CheckSkip()) {
                SND_Play2D(11, 100, 0);
                TitleMng.State = TITLE_SELECT;
                TitleMng.Counter = 0;
            }
        }











        else {
            if (TitleMng.SelectFlag == 0) {

#ifdef VERSION_JPN
                if (lpPad->repeat.bit.Lleft) {
#else
                if (lpPad->repeat.bit.Lup) {
#endif



                    TitleMng.SelectFlag = 2;
                    TitleMng.SelectRate = 1.0f;
                }

#ifdef VERSION_JPN
                if (lpPad->repeat.bit.Lright) {
#else
                if (lpPad->repeat.bit.Ldown) {
#endif



                    if (TitleMng.Select < (GameSt.Sugoroku == 3 ? 3 : 2))
                        TitleMng.Select++;
                    else
                        TitleMng.Select = 0;
                    TitleMng.SelectFlag = 1;
                    TitleMng.SelectRate = 0.0f;
                }
            }
            else if (TitleMng.SelectFlag == 1) {
                TitleMng.SelectRate += 0.1f;
                if (TitleMng.SelectRate >= 1.0f) {
                    SND_Play2D(20, 100, 0);
                    TitleMng.SelectFlag = 0;
                    TitleMng.SelectRate = 0.0f;
                }
            }
            else if (TitleMng.SelectFlag == 2) {
                TitleMng.SelectRate -= 0.1f;
                if (TitleMng.SelectRate <= 0.0f) {
                    SND_Play2D(20, 100, 0);
                    if (TitleMng.Select > 0)
                        TitleMng.Select--;
                    else
                        TitleMng.Select = GameSt.Sugoroku == 3 ? 3 : 2;
                    TitleMng.SelectFlag = 0;
                    TitleMng.SelectRate = 0.0f;
                }
            }


            if (TitleMng.StartAlpha > 3)
                TitleMng.StartAlpha -= 3;
            else
                TitleMng.StartAlpha = 0;


























            if (TitleMng.SelectAlpha < 0.95f)
                TitleMng.SelectAlpha += 0.05f;
            else
                TitleMng.SelectAlpha = 1.0f;

            if (TitleMng.SelectFlag == 0 && CheckDecide()) {
                SND_Play2D(11, 100, 0);
                if (TitleMng.Select == 2) {







                    TitleMng.NextState = TITLE_LOAD_MENU;
                }

                if (TitleMng.Select == 0) {







                    TitleMng.NextState = TITLE_OPTION_MENU;
                }

                if (TitleMng.Select == 1) {









                    TitleMng.NextState = TITLE_CLEAR_CHECK;




                    Menu_SetLoadSlotOffsetReset();
                }

                if (TitleMng.Select == 3) {



                    TitleMng.NextState = TITLE_END;
                }

                goto TITLE_FADE;
            }
            else if (lpPad->repeat.set)
                TitleMng.Counter = 0;
        }
        if (++TitleMng.Counter >= 3300) {
        TITLE_FADE: /* derived name */

            if (TitleMng.NextState == TITLE_END || TitleMng.NextState == 0) {
                if (TitleMng.BGMStart == 1) {

                    SetVagStmFade(VAGSTM_TRACK_BGM, VAGSTM_FADE_STOP, 60);
                }
                TitleMng.BGMStart = 2;
            }

            SetFadeMng(FADE_OUT_KEEP, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_SELECT_OUT;
        }
        break;
























    case TITLE_LOAD_MENU:
    case TITLE_OPTION_MENU:
        KnMenuMng_Update(0);
        if (GameSt.GameMode != GAME_MODE_MENU) {

            if (Menu_IsLoaded()) {





                BrightnessSet = 2;
                TitleMng.State = TITLE_END;


                if (TitleMng.BGMStart == 1) {


                    StopVagStm(VAGSTM_TRACK_BGM);
                }
                TitleMng.BGMStart = 2;

            }




            else {
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
                TitleMng.State = TITLE_SELECT_IN;
                TitleMng.SelectFlag = 0;
                TitleMng.SelectRate = 0.0f;

            }

            ResetMdlPacketMem();
        }
        break;

    case TITLE_END_SAVE_MENU:
        KnMenuMng_Update(0);
        if (GameSt.GameMode == GAME_MODE_GAME) {







            if (GameSt.PlayerId == 2) {
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
                TitleMng.State = TITLE_LOGO1_IN;
            }
            else {
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
                TitleMng.State = TITLE_SAVED_IN;
            }


            ResetMdlPacketMem();
        }
        break;
    case TITLE_OUT:
    case TITLE_SELECT_OUT:
        if (CheckFadeEnd()) {
            if (TitleMng.NextState == TITLE_CLEAR_CHECK) {
                TitleMng.Port = 0;
            }


            if (TitleMng.NextState == TITLE_LOAD_MENU) {
                KnMenuMng_CallMenu(KUON_MENU__LOAD_MENU, NULL, 0);
                GameSt.GameMode = GAME_MODE_MENU;
            }
            else if (TitleMng.NextState == TITLE_OPTION_MENU) {
                KnMenuMng_CallMenu(KUON_MENU__SET_MENU, NULL, 0);
                GameSt.GameMode = GAME_MODE_MENU;
            }
            else
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TitleMng.NextState;
        }
        break;


    case TITLE_CHAPTER_IN:
        UpdateChapterCursor();
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_CHAPTER;
        }
        break;
    case TITLE_CHAPTER:
        UpdateChapterCursor();




        if (CheckDecide()) {
            SND_Play2D(11, 100, 0);
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);

            TitleMng.NextState = TITLE_MODE_IN;
            TitleMng.State = TITLE_CHAPTER_OUT;
            TitleMng.SelectMode = 0;
            TitleMng.StartAlpha = 64;
            TitleMng.MaruAlpha = 64;

            GameSt.GameLevel = 1;
            GameSt.StartEquip = 0;
            GameSt.PenanceMode = 0;
        }
        else if (CheckCancel()) {
            SND_Play2D(19, 100, 0);
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.NextState = TITLE_SELECT_IN;

            TitleMng.State = TITLE_CHAPTER_OUT;
            TitleMng.StartAlpha = 0;
        }
        else if (lpPad->repeat.bit.Lleft) {
            SND_Play2D(20, 100, 0);
            switch (GameSt.PlayerId) { case 0:
                GameSt.PlayerId = 1; break;
            case 1: GameSt.PlayerId = TitleMng.MaxChapter == 2 ? 0 : 2; break;
            case 2: GameSt.PlayerId = 0;
                break; }
        }
        else if (lpPad->repeat.bit.Lright) {
            SND_Play2D(20, 100, 0);
            switch (GameSt.PlayerId) { case 0:
                GameSt.PlayerId = TitleMng.MaxChapter == 2 ? 1 : 2; break;
            case 1: GameSt.PlayerId = 0; break;
            case 2: GameSt.PlayerId = 1;
                break; }
        }
        break;
    case TITLE_CHAPTER_OUT:
        UpdateChapterCursor();
        if (CheckFadeEnd()) {
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TitleMng.NextState;
            TitleMng.SelectFlag = 0;
            TitleMng.SelectRate = 0.0f;
            if (TitleMng.NextState == TITLE_MODE_IN)
                SetCharaPos(1);

            else {
                TitleMng.Select = 1;
                TitleMng.LogoAlpha = 128;
                TitleMng.StartAlpha = 0;
                TitleMng.SelectAlpha = 1.0f;
                TitleMng.WinkRate = 0.1f * (rand() % 480 + 120);
            }
        }
        break;


    case TITLE_MODE_IN:
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_MODE;
        }
        break;
    case TITLE_MODE:
        if (!TitleMng.Flicker) {
            if (TitleMng.StartAlpha < 126)
                TitleMng.StartAlpha += 2;
            else {
                TitleMng.StartAlpha = 128;
                TitleMng.Flicker = 1;
            }
        }
        else {
            if (TitleMng.StartAlpha > 66)
                TitleMng.StartAlpha -= 2;
            else {
                TitleMng.StartAlpha = 64;
                TitleMng.Flicker = 0;
            }
        }




        MaxMode = (TitleMng.MaxEquip || TitleMng.MaxPenance) ? 3 : 1;
        if (TitleMng.SelectFlag == 0) {
            if (CheckStart()) {
                TitleMng.SelectMode = MaxMode;

            MODE_END: /* derived name */
                SND_Play2D(20, 100, 0);
                TitleMng.State = TITLE_MODE_YESNO;
                TitleMng.YesNo = 0;
                TitleMng.SelectMode = 255;


















            }
            else if (CheckDecide()) {
                if (TitleMng.SelectMode < MaxMode) {
                    SND_Play2D(20, 100, 0);
                    TitleMng.SelectMode++;
                }

                else {
                    goto MODE_END;
                }
            } else if (CheckCancel()) {
                SND_Play2D(19, 100, 0);
                SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
                TitleMng.NextState = TITLE_CHAPTER_IN;
                TitleMng.State = TITLE_MODE_OUT;
            }
            else if (lpPad->repeat.bit.Lup) {
                SND_Play2D(20, 100, 0);
                if (TitleMng.SelectMode > 0)
                    TitleMng.SelectMode--;
                else
                    TitleMng.SelectMode = MaxMode;
            }
            else if (lpPad->repeat.bit.Ldown) {
                SND_Play2D(20, 100, 0);
                if (TitleMng.SelectMode < MaxMode)
                    TitleMng.SelectMode++;
                else
                    TitleMng.SelectMode = 0;
            }
            else {
                if (TitleMng.MaxEquip || TitleMng.MaxPenance) {
                    switch (TitleMng.SelectMode) {
                    case 0:
                        if (lpPad->repeat.bit.Lleft) {
                            SND_Play2D(20, 100, 0);
                            if (GameSt.GameLevel > 0)
                                GameSt.GameLevel--;
                            else
                                GameSt.GameLevel = TitleMng.MaxLevel[GameSt.PlayerId] - 1;
                        }
                        if (lpPad->repeat.bit.Lright) {
                            SND_Play2D(20, 100, 0);
                            if (GameSt.GameLevel < TitleMng.MaxLevel[GameSt.PlayerId] - 1)
                                GameSt.GameLevel++;
                            else
                                GameSt.GameLevel = 0;
                        }
                        break;
                    case 1:
                        if (lpPad->repeat.bit.Lleft) {
                            SND_Play2D(20, 100, 0);
                            if (GameSt.StartEquip > 0)
                                GameSt.StartEquip--;
                            else
                                GameSt.StartEquip = TitleMng.MaxEquip - 1;
                        }
                        if (lpPad->repeat.bit.Lright) {
                            SND_Play2D(20, 100, 0);
                            if (GameSt.StartEquip < TitleMng.MaxEquip - 1)
                                GameSt.StartEquip++;
                            else
                                GameSt.StartEquip = 0;
                        }
                        break;
                    case 2:
                        if (lpPad->repeat.bit.Lleft) {
                            SND_Play2D(20, 100, 0);
                            if (GameSt.PenanceMode > 0)
                                GameSt.PenanceMode--;
                            else
                                GameSt.PenanceMode = TitleMng.MaxPenance - 1;
                        }
                        if (lpPad->repeat.bit.Lright) {
                            SND_Play2D(20, 100, 0);
                            if (GameSt.PenanceMode < TitleMng.MaxPenance - 1)
                                GameSt.PenanceMode++;
                            else
                                GameSt.PenanceMode = 0;
                        }
                        break;
                    }
                }
                else {
                    switch (TitleMng.SelectMode) {
                    case 0:
                        if (lpPad->repeat.bit.Lleft) {
                            TitleMng.SelectFlag = 2;
                            TitleMng.SelectRate = 1.0f;
                        }
                        if (lpPad->repeat.bit.Lright) {
                            if (GameSt.GameLevel < TitleMng.MaxLevel[GameSt.PlayerId] - 1)
                                GameSt.GameLevel++;
                            else
                                GameSt.GameLevel = 0;
                            TitleMng.SelectFlag = 1;
                            TitleMng.SelectRate = 0.0f;
                        }
                        break;
                    }
                }
            }
        }

        else if (TitleMng.SelectFlag == 1) {
            TitleMng.SelectRate += 0.1f;
            if (TitleMng.SelectRate >= 1.0f) {
                SND_Play2D(20, 100, 0);
                TitleMng.SelectFlag = 0;
                TitleMng.SelectRate = 0.0f;
            }
        }
        else if (TitleMng.SelectFlag == 2) {
            TitleMng.SelectRate -= 0.1f;
            if (TitleMng.SelectRate <= 0.0f) {
                SND_Play2D(20, 100, 0);
                if (GameSt.GameLevel > 0)
                    GameSt.GameLevel--;
                else
                    GameSt.GameLevel = TitleMng.MaxLevel[GameSt.PlayerId] - 1;
                TitleMng.SelectFlag = 0;
                TitleMng.SelectRate = 0.0f;
            }
        }
        break;

    case TITLE_MODE_YESNO:
        if (lpPad->repeat.bit.Lup) {
            if (TitleMng.YesNo > 0) {
                SND_Play2D(20, 100, 0);
                TitleMng.YesNo--;
            }
        }
        if (lpPad->repeat.bit.Ldown) {
            if (TitleMng.YesNo < 1) {
                SND_Play2D(20, 100, 0);
                TitleMng.YesNo++;
            }
        }
        if (CheckDecide()) {
            if (TitleMng.YesNo == 0) {
                SND_Play2D(11, 100, 0);

                if (TitleMng.BGMStart == 1) {

                    SetVagStmFade(VAGSTM_TRACK_BGM, VAGSTM_FADE_STOP, 60);
                }
                TitleMng.BGMStart = 2;

                switch (GameSt.PlayerId) {
                case 0: SetSceneLoad(36, 0); break;
                case 1: SetSceneLoad(90, 0); break;
                case 2: SetSceneLoad(87, 0);
                    break; }
                SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
                if (BrightnessSet == 0)
                    BrightnessSet = 1;
                if (GameSt.PlayerId == 0)
                    TitleMng.NextState = TITLE_STORY_IN;
                else
                    TitleMng.NextState = TITLE_END;
                TitleMng.State = TITLE_MODE_OUT;
            }

            else {
                goto MODE_CANCEL;
            }
        } else if (CheckCancel()) {
        MODE_CANCEL: /* derived name */
            TitleMng.SelectMode = (TitleMng.MaxEquip || TitleMng.MaxPenance) ? 3 : 1;
            TitleMng.State = TITLE_MODE;
        }
        break;

    case TITLE_MODE_OUT:
        if (CheckFadeEnd()) {
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            if (BrightnessSet == 1) {
                TitleMng.State = TITLE_BRIGHTNESS_IN;
                BrightnessSet = 2;
            }
            else
                TitleMng.State = TitleMng.NextState;
            if (TitleMng.NextState == TITLE_CHAPTER_IN)
                SetCharaPos(0);
        }
        break;

    case TITLE_BRIGHTNESS_IN:
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_BRIGHTNESS;
            fspad_PadSetRepeat(0, 0, 0x00a0, 30, 6);
        }
        break;
    case TITLE_BRIGHTNESS:










        if (lpPad->repeat.set & 0x0080) {
            if (GameSt.Brightness != -100) {
                if (GameSt.Brightness > 96)
                    GameSt.Brightness = 96;
                else if (GameSt.Brightness < -95)
                    GameSt.Brightness = -100;
                else
                    GameSt.Brightness -= 6;
                SND_Play2D(20, 100, 600);
            }
            else {
                SND_Play2D(22, 100, 0);
            }
        }
        if (lpPad->repeat.set & 0x0020) {
            if (GameSt.Brightness != 100) {
                if (GameSt.Brightness < -96)
                    GameSt.Brightness = -96;
                else if (GameSt.Brightness >= 96)
                    GameSt.Brightness = 100;
                else
                    GameSt.Brightness += 6;
                SND_Play2D(20, 100, 600);
            }
            else {
                SND_Play2D(22, 100, 0);
            }
        }

        if (CheckDecide()) {
            SND_Play2D(20, 100, 0);
            TitleMng.State = TITLE_BRIGHTNESS_YESNO;
        }
        break;
    case TITLE_BRIGHTNESS_YESNO:
        if (CheckDecide()) {
            SND_Play2D(11, 100, 0);
            TitleMng.State = TITLE_BRIGHTNESS_OUT;
            SetFadeMng(FADE_OUT_KEEP, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            SetPadDefaultRepeat();
        }
        else if (CheckCancel()) {
            SND_Play2D(19, 100, 0);
            TitleMng.State = TITLE_BRIGHTNESS;
        }
        break;
    case TITLE_BRIGHTNESS_OUT:
        if (CheckFadeEnd()) {

            TitleMng.State = TitleMng.NextState;
            if (TitleMng.NextState == TITLE_STORY_IN)
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
        }
        break;





























    case TITLE_STORY_IN:
        if (CheckFadeEnd()) {


            StopVagStm(VAGSTM_TRACK_BGM);

            PlayBgmVagStm(0, 13);

            TitleMng.State = TITLE_STORY;
            TitleMng.Counter = 0;
        }
        break;
    case TITLE_STORY:
        TitleMng.Counter++;
#ifdef VERSION_PAL
        if (TitleMng.Counter > ((StoryLineNum[GameSt.TextLanguage - 1] - 1) * 24 + 200) * 10 / 3) {
#elif defined(VERSION_JPN) || defined(VERSION_KOR)
        if (TitleMng.Counter > 2800) {
#else
        if (TitleMng.Counter > 2666) {
#endif
        STORY_END: /* derived name */
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_STORY_OUT;


            SetVagStmFade(VAGSTM_TRACK_BGM, VAGSTM_FADE_STOP, 60);

        }

        else if (CheckSkip() && CheckVagStmState(VAGSTM_TRACK_BGM) == VAGSTM_STATE_PLAY) {











            goto STORY_END;
        }
        break;

    case TITLE_STORY_OUT:
        TitleMng.Counter++;
        if (CheckFadeEnd()) {
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_END;
        }
        break;


    case TITLE_SAVED_IN:
        if (CheckFadeEnd()) {
            TitleMng.State = TITLE_SAVED;
        }
        break;
    case TITLE_SAVED:
        if (CheckSkip()) {
            SetFadeMng(FADE_OUT, (sceVu0IVECTOR){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_SAVED_OUT;
        }
        break;
    case TITLE_SAVED_OUT:
        if (CheckFadeEnd()) {
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);

            TitleMng.State = TITLE_CLEAR_CHECK;
            TitleMng.Port = 0;
        }
        break;


    case TITLE_CARD_CHECK:
        MemoryCardStart(0, TitleMng.Port, 0);
        TitleMng.State = TITLE_CARD_CHECK_WAIT;

    case TITLE_CARD_CHECK_WAIT:
        if (MemoryCardProc()) {

            if (ExistKuonData()) {

                TitleMng.Select = 2;



                MemoryCardStart(1, TitleMng.Port, 0);
                TitleMng.State = TITLE_CARD_SYSTEM_WAIT;

            }



































            else {
                CheckMCResult();
            }
        }

        break;

    case TITLE_CARD_SYSTEM_WAIT:
        if ((Ret = MemoryCardProc())) {
            if (Ret > 0) {
                SAVE_SYSTEM *lpSaveSys = GetSaveSystem();
                GameSt.Sugoroku |= lpSaveSys->Sugoroku;
            }




            CheckMCResult();
        }

        break;
    case TITLE_CARD_YESNO:
        if (!TitleMng.Flicker) {
            if (TitleMng.StartAlpha < 126)
                TitleMng.StartAlpha += 2;
            else {
                TitleMng.StartAlpha = 128;
                TitleMng.Flicker = 1;
            }
        }
        else {
            if (TitleMng.StartAlpha > 66)
                TitleMng.StartAlpha -= 2;
            else {
                TitleMng.StartAlpha = 64;
                TitleMng.Flicker = 0;
            }
        }
        if (lpPad->repeat.bit.Lup) {
            if (TitleMng.YesNo > 0)
                TitleMng.YesNo--;
        }
        if (lpPad->repeat.bit.Ldown) {
            if (TitleMng.YesNo < 1)
                TitleMng.YesNo++;
        }
        if (CheckDecide())
            if (TitleMng.YesNo == 0) {



                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
                TitleMng.State = TITLE_LOGO1_IN;
            }


            else {
                TitleMng.State = TITLE_CARD_CHECK;
                TitleMng.Port = 0;
                TitleMng.Select = 1;

                TitleMng.StartAlpha = 0;
                TitleMng.Flicker = 0;
            }
        break;



    case TITLE_CLEAR_CHECK:

        MemoryCardStart(6, TitleMng.Port, 0);
        TitleMng.State = TITLE_CLEAR_CHECK_WAIT;













        TitleMng.MaxChapter = 2;
        TitleMng.MaxLevel[0] = 3;
        TitleMng.MaxLevel[1] = 3;
        TitleMng.MaxLevel[2] = 3;
        TitleMng.MaxEquip = 0;
        TitleMng.MaxPenance = 0;

        if (TitleMng.SelectMode >= TitleMng.MaxChapter) {
            TitleMng.SelectMode = 0;
        }
        GameSt.ClearCount[0] = GameSt.ClearCount[1] = GameSt.ClearCount[2] = GameSt.ExtraClear = 0;



    case TITLE_CLEAR_CHECK_WAIT:
        if (MemoryCardProc()) {
            MemoryCardStart(1, TitleMng.Port, 0);
            TitleMng.State = TITLE_CLEAR_SYSTEM_WAIT;
        }
        break;


    case TITLE_CLEAR_SYSTEM_WAIT:
        if ((Ret = MemoryCardProc())) {
            if (Ret > 0) {
                SAVE_SYSTEM *lpSaveSys = GetSaveSystem();
                GameSt.ClearCount[0] |= lpSaveSys->ClearCount[0];
                GameSt.ClearCount[1] |= lpSaveSys->ClearCount[1];
                GameSt.ClearCount[2] |= lpSaveSys->ClearCount[2];
                GameSt.ExtraClear |= lpSaveSys->ExtraClear;
            }
            if (TitleMng.Port == 0) {
                TitleMng.Port++;
                MemoryCardStart(1, TitleMng.Port, 0);
                TitleMng.State = TITLE_CLEAR_SYSTEM_WAIT;
            } else {
                int i;
                if (GameSt.ClearCount[0] && GameSt.ClearCount[1])
                    TitleMng.MaxChapter = 3;
                if (GameSt.ClearCount[2]) {
                    TitleMng.MaxEquip = 2;
                    if (GameSt.ExtraClear)
                        TitleMng.MaxPenance = 3;
                    else
                        TitleMng.MaxPenance = 2;
                }
                if (GameSt.ClearCount[0])
                    TitleMng.MaxLevel[0] = 4;
                if (GameSt.ClearCount[1])
                    TitleMng.MaxLevel[1] = 4;
                if (GameSt.ClearCount[2])
                    TitleMng.MaxLevel[2] = 4;
                SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
                TitleMng.State = TITLE_CHAPTER_IN;
                if (!GameSt.ClearCount[0])
                    GameSt.PlayerId = 0;
                else if (!GameSt.ClearCount[1])
                    GameSt.PlayerId = 1;
                else
                    GameSt.PlayerId = 2;
                for (i = 0; i < 3; i++) {
                    TitleMng.ChapterAlpha[i] = 0;
                    TitleMng.ChapterScale[i] = 1.0f;
                    TitleMng.ChapterShadow[i] = 0;
                    TitleMng.ChapterLight[i] = 0;
                }
            }
        }
        break;





























































































    case TITLE_FILE_WAIT:
        if (!FileCheckAsyncBusy()) {
            TitleMng.State = TitleMng.NextState;
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
        }
        break;
    }


    if (!TitleMng.BGMStart && !TitleMng.MoviePlay && TitleMng.State >= TITLE_IN &&
        TitleMng.State <= TITLE_SELECT_OUT && !FileCheckAsyncBusy()) {



        StopVagStm(VAGSTM_TRACK_BGM);

        PlayBgmVagStm(0, 0);

        TitleMng.BGMStart = 1;
    }
}






static void CheckMCResult(void)
{ int Result;
    int i;
#ifdef VERSION_JPN
    if (!TitleMng.Port) {
#else
    if (GetMemoryCardMessage(TitleMng.Port) == 2) {
        TitleMng.State = TITLE_CARD_CHECK;
    }

    else if (!TitleMng.Port) {
#endif
        TitleMng.State = TITLE_CARD_CHECK;
        TitleMng.Port = 1;
    }

    else if (TitleMng.Select == 2) {
        SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
        TitleMng.State = TITLE_LOGO1_IN;
    }

    else {
        Result = 0;


        for (i = 0; i < 2; i++) {
            switch (GetMemoryCardMessage(i)) { case 0: case 3:
            case 4:
            case 2:
                Result |= 16;
                break;
            case 31: Result |= 1 << i;
                break; }
        }
        if (Result & 16) {
            SetFadeMng(FADE_IN, (sceVu0IVECTOR){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
            TitleMng.State = TITLE_LOGO1_IN;
        }
        else {
            switch (Result) { case 1:
                TitleMng.MsgNo = 51; break;
            case 2: TitleMng.MsgNo = 52; break;
            case 3: TitleMng.MsgNo = 53; break;
            default: TitleMng.MsgNo = 50;
                break; }
            TitleMng.State = TITLE_CARD_YESNO;
            TitleMng.YesNo = 0;
            TitleMng.StartAlpha = 64;
        }
    }
}

static void UpdateChapterCursor(void)
{
    int i;



































































    for (i = 0; i < 3; i++) {
        if (GameSt.PlayerId == i) {
            if (TitleMng.ChapterAlpha[i] < 120)
                TitleMng.ChapterAlpha[i] += 8;
            else
                TitleMng.ChapterAlpha[i] = 128;
            if (TitleMng.ChapterScale[i] < 1.09f)
                TitleMng.ChapterScale[i] += 0.01f;
            else
                TitleMng.ChapterScale[i] = 1.1f;
            if (TitleMng.ChapterShadow[i] < 239)
                TitleMng.ChapterShadow[i] += 16;
            else
                TitleMng.ChapterShadow[i] = 255;
            if (TitleMng.ChapterLight[i] < 56) {
                TitleMng.ChapterLight[i] += 8;
                TitleMng.Flicker = 0;
            }
            else {
                if (!TitleMng.Flicker) {
                    if (TitleMng.ChapterLight[i] < 127) {
                        TitleMng.ChapterLight[i]++; }
                    else {
                        TitleMng.ChapterLight[i] = 128;
                        TitleMng.Flicker = 1;
                    }
                }
                else {
                    if (TitleMng.ChapterLight[i] > 65) {
                        TitleMng.ChapterLight[i]--; }
                    else {
                        TitleMng.ChapterLight[i] = 64;
                        TitleMng.Flicker = 0;
                    }
                }
            }
        }
        else {
            if (TitleMng.ChapterAlpha[i] > 8)
                TitleMng.ChapterAlpha[i] -= 8;
            else
                TitleMng.ChapterAlpha[i] = 0;
            if (TitleMng.ChapterScale[i] > 1.01f)
                TitleMng.ChapterScale[i] -= 0.01f;
            else
                TitleMng.ChapterScale[i] = 1.0f;
            if (TitleMng.ChapterShadow[i] > 16)
                TitleMng.ChapterShadow[i] -= 16;
            else
                TitleMng.ChapterShadow[i] = 0;
            if (TitleMng.ChapterLight[i] > 8)
                TitleMng.ChapterLight[i] -= 8;
            else
                TitleMng.ChapterLight[i] = 0;
        }
    }
}






static void TitleDraw(void)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    TEX_MNG *lpTexMng;
    char FileName[32];
    TEXPOS WkTexPosInfo;

    *lpPacket++ = DMA_CNT(2);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(2);

    *lpPacket++ = GIF_EOP(1);
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    if (TitleMng.State == TITLE_LOAD_MENU || TitleMng.State == TITLE_OPTION_MENU ||
        TitleMng.State == TITLE_END_SAVE_MENU) {

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_CLAMP_1;
    }
    else {
        *((unsigned long *)lpPacket)++ = GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
        *((unsigned long *)lpPacket)++ = GS_CLAMP_1;
    }

    switch (TitleMng.State) {
    case TITLE_LOGO1_IN:
    case TITLE_LOGO1:
    case TITLE_LOGO1_OUT:

#ifndef VERSION_JPN
#ifdef VERSION_KOR
        if ((lpTexMng = GetTexMngByName(NULL, "YBM.tm2"))) {
#else
        if ((lpTexMng = GetTexMngByName(NULL, "agetec.tm2"))) {
#endif
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[0], 1.0f, 128, 0);
        }
        break;

    case TITLE_LOGO2_IN:
    case TITLE_LOGO2:
    case TITLE_LOGO2_OUT:
#endif
        if ((lpTexMng = GetTexMngByName(NULL, "opn_00.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(0)], 1.0f, 128, 0);
        }
        break;
    case TITLE_LOGO3_IN:
    case TITLE_LOGO3:
    case TITLE_LOGO3_OUT:
        if ((lpTexMng = GetTexMngByName(NULL, "opn_04.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);



            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(1)], 1.0f, 128, 0);
        }

        break;
































    case TITLE_IN:
    case TITLE_START:
    case TITLE_OUT:
    case TITLE_SELECT_IN:
    case TITLE_SELECT:
    case TITLE_SELECT_OUT:
        sprintf(FileName, "fe_ti_000%d.tm2", TitleMng.TitleNo);
        if ((lpTexMng = GetTexMngByName(NULL, FileName))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (TitleMng.WinkRate >= 1.0f)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.TitleNo + TEXPOS_TITLE(3)],
                                       1.0f, 128, 0);
            else {
                memcpy(&WkTexPosInfo, &TexPosInfo[TitleMng.TitleNo + TEXPOS_TITLE(3)], sizeof(WkTexPosInfo));
                switch (TitleMng.TitleNo) {
                case 0: WkTexPosInfo.x -= 5.0f * (1.0f - ABS(TitleMng.WinkRate)); break;
                case 1: WkTexPosInfo.x += 6.0f * (1.0f - ABS(TitleMng.WinkRate)); break;
                case 2: WkTexPosInfo.y = WkTexPosInfo.y - 5.0f * (1.0f - ABS(TitleMng.WinkRate));
                    break; }
                lpPacket = DrawTexture(lpPacket, lpTexMng, &WkTexPosInfo, 1.0f, 128, 0);
            }
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(2)], 1.0f, 128, 0);
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0003.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.TitleNo + TEXPOS_TITLE(6)], 1.0f, TitleMng.LogoAlpha, 0);
#ifdef VERSION_PAL
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.TitleNo + TEXPOS_TITLE(9)], 1.0f,
                                   TitleMng.StartAlpha, 0);
#elif defined(VERSION_JPN)
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.TitleNo + TEXPOS_TITLE(9)],
                                   1.0f, TitleMng.StartAlpha, 0);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 0);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 1);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 2);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 3);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(16)], 1.0f, TitleMng.LogoAlpha, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(17)], 1.0f, TitleMng.LogoAlpha, 0);
#else
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.TitleNo + TEXPOS_TITLE(9)],
                                   1.0f, TitleMng.StartAlpha, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(16)], 3.0f,
                                   TitleMng.LogoAlpha, 0);
#endif
        }

















#ifndef VERSION_JPN
        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0008.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(17)], 1.0f, TitleMng.LogoAlpha, 0);
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0009.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 0);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 1);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 2);
            lpPacket = DrawSelectCursor(lpPacket, lpTexMng, 3);
        }
#endif








        break;
    case TITLE_LOAD_MENU:
    case TITLE_OPTION_MENU:
    case TITLE_END_SAVE_MENU:
        lpMdlPacketMem = lpPacket;

        KnMenuMng_Draw();
        lpPacket = lpMdlPacketMem;
        break;

    case TITLE_CHAPTER_IN:
    case TITLE_CHAPTER:
    case TITLE_CHAPTER_OUT:
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0000.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(6)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(7)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(8)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(9)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(10)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(11)], 1.2f, 128, 0);
        }
#ifdef VERSION_JPN
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0006.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(12)], 1.0f, 128, 0);
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0009.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(13)], 1.0f, 128, 0);
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0001.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(14)], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(15)], 1.0f, 128, 0);
        }
#endif



















        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0005.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(19)], 1.0f, 128, 2);
            if (TitleMng.ChapterShadow[0] < 128) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(22)], TitleMng.ChapterScale[0], 128 - TitleMng.ChapterShadow[0], 1);
            } else {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(23)],
                                TitleMng.ChapterScale[0], TitleMng.ChapterShadow[0] - 128, 2);
            }
#ifdef VERSION_JPN
            if (TitleMng.MaxLevel[0] == 4) {
                if (TitleMng.ChapterShadow[0] < 128)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(36)], 1.0f, 128 - TitleMng.ChapterShadow[0], 1);
                else
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(37)], 1.0f, TitleMng.ChapterShadow[0] - 128, 2);
            }
#endif





            if (TitleMng.ChapterShadow[1] < 128)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(26)], TitleMng.ChapterScale[1], 128 - TitleMng.ChapterShadow[1], 1);
            else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(27)],
                                TitleMng.ChapterScale[1], TitleMng.ChapterShadow[1] - 128, 2);
#ifdef VERSION_JPN
            if (TitleMng.MaxLevel[1] == 4) {
                if (TitleMng.ChapterShadow[1] < 128)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(40)], 1.0f, 128 - TitleMng.ChapterShadow[1], 1);
                else
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(41)], 1.0f, TitleMng.ChapterShadow[1] - 128, 2);
            }
#endif






            if (TitleMng.MaxChapter > 2) {
                if (TitleMng.ChapterShadow[2] < 128) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(30)], TitleMng.ChapterScale[2], 128 - TitleMng.ChapterShadow[2], 1);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(31)], TitleMng.ChapterScale[2], 128 - TitleMng.ChapterShadow[2], 1);
                }
                else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(32)], TitleMng.ChapterScale[2], TitleMng.ChapterShadow[2] - 128, 2);
                    lpPacket =
                        DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(33)],
                                    TitleMng.ChapterScale[2], TitleMng.ChapterShadow[2] - 128, 2);
                }
#ifdef VERSION_JPN
                if (TitleMng.MaxLevel[2] == 4) {
                    if (TitleMng.ChapterShadow[2] < 128)
                        lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(44)], 1.0f, 128 - TitleMng.ChapterShadow[2], 1);
                    else
                        lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(45)], 1.0f, TitleMng.ChapterShadow[2] - 128, 2);
                }
#endif
            }






        }

        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0004.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(18)], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(21)],
                                   TitleMng.ChapterScale[0], TitleMng.ChapterAlpha[0], 0);
#ifdef VERSION_JPN
            if (TitleMng.MaxLevel[0] == 4)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(35)], 1.0f, TitleMng.ChapterAlpha[0], 0);
#endif



            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(25)],
                                   TitleMng.ChapterScale[1], TitleMng.ChapterAlpha[1], 0);
#ifdef VERSION_JPN
            if (TitleMng.MaxLevel[1] == 4)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(39)], 1.0f, TitleMng.ChapterAlpha[1], 0);
#endif



            if (TitleMng.MaxChapter > 2) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(29)],
                                       TitleMng.ChapterScale[2], TitleMng.ChapterAlpha[2], 0);
#ifdef VERSION_JPN
                if (TitleMng.MaxLevel[2] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(43)], 1.0f, TitleMng.ChapterAlpha[2], 0);
#endif
            }
        }




        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0006.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(20)], 1.0f, 128, 1);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(24)],
                                   TitleMng.ChapterScale[0], TitleMng.ChapterLight[0], 1);
#ifdef VERSION_JPN
            if (TitleMng.MaxLevel[0] == 4)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(38)], 1.0f, TitleMng.ChapterLight[0], 1);
#endif



            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(28)],
                                   TitleMng.ChapterScale[1], TitleMng.ChapterLight[1], 1);
#ifdef VERSION_JPN
            if (TitleMng.MaxLevel[1] == 4)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(42)], 1.0f, TitleMng.ChapterLight[1], 1);
#endif



            if (TitleMng.MaxChapter > 2) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(34)],
                                       TitleMng.ChapterScale[2], TitleMng.ChapterLight[2], 1);
#ifdef VERSION_JPN
                if (TitleMng.MaxLevel[2] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_TITLE(46)], 1.0f, TitleMng.ChapterLight[2], 1);
#endif
            }
        }





#ifndef VERSION_JPN
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_002.tm2"))) {
            int i;


            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
#ifdef VERSION_PAL
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[36], 1.0f, 128, 3);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterShadow[i] < 128 ? 128 - TitleMng.ChapterShadow[i] : TitleMng.ChapterShadow[i] - 128;
                unsigned short Mode = TitleMng.ChapterShadow[i] < 128 ? 1 : 3;

                if (GameSt.TextLanguage != TEXT_GERMAN || TitleMng.MaxLevel[i] < 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 37], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 40], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                } else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 46], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                }
                if (TitleMng.MaxLevel[i] >= 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 43], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                }







            }
        }

        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_001.tm2"))) {
            int i;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[36], 1.0f, 128, 0);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterAlpha[i];

                if (GameSt.TextLanguage != TEXT_GERMAN || TitleMng.MaxLevel[i] < 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 37], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 40], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                } else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 46], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                }
                if (TitleMng.MaxLevel[i] >= 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 43], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                }







            }
        }

        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_003.tm2"))) {
            int i;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[36], 1.0f, 128, 1);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterLight[i];

                if (GameSt.TextLanguage != TEXT_GERMAN || TitleMng.MaxLevel[i] < 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 37], TitleMng.ChapterScale[i],
                                           Alpha, 1);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 40], TitleMng.ChapterScale[i],
                                           Alpha, 1);
                } else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 46], TitleMng.ChapterScale[i],
                                           Alpha, 1);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i],
                                           Alpha, 1);
                }
                if (TitleMng.MaxLevel[i] >= 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 43], TitleMng.ChapterScale[i],
                                           Alpha, 1);
#elif defined(VERSION_KOR)
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[48], 1.0f, 128, 3);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterShadow[i] < 128 ? 128 - TitleMng.ChapterShadow[i] : TitleMng.ChapterShadow[i] - 128;
                unsigned short Mode = TitleMng.ChapterShadow[i] < 128 ? 1 : 3;

                if (TitleMng.MaxLevel[i] < 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                }
                else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 52], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 55], TitleMng.ChapterScale[i],
                                           Alpha, Mode);
                }







            }
        }

        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_001.tm2"))) {
            int i;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[48], 1.0f, 128, 0);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterAlpha[i];

                if (TitleMng.MaxLevel[i] < 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                }
                else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 52], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 55], TitleMng.ChapterScale[i],
                                           Alpha, 0);
                }







            }
        }

        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_003.tm2"))) {
            int i;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[48], 1.0f, 128, 1);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterLight[i];

                if (TitleMng.MaxLevel[i] < 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i],
                                           Alpha, 1);
                }
                else {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 52], TitleMng.ChapterScale[i],
                                           Alpha, 1);
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 55], TitleMng.ChapterScale[i],
                                           Alpha, 1);
#else
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[48], 1.0f, 128, 3);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterShadow[i] < 128 ? 128 - TitleMng.ChapterShadow[i] : TitleMng.ChapterShadow[i] - 128;
                unsigned short Mode = TitleMng.ChapterShadow[i] < 128 ? 1 : 3;

                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i], Alpha, Mode);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 52], TitleMng.ChapterScale[i], Alpha, Mode);
                if (TitleMng.MaxLevel[i] >= 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 55],
                                           TitleMng.ChapterScale[i], Alpha, Mode);
                }







            }
        }

        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_001.tm2"))) {
            int i;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[48], 1.0f, 128, 0);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterAlpha[i];

                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i], Alpha, 0);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 52], TitleMng.ChapterScale[i], Alpha, 0);
                if (TitleMng.MaxLevel[i] >= 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 55],
                                           TitleMng.ChapterScale[i], Alpha, 0);
                }







            }
        }

        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_003.tm2"))) {
            int i;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[48], 1.0f, 128, 1);
            for (i = 0; i < TitleMng.MaxChapter; i++) {
                unsigned char Alpha = TitleMng.ChapterLight[i];

                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 49], TitleMng.ChapterScale[i], Alpha, 1);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 52], TitleMng.ChapterScale[i], Alpha, 1);
                if (TitleMng.MaxLevel[i] >= 4) {
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[i + 55],
                                           TitleMng.ChapterScale[i], Alpha, 1);
#endif
                }







            }
        }
#endif


        FontDrawBegin(0);
        FsFontSetScale(0.8f, 0.8f);
        DrawMessage(GameSt.PlayerId + 34);































#ifndef VERSION_JPN
        FsFontSetScale(0.8f, 0.8f);
        DrawMessage(63);
#endif

        FontDrawEnd();
        break;



    case TITLE_MODE_IN:
    case TITLE_MODE:
    case TITLE_MODE_YESNO:
    case TITLE_MODE_OUT:
        if (TitleMng.State == TITLE_MODE_YESNO)
            lpPacket = DrawBlackSprite(lpPacket);


        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0000.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(6)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(7)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(8)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(9)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(10)], 1.2f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(11)], 1.2f, 128, 0);
#ifdef VERSION_JPN
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0006.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(12)], 1.0f, 128, 0);
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0009.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(13)], 1.0f, 128, 0);
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0001.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(14)], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(15)], 1.0f, 128, 0);
#endif
        }





















        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0019.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);

            if (TitleMng.State == TITLE_MODE_YESNO) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.YesNo + TEXPOS_MENU(20)], 1.0f, TitleMng.StartAlpha, 1);
            }

            else {
                if (TitleMng.MaxEquip || TitleMng.MaxPenance)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.SelectMode + TEXPOS_MENU(0)], 1.0f, TitleMng.StartAlpha, 1);
                else
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.SelectMode + TEXPOS_MENU(4)], 1.0f, TitleMng.StartAlpha, 1);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0007.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(16)], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(17)], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(18)], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(19)], 1.0f, 128, 0);
        }

        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0005.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (GameSt.PlayerId == 0) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(1)], 1.0f, 128, 2);

#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(1)], 1.0f, 128, 2);
                if (TitleMng.MaxLevel[0] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(11)], 1.0f, 128, 2);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(1)], 1.0f, 128, 2);
#endif



            }
            else if (GameSt.PlayerId == 1) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(4)], 1.0f, 128, 2);

#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(4)], 1.0f, 128, 2);
                if (TitleMng.MaxLevel[1] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(14)], 1.0f, 128, 2);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(4)], 1.0f, 128, 2);
#endif



            }
            else if (GameSt.PlayerId == 2) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(7)], 1.0f, 128, 2);
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(8)], 1.0f, 128, 2);
#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(8)], 1.0f, 128, 2);
                if (TitleMng.MaxLevel[2] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(17)], 1.0f, 128, 2);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(8)], 1.0f, 128, 2);
#endif
            }
        }




        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0004.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (GameSt.PlayerId == 0) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(0)], 1.0f, 128, 0);

#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(0)], 1.0f, 128, 0);
                if (TitleMng.MaxLevel[0] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(10)], 1.0f, 128, 0);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(0)], 1.0f, 128, 0);
#endif



            }
            else if (GameSt.PlayerId == 1) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(3)], 1.0f, 128, 0);

#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(3)], 1.0f, 128, 0);
                if (TitleMng.MaxLevel[1] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(13)], 1.0f, 128, 0);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(3)], 1.0f, 128, 0);
#endif



            }
            else if (GameSt.PlayerId == 2) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(6)], 1.0f, 128, 0);
#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(6)], 1.0f, 128, 0);
                if (TitleMng.MaxLevel[2] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(16)], 1.0f, 128, 0);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(6)], 1.0f, 128, 0);
#endif
            }
        }




        if ((lpTexMng = GetTexMngByName(NULL, "fe_ti_0006.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (GameSt.PlayerId == 0) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(2)], 1.0f, 128, 1);

#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(2)], 1.0f, 128, 1);
                if (TitleMng.MaxLevel[0] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(12)], 1.0f, 128, 1);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(2)], 1.0f, 128, 1);
#endif



            }
            else if (GameSt.PlayerId == 1) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(5)], 1.0f, 128, 1);

#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(5)], 1.0f, 128, 1);
                if (TitleMng.MaxLevel[1] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(15)], 1.0f, 128, 1);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(5)], 1.0f, 128, 1);
#endif



            }
            else if (GameSt.PlayerId == 2) {
#ifdef VERSION_PAL
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(9)], 1.0f, 128, 1);
#elif defined(VERSION_JPN)
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(9)], 1.0f, 128, 1);
                if (TitleMng.MaxLevel[2] == 4)
                    lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(18)], 1.0f, 128, 1);
#else
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MODE(9)], 1.0f, 128, 1);
#endif
            }



        }


#ifndef VERSION_JPN
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_002.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
#ifdef VERSION_PAL
            if (GameSt.TextLanguage != TEXT_GERMAN || TitleMng.MaxLevel[GameSt.PlayerId] < 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 71], 1.0f,
                                       128, 3);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 74], 1.0f,
                                       128, 3);
            } else {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f,
                                       128, 3);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f,
                                       128, 3);
            }
            if (TitleMng.MaxLevel[GameSt.PlayerId] >= 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.TextLanguage + 76], 1.0f,
                                       128, 3);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_001.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (GameSt.TextLanguage != TEXT_GERMAN || TitleMng.MaxLevel[GameSt.PlayerId] < 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 71], 1.0f,
                                       128, 0);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 74], 1.0f,
                                       128, 0);
            } else {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f,
                                       128, 0);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f,
                                       128, 0);
            }
            if (TitleMng.MaxLevel[GameSt.PlayerId] >= 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.TextLanguage + 76], 1.0f,
                                       128, 0);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_003.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (GameSt.TextLanguage != TEXT_GERMAN || TitleMng.MaxLevel[GameSt.PlayerId] < 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 71], 1.0f,
                                       128, 1);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 74], 1.0f,
                                       128, 1);
            } else {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f,
                                       128, 1);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f,
                                       128, 1);
            }
            if (TitleMng.MaxLevel[GameSt.PlayerId] >= 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.TextLanguage + 76], 1.0f,
                                       128, 1);
#elif defined(VERSION_KOR)
            if (TitleMng.MaxLevel[GameSt.PlayerId] < 4) {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 77], 1.0f, 128, 3);
            }
            else {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f, 128, 3);
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f, 128, 3);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_001.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (TitleMng.MaxLevel[GameSt.PlayerId] < 4) {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 77], 1.0f, 128, 0);
            }
            else {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f, 128, 0);
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f, 128, 0);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_003.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            if (TitleMng.MaxLevel[GameSt.PlayerId] < 4) {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 77], 1.0f, 128, 1);
            }
            else {
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f, 128, 1);
                lpPacket =
                    DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f, 128, 1);
#else
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 77], 1.0f, 128, 3);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f, 128, 3);
            if (TitleMng.MaxLevel[GameSt.PlayerId] >= 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f, 128, 3);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_001.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 77], 1.0f, 128, 0);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f, 128, 0);
            if (TitleMng.MaxLevel[GameSt.PlayerId] >= 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f, 128, 0);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "rubi_ti_003.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 77], 1.0f, 128, 1);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 80], 1.0f, 128, 1);
            if (TitleMng.MaxLevel[GameSt.PlayerId] >= 4) {
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[GameSt.PlayerId + 83], 1.0f,
                                       128, 1);
#endif
            }
        }
#endif


































        FontDrawBegin(0);
        FsFontSetScale(0.9f, 0.9f);
        if (TitleMng.MaxEquip || TitleMng.MaxPenance) {
            if (TitleMng.SelectMode == 0) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(13);
                DrawMessage(GameSt.GameLevel + 14);
                FsFontSetScale(0.9f, 0.9f);
            }
            else {
                DrawMessage(0);
                DrawMessage(GameSt.GameLevel + 1);
            }
            if (TitleMng.SelectMode == 1) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(18);
                DrawMessage(GameSt.StartEquip + 19);
                FsFontSetScale(0.9f, 0.9f);
            }
            else {
                DrawMessage(5);
                DrawMessage(GameSt.StartEquip + 6);
            }
            if (TitleMng.SelectMode == 2) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(21);
                DrawMessage(GameSt.PenanceMode + 22);
                FsFontSetScale(0.9f, 0.9f);
            }
            else {
                DrawMessage(8);
                DrawMessage(GameSt.PenanceMode + 9);
            }
            if (TitleMng.SelectMode == 3) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(25);
                FsFontSetScale(0.9f, 0.9f);
            }
            else {
                DrawMessage(12);
            }
        }

        else {
#if defined(VERSION_JPN) || defined(VERSION_KOR)
            short CursorX[5] = {264, 316, 388, 460, 512};
#else
            short CursorX[5] = {274, 306, 358, 410, 442};
            short CursorY[5] = {260, 245, 230, 215, 200};
#endif



            unsigned char Alpha[5] = {0, 48, 128, 48, 0};
            int Cursor, i, j;
            FONT_COLOR Color = {127, 127, 127, 127};









            DrawMessage(26);

            for (i = 0, j = 0; i < 4; i++, j++) {
                Cursor = (i + 6 - GameSt.GameLevel) % 4;
                if (i == 3 && TitleMng.MaxLevel[GameSt.PlayerId] == 3) {
                    if (GameSt.GameLevel < 2) j = 2;
                    else j = 0;
                }
                if (TitleMng.SelectFlag == 0) {
                    TitleMessageInfo[j + 27].X = CursorX[Cursor];

#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
                    TitleMessageInfo[j + 27].Y = CursorY[Cursor];
#endif

                    Color.a = Alpha[Cursor];
                    SetFontColor(Color);
                }
                else {
                    TitleMessageInfo[j + 27].X = CursorX[Cursor] * TitleMng.SelectRate +
                                                 CursorX[Cursor + 1] * (1.0f - TitleMng.SelectRate);
#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
                    TitleMessageInfo[j + 27].Y = CursorY[Cursor] * TitleMng.SelectRate +
                                                 CursorY[Cursor + 1] * (1.0f - TitleMng.SelectRate);
#endif
                    Color.a = Alpha[Cursor] * TitleMng.SelectRate + Alpha[Cursor + 1] * (1.0f - TitleMng.SelectRate);
                    SetFontColor(Color);
                }
                if (TitleMng.SelectMode == 0 && Cursor == 2) {
                    FsFontSetScale(1.0f, 1.0f);
                    TitleMessageInfo[j + 27].X -= 2;
                    TitleMessageInfo[j + 27].Y -= 1;
                    DrawMessage(j + 27);
                    TitleMessageInfo[j + 27].X += 2;
                    TitleMessageInfo[j + 27].Y += 1;
                    FsFontSetScale(0.9f, 0.9f);
                }
                else {
                    DrawMessage(j + 27);
                }
            }
            Color.a = 128;
            SetFontColor(Color);
            if (TitleMng.SelectMode == 1) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(33);
                FsFontSetScale(0.9f, 0.9f);
            }
            else {
                DrawMessage(31);
            }
        }

        if (TitleMng.SelectFlag == 0) {
            FsFontSetScale(0.8f, 0.8f);
            switch (TitleMng.SelectMode) {
            case 0:
                DrawMessage(GameSt.GameLevel + 37);
                break;
            case 1:
                if (TitleMng.MaxEquip)
                    DrawMessage(GameSt.StartEquip + 41);
                else
                    DrawMessage(46);
                break;
            case 2:
                DrawMessage(GameSt.PenanceMode + 43);
                break;
            case 3:
                DrawMessage(46);
                break;
            }
        }

        if (TitleMng.State == TITLE_MODE_YESNO) {

            FsFontSetAlignment(32);
            FsFontSetScale(0.83334f, 0.83334f);
            DrawMessage(58);
            if (TitleMng.YesNo == 0) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(61);
                FsFontSetScale(0.83334f, 0.83334f);
            }
            else {
                DrawMessage(59);
            }
            if (TitleMng.YesNo == 1) {
                FsFontSetScale(1.0f, 1.0f);
                DrawMessage(62);
                FsFontSetScale(0.83334f, 0.83334f);
            }
            else {
                DrawMessage(60);
            }

            FsFontSetAlignment(256);
        }























#ifndef VERSION_JPN
        FsFontSetScale(0.8f, 0.8f);
        DrawMessage(63);
#endif

        FontDrawEnd();
        break;

    case TITLE_BRIGHTNESS_IN:
    case TITLE_BRIGHTNESS:
    case TITLE_BRIGHTNESS_YESNO:
    case TITLE_BRIGHTNESS_OUT:

#ifdef VERSION_JPN
        sprintf(FileName, "fe_ki_000.tm2", TitleMng.TitleNo);
#else
        sprintf(FileName, "fe_ki_002.tm2", TitleMng.TitleNo);
#endif
        if ((lpTexMng = GetTexMngByName(NULL, FileName))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(24)], 1.0f, 128, 0);
#ifdef VERSION_JPN
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0006.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(29)], 1.0f, 128, 0);
        }
        if (TitleMng.State >= TITLE_BRIGHTNESS_YESNO) {
            if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0009.tm2"))) {
                unsigned char Alpha = TitleMng.State >= TITLE_BRIGHTNESS_YESNO ? 128 : 64;

                lpPacket = MakeTexPacket(lpPacket, lpTexMng);
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(30)], 1.0f, Alpha, 0);
            }
        }
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0001.tm2"))) {
            unsigned char Alpha = TitleMng.State >= TITLE_BRIGHTNESS_YESNO ? 128 : 64;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(31)], 1.0f, 128, 0);
            if (TitleMng.State >= TITLE_BRIGHTNESS_YESNO)
                lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(32)], 1.0f, Alpha, 0);
#endif
        }
























        sprintf(FileName, "fe_ki_001.tm2", TitleMng.TitleNo);
        if ((lpTexMng = GetTexMngByName(NULL, FileName))) {
            short Pos;

            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(25)], 1.0f, 128, 0);

            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(26)],
                                   (GameSt.Brightness + 100) / 200.0f, 128, 0);
            if (GameSt.Brightness == 100) Pos = 416;
            else if (GameSt.Brightness == -100) Pos = 218;
            else Pos = GameSt.Brightness + 317;
            TexPosInfo[TEXPOS_MENU(27)].x = Pos;
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TEXPOS_MENU(27)], 1.0f, 128, 20);
        }










        FontDrawBegin(0);
        FsFontSetScale(0.75f, 0.75f);
        DrawMessage(47);
        if (TitleMng.State >= TITLE_BRIGHTNESS_YESNO) {
            FsFontSetScale(0.9f, 0.9f);
            FsFontSetAlignment(32);
            DrawMessage(48);

            FsFontSetAlignment(256);
        }
        SetFontColor((FONT_COLOR){127, 127, 127, 127});

#ifndef VERSION_JPN
        FsFontSetScale(0.8f, 0.8f);
        if (TitleMng.State >= TITLE_BRIGHTNESS_YESNO)
            DrawMessage(63);
        else {
            DrawMessage(64);
        }
#endif
        FontDrawEnd();
        break;












    case TITLE_STORY_IN:
    case TITLE_STORY:
    case TITLE_STORY_OUT:
        if ((lpTexMng = GetTexMngByName(NULL, "story00.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawFullTexture(lpPacket, lpTexMng);
        }





























        if (TitleMng.State >= TITLE_STORY) { int i; float w;
            float h;
            float y;
            FONT_COLOR Color = {127, 127, 127, 127};
            unsigned short *lpMsg;

            FontDrawBegin(0);
            FsFontSetScale(0.8f, 0.8f);
#ifdef VERSION_PAL
            for (i = 0; i < StoryLineNum[GameSt.TextLanguage - 1]; i++) {
                y = 300.0f + 24.0f * i - 0.3f * TitleMng.Counter;
#elif defined(VERSION_JPN) || defined(VERSION_KOR)
            for (i = 0; i < 16; i++) {
                y = 300.0f + 24.0f * i - 0.2f * TitleMng.Counter;
#else
            for (i = 0; i < 26; i++) {
                y = 300.0f + 24.0f * i - 0.3f * TitleMng.Counter;
#endif
                if (y <= 300.0f && y >= 100.0f) {

                    if (y > 280.0f) Color.a = 127.0f * (1.0f - (y - 280.0f) / 20.0f);
                    else if (y < 120.0f) Color.a = 127.0f * (y - 100.0f) / 20.0f;
                    else Color.a = 127;
                    SetFontColor(Color);
                    lpMsg = KnMsgMng_GetMsgStr(i + 120200);
                    if (lpMsg) {

                        FsFontGetSize(&w, &h, lpMsg, 0);
                        FontPrintXY(0.5f * (512.0f - w), y, (char *)lpMsg); } }
            }
            FontDrawEnd();
        }

        break;

    case TITLE_SAVED_IN:
    case TITLE_SAVED:
    case TITLE_SAVED_OUT:
        FontDrawBegin(0);
        FsFontSetAlignment(32);
        FsFontSetScale(0.83334f, 0.83334f);
        DrawMessage(49);

        FsFontSetAlignment(256);
        FontDrawEnd();
        break;
    case TITLE_CARD_YESNO:
        if ((lpTexMng = GetTexMngByName(NULL, "fe_me_0019.tm2"))) {
            lpPacket = MakeTexPacket(lpPacket, lpTexMng);
            lpPacket = DrawTexture(lpPacket, lpTexMng, &TexPosInfo[TitleMng.YesNo + TEXPOS_MENU(22)], 1.0f, TitleMng.StartAlpha, 1);
        }

        FontDrawBegin(0);
        FsFontSetAlignment(32);
        FsFontSetScale(0.83334f, 0.83334f);
        DrawMessage(TitleMng.MsgNo);
        if (TitleMng.YesNo == 0) {
            FsFontSetScale(1.0f, 1.0f);
            DrawMessage(56);
            FsFontSetScale(0.83334f, 0.83334f);
        }
        else {
            DrawMessage(54);
        }
        if (TitleMng.YesNo == 1) {
            FsFontSetScale(1.0f, 1.0f);
            DrawMessage(57);
            FsFontSetScale(0.83334f, 0.83334f);
        }
        else {
            DrawMessage(55);
        }

        FsFontSetAlignment(256);
        FontDrawEnd();
        break;

    default:
        lpPacket = DrawBlackSprite(lpPacket);
        break;
    }

    lpMdlPacketMem = lpPacket;
}







static unsigned int *DrawSelectCursor(unsigned int *lpPacket, TEX_MNG *lpTexMng, int Cursor)
{
    TEXPOS *lpTexPosInfo = &TexPosInfo[Cursor + TEXPOS_TITLE(12)];
    CURSOR_INFO *lpCursorInfo;
    float Scale;
    unsigned char Alpha;

    if (GameSt.Sugoroku == 3) {
        Cursor = (Cursor + 6 - TitleMng.Select) % 4;
    }
    else {
        if (Cursor != 3)
            Cursor = (Cursor + 4 - TitleMng.Select) % 3 + 1;
        else {
            lpTexPosInfo = &TexPosInfo[(TitleMng.Select + 1) % 3 + TEXPOS_TITLE(12)];
            Cursor = 0;
        }
    }
    lpCursorInfo = &CursorInfo[Cursor];

    if (TitleMng.SelectFlag == 0) {
        if (Cursor == 0)
            return lpPacket;
        lpTexPosInfo->x = lpCursorInfo->Pos[TitleMng.TitleNo][0];
        lpTexPosInfo->y = lpCursorInfo->Pos[TitleMng.TitleNo][1];
        Scale = lpCursorInfo->Scale;
        Alpha = lpCursorInfo->Alpha * TitleMng.SelectAlpha;
    }
    else {
        CURSOR_INFO *lpCursorNextInfo = lpCursorInfo + 1;
        lpTexPosInfo->x = lpCursorInfo->Pos[TitleMng.TitleNo][0] * TitleMng.SelectRate + lpCursorNextInfo->Pos[TitleMng.TitleNo][0] * (1.0f - TitleMng.SelectRate);
        lpTexPosInfo->y = lpCursorInfo->Pos[TitleMng.TitleNo][1] * TitleMng.SelectRate + lpCursorNextInfo->Pos[TitleMng.TitleNo][1] * (1.0f - TitleMng.SelectRate);
        Scale = lpCursorInfo->Scale * TitleMng.SelectRate + lpCursorNextInfo->Scale * (1.0f - TitleMng.SelectRate);
        Alpha = TitleMng.SelectAlpha * (lpCursorInfo->Alpha * TitleMng.SelectRate + lpCursorNextInfo->Alpha * (1.0f - TitleMng.SelectRate));
    }

    return DrawTexture(lpPacket, lpTexMng, lpTexPosInfo, Scale, Alpha, 0);
}





static unsigned int *DrawTexture(unsigned int *lpPacket, TEX_MNG *lpTexMng, TEXPOS *lpTexPos,
                                 float Scale, unsigned char Alpha, unsigned short Mode)
{
    SPRITE SpriteData;
    sceVu0IVECTOR col = {128, 128, 128, Alpha};
    int ScaleX;
    int ScaleY;
#ifndef VERSION_JPN
    if (Mode == 3) {
        SetSprite(&SpriteData, (lpTexPos->x + 4) * 512 / 640 - 256, lpTexPos->y - 220, lpTexPos->w * 512 / 640, lpTexPos->h, col, lpTexMng->id, 0);
        Mode = 2;
    }

    else
#endif
        SetSprite(&SpriteData, lpTexPos->x * 512 / 640 - 256, lpTexPos->y - 224, lpTexPos->w * 512 / 640, lpTexPos->h, col, lpTexMng->id, 0);
    SpriteData.Alpha = Mode;
    if (Scale != 1.0f) {
        ScaleX = 0.5f * ((1.0f - Scale) * (SpriteData.ver[1][0] - SpriteData.ver[0][0]));
        ScaleY = 0.5f * ((1.0f - Scale) * (SpriteData.ver[2][1] - SpriteData.ver[0][1]));
        if (lpTexPos->Mode == 20) {
            SpriteData.ver[1][0] -= 2.0f * ScaleX;
            SpriteData.ver[3][0] -= 2.0f * ScaleX;
#ifndef VERSION_JPN
        }
        else if (lpTexPos->Mode == 30) {
            SpriteData.ver[0][1] += ScaleY;
            SpriteData.ver[1][1] += ScaleY;
            SpriteData.ver[2][1] -= ScaleY;
            SpriteData.ver[3][1] -= ScaleY;
#endif
        }
        else {
            SpriteData.ver[0][0] += ScaleX;
            SpriteData.ver[1][0] -= ScaleX;
            SpriteData.ver[2][0] += ScaleX;
            SpriteData.ver[3][0] -= ScaleX;
            SpriteData.ver[0][1] += ScaleY;
            SpriteData.ver[1][1] += ScaleY;
            SpriteData.ver[2][1] -= ScaleY;
            SpriteData.ver[3][1] -= ScaleY;
        }
    }

    switch (lpTexPos->Mode) {
    case 0:
        SpriteData.uv[0][0] = SpriteData.uv[2][0] = lpTexPos->u * 16;
        SpriteData.uv[1][0] = SpriteData.uv[3][0] = (lpTexPos->u + lpTexPos->w) * 16;
        SpriteData.uv[0][1] = SpriteData.uv[1][1] = lpTexPos->v * 16;
        SpriteData.uv[2][1] = SpriteData.uv[3][1] = (lpTexPos->v + lpTexPos->h) * 16;
        break;
    case 1:
#ifndef VERSION_JPN
    case 30:
#endif
        SpriteData.uv[0][0] = SpriteData.uv[1][0] = lpTexPos->u * 16;
        SpriteData.uv[2][0] = SpriteData.uv[3][0] = (lpTexPos->u + lpTexPos->h) * 16;
        SpriteData.uv[1][1] = SpriteData.uv[3][1] = lpTexPos->v * 16;
        SpriteData.uv[0][1] = SpriteData.uv[2][1] = (lpTexPos->v + lpTexPos->w) * 16;
        break;
    case 2:
        SpriteData.uv[0][0] = SpriteData.uv[2][0] = (lpTexPos->u + lpTexPos->w) * 16;
        SpriteData.uv[1][0] = SpriteData.uv[3][0] = lpTexPos->u * 16;
        SpriteData.uv[0][1] = SpriteData.uv[1][1] = lpTexPos->v * 16;
        SpriteData.uv[2][1] = SpriteData.uv[3][1] = (lpTexPos->v + lpTexPos->h) * 16;
        break;
    case 3:
        SpriteData.uv[0][0] = SpriteData.uv[2][0] = lpTexPos->u * 16;
        SpriteData.uv[1][0] = SpriteData.uv[3][0] = (lpTexPos->u + lpTexPos->w) * 16;
        SpriteData.uv[0][1] = SpriteData.uv[1][1] = (lpTexPos->v + lpTexPos->h) * 16;
        SpriteData.uv[2][1] = SpriteData.uv[3][1] = lpTexPos->v * 16;
        break;
    case 4:
        SpriteData.uv[0][0] = SpriteData.uv[2][0] = (lpTexPos->u + lpTexPos->w) * 16;
        SpriteData.uv[1][0] = SpriteData.uv[3][0] = lpTexPos->u * 16;
        SpriteData.uv[0][1] = SpriteData.uv[1][1] = (lpTexPos->v + lpTexPos->h) * 16;
        SpriteData.uv[2][1] = SpriteData.uv[3][1] = lpTexPos->v * 16;
        break;
    case 10:
        SpriteData.ver[1][0] = SpriteData.ver[0][0] + 3072;
        SpriteData.ver[3][0] = SpriteData.ver[2][0] + 3072;
        SpriteData.ver[2][1] = SpriteData.ver[0][1] + 1024;
        SpriteData.ver[3][1] = SpriteData.ver[1][1] + 1024;
        break;
    case 11:
        SpriteData.ver[1][0] = SpriteData.ver[0][0] + 8192;
        SpriteData.ver[3][0] = SpriteData.ver[2][0] + 8192;
        SpriteData.ver[2][1] = SpriteData.ver[0][1] + 7168;
        SpriteData.ver[3][1] = SpriteData.ver[1][1] + 7168;
        break;
    case 12:
        SpriteData.ver[1][0] = SpriteData.ver[0][0] + 8000;
        SpriteData.ver[3][0] = SpriteData.ver[2][0] + 8000;
        SpriteData.ver[2][1] = SpriteData.ver[0][1] + 1600;
        SpriteData.ver[3][1] = SpriteData.ver[1][1] + 1600;
        break;
    }

#ifdef VERSION_JPN
    if (lpTexPos->Mode == 1 || lpTexPos->Mode == 21)
#else
    if (lpTexPos->Mode == 1 || lpTexPos->Mode == 21 || lpTexPos->Mode == 30)
#endif
        lpPacket = MakeStripPacketUseSpr(&SpriteData, lpPacket);
    else
        lpPacket = MakeSpritePacketUseSpr(&SpriteData, lpPacket);

    return lpPacket;
}

static unsigned int *DrawFullTexture(unsigned int *lpPacket, TEX_MNG *lpTexMng) /* derived name */
{
    SPRITE SpriteData;
    int w;
    int h;
    sceVu0IVECTOR col = {128, 128, 128, 128};

    w = 1 << lpTexMng->lpTm2->tex0.TW;
    h = 1 << lpTexMng->lpTm2->tex0.TH;
    SetSprite(&SpriteData, -w / 2, -h / 2, w, h, col, lpTexMng->id, 0);
    return MakeSpritePacketUseSpr(&SpriteData, lpPacket);
}

static unsigned int *DrawBlackSprite(unsigned int *lpPacket) /* derived name */
{
    SPRITE SpriteData;

    SetSprite(&SpriteData, -256, -224, 512, 448, (sceVu0IVECTOR){0, 0, 0, 96}, 0, 0);
    return MakeSpritePacketUseSpr(&SpriteData, lpPacket);
}





















static void DrawMessage(int MsgInfoNo)
{
    TITLE_MESSAGE *lpMsgInfo = &TitleMessageInfo[MsgInfoNo];
    unsigned short *lpMsg = KnMsgMng_GetMsgStr(lpMsgInfo->MsgID); FONT_COLOR Color;
    FONT_COLOR Shadow = {0};
#ifdef VERSION_PAL
    float w;
    float h;
#endif

    if (lpMsg) {
        switch (MsgInfoNo) {
        case 50:
        case 51:
        case 52:
        case 53: {
#ifdef VERSION_PAL
            unsigned char Text[512];


            FsFontReplaceText(Text, lpMsg, GetNeedCluster(0));
            FsFontGetSize(&w, &h, lpMsg, 0);
            FontPrintXY(244.0f - 0.5f * w, lpMsgInfo->Y, (char *)Text);
#elif defined(VERSION_JPN)
            FontPrintXY(lpMsgInfo->X * 512 / 640, lpMsgInfo->Y, (char *)lpMsg, GetNeedCluster(0));
#else
            unsigned char Text[256];


            FsFontReplaceText(Text, lpMsg, GetNeedCluster(0));
            FontPrintXY(lpMsgInfo->X * 512 / 640, lpMsgInfo->Y, (char *)Text);
#endif




            break; }
#ifdef VERSION_PAL
        case 54:
        case 55:
        case 56:
        case 57:
            FsFontGetSize(&w, &h, lpMsg, 0);
            FontPrintXY(244.0f - 0.5f * w, lpMsgInfo->Y, (char *)lpMsg);
            break;
#endif
        case 49: {
#ifndef VERSION_PAL
            float w;
            float h;
#endif
            FsFontGetSize(&w, &h, lpMsg, 0);
            FontPrintXY(0.5f * (512.0f - w), 0.5f * (448.0f - h), (char *)lpMsg);

            break; }
#ifdef VERSION_PAL
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 31:
        case 32:
        case 33:
            FsFontGetSize(&w, &h, lpMsg, 0);
            GetFontColor(&Color);
            Shadow.a = Color.a;
            SetFontColor(Shadow);
            FsFontSetDisableColor();
            FontPrintXY(334.0f - 0.5f * w, lpMsgInfo->Y + 2, (char *)lpMsg);
            FsFontSetEnableColor();
            SetFontColor(Color);
            FontPrintXY(332.0f - 0.5f * w, lpMsgInfo->Y, (char *)lpMsg);
            break;
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
            FsFontGetSize(&w, &h, lpMsg, 0);
            GetFontColor(&Color);
            Shadow.a = Color.a;
            SetFontColor(Shadow);
            FsFontSetDisableColor();
            FontPrintXY(118.0f - 0.5f * w, lpMsgInfo->Y + 2, (char *)lpMsg);
            FsFontSetEnableColor();
            SetFontColor(Color);
            FontPrintXY(116.0f - 0.5f * w, lpMsgInfo->Y, (char *)lpMsg);
            break;
        case 47:
        case 48:
            FsFontGetSize(&w, &h, lpMsg, 0);
            GetFontColor(&Color);
            Shadow.a = Color.a;
            SetFontColor(Shadow);
            FsFontSetDisableColor();
            FontPrintXY(252.0f - 0.5f * w, lpMsgInfo->Y + 2, (char *)lpMsg);
            FsFontSetEnableColor();
            SetFontColor(Color);
            FontPrintXY(250.0f - 0.5f * w, lpMsgInfo->Y, (char *)lpMsg);
            break;
#endif
        default:
            GetFontColor(&Color);
            Shadow.a = Color.a;
            SetFontColor(Shadow);
            FsFontSetDisableColor();
            FontPrintXY((lpMsgInfo->X + 2) * 512 / 640, lpMsgInfo->Y + 2, (char *)lpMsg);
            FsFontSetEnableColor();
            SetFontColor(Color);
            FontPrintXY(lpMsgInfo->X * 512 / 640, lpMsgInfo->Y, (char *)lpMsg);
            break;
        }
    }
}







static void LoadTitleModel(void)
{
    struct _mdlmng *lpMdlMng;
    MDL_DATA *lpMdlData;
    int i;


    ReadMdlBndFile("menu/bnd/cloth00.bnd", 127, NULL);


    ReadMdlBndFile("title/tc001.bnd", 124, NULL);
    ReadMdlBndFile("title/tc002.bnd", 125, NULL);
    if (TitleMng.MaxChapter == 3)
        ReadMdlBndFile("title/tc003.bnd", 126, NULL);


    FileReadControl(0);

    lpMdlMng = &MdlMng[MDLMNG_DRAMA + 3];
    lpMdlData = &MdlData[MDLDATA_DRAMA + 3];

    if (lpMdlData->lpVmdHead) {

        SetMdlMng(lpMdlMng, lpMdlData);
        lpMdlMng->Pos[0] = 0.0f;
        lpMdlMng->Pos[1] = -3.7f;
        lpMdlMng->Pos[2] = 23.18f;
    }

    lpMdlMng = &MdlMng[MDLMNG_DRAMA];
    lpMdlData = &MdlData[MDLDATA_DRAMA];
    for (i = 0; i < 3; i++, lpMdlMng++, lpMdlData++) {
        if (lpMdlData->lpVmdHead)

            SetMdlMng(lpMdlMng, lpMdlData);
    }

    SetCharaPos(0);


    lpDrawMng->camPos[0] = lpDrawMng->camPos[1] = lpDrawMng->camPos[2] = lpDrawMng->camAng[0] =
        lpDrawMng->camAng[1] = lpDrawMng->camAng[2] = 0.0f;




    SetCameraFov(DEG2RAD(25.0f));
    DrawCalcView();

    InitPointLight();
    SetPointLightOn(0, (sceVu0FVECTOR){1.0f, 0.9f, 0.8f, 1.0f}, 3.0f);
    SetAmbientColor((sceVu0FVECTOR){0.08f, 0.08f, 0.08f, 1.0f});
}






static void SetCharaPos(int Mode)
{
    struct _mdlmng *lpMdlMng = &MdlMng[MDLMNG_DRAMA];
    int i;
    float Pos[3];

    if (TitleMng.MaxChapter == 3) {
        Pos[0] = -0.5f;
        Pos[1] = 0.5f;
        Pos[2] = 0.05f;
    }
    else {
        Pos[0] = -0.3f;
        Pos[1] = 0.3f;
    }

    if (Mode == 0) {
        for (i = 0; i < 3; i++, lpMdlMng++) {
            if (lpMdlMng->bUse) {

                lpMdlMng->bErase = 0;
                if (lpMdlMng->State[0] == 0) {

                    lpMdlMng->Pos[0] = Pos[i];
                    lpMdlMng->Pos[1] = 1.0f;
                    lpMdlMng->Pos[2] = 5.0f;
                    lpMdlMng->State[0] = 1;


                    CsMngRtaSetMat((unsigned int)lpMdlMng, g_UnitMat, 1);
                    PlayMi3(lpMdlMng);
                    CsMngStabilize((unsigned int)lpMdlMng, 30); } }
        }
    }
    else {
        for (i = 0; i < 3; i++, lpMdlMng++) {
            if (lpMdlMng->bUse) {

                if (i == GameSt.PlayerId) {
                    lpMdlMng->Pos[0] = -0.4f;
                    lpMdlMng->Pos[1] = 1.2f;
                    lpMdlMng->Pos[2] = 4.0f;
                    lpMdlMng->State[0] = 0;


                    CsMngRtaSetMat((unsigned int)lpMdlMng, g_UnitMat, 1);
                    PlayMi3(lpMdlMng);
                    CsMngStabilize((unsigned int)lpMdlMng, 30);
                }
                else
                    lpMdlMng->bErase = 1;
            }
        }
    }
}

static void FreeTitleModel(void) /* derived name */
{
    struct _mdlmng *lpMdlMng;
    MDL_DATA *lpMdlData;
    int i;

    lpMdlMng = &MdlMng[MDLMNG_DRAMA];
    for (i = 0; i < 4; i++, lpMdlMng++) {
        FreeMdlMng(lpMdlMng);
    }
    lpMdlData = &MdlData[MDLDATA_DRAMA];
    for (i = 0; i < 4; i++, lpMdlData++) {
        if (lpMdlData->lpVmdHead) {
            FreeMdlData(lpMdlData, 1);
        }
    }
}











static void DrawTitleModel(void)
{
    struct _mdlmng *lpMdlMng;
    int i;

    GameSt.GameMode = GAME_MODE_MENU;


    KnMenuWindMng_Update();

    CsMngUpdate();

    CsMngDraw();


    SetPointLight(0);


    lpMdlMng = &MdlMng[MDLMNG_DRAMA + 3];

    if (lpMdlMng->bUse) {


        PlayMi3(lpMdlMng);

        DrawModel(lpMdlMng);
    }


    SetPointLight(1);


    lpMdlMng = &MdlMng[MDLMNG_DRAMA];
    for (i = 0; i < 3; i++, lpMdlMng++) {
        if (lpMdlMng->bUse)

            if (!lpMdlMng->bErase) {


                PlayMi3(lpMdlMng);

                DrawModel(lpMdlMng); }
    }

    GameSt.GameMode = GAME_MODE_GAME;
}







static void SetPointLight(int Type)
{
    if (TitleMng.State < TITLE_MODE_IN) {
        switch (GameSt.PlayerId) {
        case 0: SetScreenPointLight(Type, &TexPosInfo[TEXPOS_TITLE(21)]); break;
        case 1: SetScreenPointLight(Type, &TexPosInfo[TEXPOS_TITLE(25)]); break;
        case 2: SetScreenPointLight(Type, &TexPosInfo[TEXPOS_TITLE(29)]);
            break; }
    }


    else if (TitleMng.State == TITLE_MODE_YESNO) {
        SetScreenPointLight(Type, &TexPosInfo[TitleMng.YesNo + TEXPOS_MENU(20)]);
    }

    else {
        if (TitleMng.MaxEquip || TitleMng.MaxPenance)
            SetScreenPointLight(Type, &TexPosInfo[TitleMng.SelectMode + TEXPOS_MENU(0)]);
        else
            SetScreenPointLight(Type, &TexPosInfo[TitleMng.SelectMode + TEXPOS_MENU(4)]);
    }
}






static void SetScreenPointLight(int Type, TEXPOS *lpTexPos)
{
    sceVu0FVECTOR Pos;
    float Radius;
    static float pl_a;

    if (Type == 0) {
        if (lpTexPos->Mode == 10) {
            Pos[0] = (lpTexPos->x + 96) / 64.0f - 5.0f;
            Pos[1] = (lpTexPos->y + 32) / 64.0f - 3.5f;
        }
        else {
            Pos[0] = (lpTexPos->x + lpTexPos->w / 2) / 64.0f - 5.0f;
            Pos[1] = (lpTexPos->y + lpTexPos->h / 2) / 64.0f - 3.5f;
        }
        Pos[2] = 20.0f;
        Pos[3] = 1.0f;

        Radius = 3.0f;
    }










    else {
        if (lpTexPos->Mode == 10) {
            Pos[0] = (lpTexPos->x + 96) / 320.0f - 1.0f;
            Pos[1] = (lpTexPos->y + 32) / 320.0f - 0.7f;
        }
        else {
            Pos[0] = (lpTexPos->x + lpTexPos->w / 2) / 320.0f - 1.0f;
            Pos[1] = (lpTexPos->y + lpTexPos->h / 2) / 320.0f - 0.7f;
        }

        if (TitleMng.State < TITLE_MODE_IN)
            Pos[2] = 4.0f;
        else
            Pos[2] = 3.0f;
        Pos[3] = 1.0f;

        Radius = 0.8f;
    }

    UpdatePointLightPos(0, Pos);


    pl_a += 0.6f * (float)pow(0.01f * (rand() % 100), 4.0);
    if (pl_a > PI) { pl_a -= PI; }



    UpdatePointLightRadius(0, Radius * (1.0f + 0.06f * (float)pow(sinf(pl_a), 2.0)));

}

/* Whether the player skips what is shown, once nothing is being read. */
static int CheckSkip(void) /* derived name */
{
    PADDATA *lpPad = lpPadData[GameSt.padport];

    if (FileCheckAsyncBusy()) {
        return 0;
    }
#if defined(VERSION_JPN) || defined(VERSION_KOR)
    if (lpPad->edge.set & 0x2008) {
#else
    if (lpPad->edge.set & 0x4008) {
#endif
        return 1;
    }
    return 0;
}

static int CheckDecide(void) /* derived name */
{
#if defined(VERSION_JPN) || defined(VERSION_KOR)
    return (lpPadData[GameSt.padport]->edge.set & 0x2008) ? 1 : 0;
#else
    return (lpPadData[GameSt.padport]->edge.set & 0x4008) ? 1 : 0;
#endif
}

static int CheckCancel(void) /* derived name */
{
#if defined(VERSION_JPN) || defined(VERSION_KOR)
    return (lpPadData[GameSt.padport]->edge.set & 0x4000) ? 1 : 0;
#else
    return (lpPadData[GameSt.padport]->edge.set & 0x2000) ? 1 : 0;
#endif
}

static int CheckStart(void) /* derived name */
{
    return (lpPadData[GameSt.padport]->edge.set & 0x0008) ? 1 : 0;
}

#ifdef VERSION_PAL
/* The choice of the language and of the display's rate, before anything else is shown. */
void SelectLanguage(void) /* derived name */
{
    PADDATA *lpPad;

    while (1) {
        lpPad = lpPadData[GameSt.padport];
        PadUpdate();

        if (lpPad->repeat.bit.Lup) {
            if (GameSt.TextLanguage == TEXT_ENGLISH)
                GameSt.TextLanguage = TEXT_GERMAN;
            else
                GameSt.TextLanguage--;
        } else if (lpPad->repeat.bit.Ldown) {
            if (GameSt.TextLanguage == TEXT_GERMAN)
                GameSt.TextLanguage = TEXT_ENGLISH;
            else
                GameSt.TextLanguage++;
        }

        if (DecideLanguage(lpPad))
            break;
        DrawSelectLanguage();
    }

    while (1) {
        lpPad = lpPadData[GameSt.padport];
        PadUpdate();

        if (lpPad->repeat.bit.Lup) {
            if (GameSt.Pal50Hz == 0)
                GameSt.Pal50Hz = 1;
            else
                GameSt.Pal50Hz--;
        } else if (lpPad->repeat.bit.Ldown) {
            if (GameSt.Pal50Hz == 1)
                GameSt.Pal50Hz = 0;
            else
                GameSt.Pal50Hz++;
        }

        if (DecideDisplay(lpPad))
            break;
        DrawSelectDisplay();
    }

    DrawDisplay();
}

/* Derived name: the image has no copy of this function. */
static int DecideLanguage(PADDATA *lpPad)
{
    if (lpPad->edge.bit.start || lpPad->edge.bit.Rright)
        return 1;
    return 0;
}

/* Derived name: the image has no copy of this function. */
static int DecideDisplay(PADDATA *lpPad)
{
    if (lpPad->edge.bit.start || lpPad->edge.bit.Rright) {
        if (GameSt.Pal50Hz == 0) {
            sceGsResetGraph(0, 1, 2, 0);
            ResetDraw();
        }
        return 1;
    }
    return 0;
}

static void DrawSelectLanguage(void) /* derived name */
{
    FontDrawBegin(1);
    DrawSelectString((unsigned char *)"Please select a language", 100.0f);
    DrawSelectString((unsigned char *)"Choisissez la langue", 120.0f);
    DrawSelectString((unsigned char *)"Bitte w\344hle eine Sprache", 140.0f);

    if (GameSt.TextLanguage == TEXT_ENGLISH)
        DrawSelectString((unsigned char *)"< English >", 200.0f);
    else
        DrawSelectString((unsigned char *)"English", 200.0f);
    if (GameSt.TextLanguage == TEXT_FRENCH)
        DrawSelectString((unsigned char *)"< Fran\347ais >", 230.0f);
    else
        DrawSelectString((unsigned char *)"Fran\347ais", 230.0f);
    if (GameSt.TextLanguage == TEXT_GERMAN)
        DrawSelectString((unsigned char *)"< Deutsch >", 260.0f);
    else
        DrawSelectString((unsigned char *)"Deutsch", 260.0f);

    FontDrawEnd();
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}
    DrawSynch();
    FlushCache(0);
}

static void DrawSelectDisplay(void) /* derived name */
{
    FontDrawBegin(1);
    switch (GameSt.TextLanguage) {
    case TEXT_ENGLISH:
        DrawSelectString((unsigned char *)"Would you like to display in", 120.0f);
        DrawSelectString((unsigned char *)"60 Hz Mode?", 140.0f);
        if (GameSt.Pal50Hz) {
            DrawSelectString((unsigned char *)"Yes", 200.0f);
            DrawSelectString((unsigned char *)"< No >", 230.0f);
        } else {
            DrawSelectString((unsigned char *)"< Yes >", 200.0f);
            DrawSelectString((unsigned char *)"No", 230.0f);
        }
        break;
    case TEXT_FRENCH:
        DrawSelectString((unsigned char *)"Voulez-vous afficher", 120.0f);
        DrawSelectString((unsigned char *)"l'image en mode 60 Hz ?", 140.0f);
        if (GameSt.Pal50Hz) {
            DrawSelectString((unsigned char *)"Oui", 200.0f);
            DrawSelectString((unsigned char *)"< Non >", 230.0f);
        } else {
            DrawSelectString((unsigned char *)"< Oui >", 200.0f);
            DrawSelectString((unsigned char *)"Non", 230.0f);
        }
        break;
    case TEXT_GERMAN:
        DrawSelectString((unsigned char *)"Soll die Darstellung in den 60Hz-Modus", 120.0f);
        DrawSelectString((unsigned char *)"umgeschaltet werden?", 140.0f);
        if (GameSt.Pal50Hz) {
            DrawSelectString((unsigned char *)"Ja", 200.0f);
            DrawSelectString((unsigned char *)"< Nein >", 230.0f);
        } else {
            DrawSelectString((unsigned char *)"< Ja >", 200.0f);
            DrawSelectString((unsigned char *)"Nein", 230.0f);
        }
        break;
    }

    FontDrawEnd();
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}
    DrawSynch();
    FlushCache(0);
}

/* What the display was set to. */
static void DrawDisplay(void) /* derived name */
{
    FontDrawBegin(1);
    switch (GameSt.TextLanguage) {
    case TEXT_ENGLISH:
        DrawSelectString((unsigned char *)"Screen display has been set to", 120.0f);
        if (GameSt.Pal50Hz)
            DrawSelectString((unsigned char *)"50 Hz Mode.", 140.0f);
        else
            DrawSelectString((unsigned char *)"60 Hz Mode.", 140.0f);
        break;
    case TEXT_FRENCH:
        DrawSelectString((unsigned char *)"L'affichage est maintenant", 120.0f);
        if (GameSt.Pal50Hz)
            DrawSelectString((unsigned char *)"en mode 50 Hz.", 140.0f);
        else
            DrawSelectString((unsigned char *)"en mode 60 Hz.", 140.0f);
        break;
    case TEXT_GERMAN:
        DrawSelectString((unsigned char *)"Die Bildschirmdarstellung", 120.0f);
        if (GameSt.Pal50Hz)
            DrawSelectString((unsigned char *)"erfolgt im 50Hz-Modus.", 140.0f);
        else
            DrawSelectString((unsigned char *)"erfolgt im 60Hz-Modus.", 140.0f);
        break;
    }

    FontDrawEnd();
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}
    DrawSynch();
    FlushCache(0);
}

/* Derived name: the image has no copy of this function. */
static void DrawSelectString(unsigned char *lpString, float Y)
{
    unsigned short Text[32];
    unsigned short *lpText = Text;
    float Width;
    float Height;

    while (*lpString)
        *lpText++ = *lpString++;
    *lpText = 0;

    FsFontGetSize(&Width, &Height, Text, 0);
    FontPrintXY(240.0f - Width * 0.5f, Y, (char *)Text);
}
#endif
/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists GameSt as used before lpPadData, which only a last function that uses GameSt
 * gives, and has char[2][4], char[3][8], char[4][8], char *[2], unsigned char[256] and unsigned
 * short[256], types no variable has. Each of these has the one use that lists it; the form of the
 * uses and the name are derived, and what the function did is not known. EasyTitleIndex, which is
 * listed for its initialiser alone, may have been its too.
 */
GAME_ST *EasyTitle(void) /* derived name */
{
    char OnOffStr[2][4] = {0};
    char LevelStr[3][8] = {0};
    char PlayerStr[4][8] = {0};
#ifdef VERSION_PAL
    /* pal's "English" stands before every other string of the file, so this function has it; the first is derived. */
    char *LanguageStr[2] = {"Japanese", "English"};
#else
    char *LanguageStr[2] = {0};
#endif
    unsigned char Text[256] = {0};
    unsigned short Msg[256] = {0};

    return &GameSt;
}
