#include "Main.h"
#include "Binder.h"
#include "ClothSimulator.h"
#include "Draw.h"
#include "Fade.h"
#include "File.h"
#include "Filter.h"
#include "Font.h"
#include "Game.h"
#include "ItemMng.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Load.h"
#include "Memory.h"
#include "MemoryCard.h"
#include "MenuTD.h"
#include "MiniGame/MiniGame.h"
#include "Model.h"
#include "Movie.h"
#include "MultiStm.h"
#include "Pad.h"
#include "Scene.h"
#include "Script.h"
#include "Sound/Sec.h"
#include "Sound/Snd.h"
#include "Sound/VagStm.h"
#include "String.h"
#include "Tex.h"
#include "TexEffect.h"
#include "Title.h"
#include "TmpMenu.h"
#include "Vu1.h"
#if defined(VERSION_USA) || defined(VERSION_PAL)
#include "sce/ck01.h"
#endif
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/libcdvd.h"
#include "sce/libdev.h"
#include "sce/libdma.h"
#include "sce/sifrpc.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "sce/stdlib.h"
#include "sce/string.h"
#include "sfx/Sfx.h"



GAME_ST GameSt;
static int gTime;
static int GoToTitleFlag = 0;
static int GoToEndingFlag = 0;

static void Timer0Handler(void);
static void SifLoadModule(void);
static void LoadModule(char *lpName);
static void RebootIop(void);
static void InitGameSt(int argc, char **argv);
static void InitTimer0(void);







































































int main(int argc, char **argv)
{
    int LoopRet = 0;
    int FirstRead;
    unsigned char MovieId;
#if defined(VERSION_USA) || defined(VERSION_PAL)
    int CheckId;     /* derived name */
    int CheckResult; /* derived name */
#endif








    MemInit();




    InitFileSystem();





    RebootIop();

#if defined(VERSION_USA) || defined(VERSION_PAL)
    CheckId = ck01Check(&CheckResult);
#endif


    ChangeThreadPriority(GetThreadId(), 64);


    ReadRootPath(argv[0]);




    sceDmaReset(1);

    sceVpu0Reset();

    sceDevVif0Reset();

    DrawInit();


    Vu1Init();
    Vu1SendProg();


    DrawClearImage();



    SifLoadModule();



    InitGameSt(argc, argv);


    InitPad();


    InitFileRead();


    InitMemoryCard();


    ResetMdlPacketMem();


    InitTexMng();


    SetAllBindInfo();







    SND_Init();


    InitMultiStm();

    InitVagStm();


    SND_InitLoad();


    InitTimer0();
    InitPcrtc();


    InitMdlMng();









    DrawSetClearColor((int[4]){0, 0, 0, 0});








    FontInit(0);
#ifdef VERSION_PAL
    SelectLanguage();
#endif








    SFX_Initialize();


    TmpMenuMng_Init(&g_TmpMenuMng);


    InitFadeControl();


    InitSceneLoad();


    KnMsgMng_Initialize();

    KnMsgMng_Init();


    InitSavePointID();



    KnMenuMng_Initialize();

    KnMenuMng_Init(12);



    Menu_TD_Init();


    CsMngInitialize();
    CsMngInit();


    SND_SecLoadCommon();

#if defined(VERSION_USA) || defined(VERSION_PAL)
    if (0 <= CheckId && CheckResult)
    {
        return 0;
    }
#endif



    while (1)
    {
        GameSt.SystemCounter = 0;

        GoToTitleFlag = 0;
        GoToEndingFlag = 0;


        LoadTitleTexture();



        SetInitLoadScene(argc, argv);



        ClearEventFlag();


        ItemMng_Clear();




        LoadPrevTitleLoop(argc, argv);
        TitleLoop(LoopRet == 3);
        FreeTitleTexture();













        while (1)
        {
            if (GameSt.GameMode == GAME_MODE_MINIGAME)
            {




                InitGameData();

                LoadMiniGameData(argc, argv);


                LoadLoadingTexture();
                LoadingLoop();

                FreeLoadingTexture();


                InitMiniGameData();

                ResetMiniGameData();
                MiniGameLoop();



                FreeMiniGameData();
                LoopRet = 1;
                break;
            }






            FirstRead = 0;
            InitGameData();







            GameSt.sceneNo = lpSceneLoad->scene_id;
            LoadPrevGameLoop(argc, argv);


            while (1)
            {




                InitBloodStain();


                LoadLoadingTexture();

                LoadSceneData(GameSt.sceneNo, GameSt.PlayerId);

                LoadingLoop();


                FreeLoadingTexture();

                if (!FirstRead) {
                    FirstRead = 1;
                    InitGameDataAfterLoad();
                }
                ResetGameData();

                LoopRet = GameLoop();

                FreeSceneData();




                ResetMdlPacketMem();
                if (LoopRet)
                    break;
                if ((MovieId = GetLoadMovieId()))
                {

                    SetKuonMovie(MovieId - 1);

                    ClearLoadMovieId();
                }



            }
            FreePrevGameLoop();

            if (LoopRet == 1 || LoopRet == 3)



                break;
        }





        if (LoopRet == 3)
        {












#ifdef VERSION_JPN
            if (GameSt.PlayerId == 2) {
                LoadMovieMessage();
                SetMovieMessageMovie();
                SetKuonMovie(GameSt.PlayerId + 1);
                ClearMovieMessage();
            }
            else {
                SetKuonMovie(GameSt.PlayerId + 1);
            }
#else
            SetKuonMovie(GameSt.PlayerId + 1);
#endif
        }



        FreePrevTitleLoop();






    }

    return 0;
}

/* Derived name: the image has no copy of this function. */
static void InitTimer0(void)
{
    *T0_MODE = 0x1C1;
    *T0_COMP = 60000;
    AddIntcHandler(INTC_TIM0, (int (*)(int))Timer0Handler, -1);
    EnableIntc(INTC_TIM0);
    gTime = 0;
}




















static void Timer0Handler(void)
{
    gTime++;
    *T0_MODE |= 0x400;
}






unsigned int GetTime(void)
{
    return *T0_COUNT + gTime * 60000;
}






void ClearTime(void)
{
    *T0_COUNT = 0;
    gTime = 0;
}






static void SifLoadModule(void)
{
    LoadModule("iop\\sio2man.irx;1");

    LoadModule("iop\\padman.irx;1");
    LoadModule("iop\\libsd.irx;1");
    LoadModule("iop\\sdrdrv.irx;1");
    LoadModule("iop\\cdvdstm.irx;1");
    LoadModule("iop\\modmidi.irx;1");
    LoadModule("iop\\modhsyn.irx;1");
    LoadModule("iop\\mcman.irx;1");
    LoadModule("iop\\mcserv.irx;1");
    LoadModule("iop\\modsein.irx;1");
    LoadModule("iop\\fssd.irx;1");
    LoadModule("iop\\fssdsyth.irx;1");



    LoadModule("iop\\fsmfstrm.irx;1");
    LoadModule("iop\\fssdivag.irx;1");
}

/* Loads one IOP module from the disc.  Derived name: the image has no copy of this function. */
static void LoadModule(char *lpName)
{
    char Path[128];

    memset(Path, 0, sizeof(Path));
    sprintf(Path, "%s%s", GetRootPath(), lpName);
    StringCorrectPath4Disc(Path, 1);
    if (sceSifLoadModule(Path, 0, "") < 0)
        exit(0);
}

/* Restarts the IOP with the SDK's replacement image.  Derived name: the image has no copy of this function. */
static void RebootIop(void)
{
    char Path[128];

    memset(Path, 0, sizeof(Path));
    sprintf(Path, "%s", "cdrom0:\\iop\\ioprp280.img;1");
    StringCorrectPath4Disc(Path, 1);
    while (!sceSifRebootIop(Path))
        ;
    while (!sceSifSyncIop())
        ;
    InitFileSystem();
}






























static void InitGameSt(int argc, char **argv)
{
    int i;
    sceCdCLOCK rtc;

    memset(&GameSt, 0, sizeof(GameSt));

    GameSt.ShadowTest = 1;
    GameSt.DepthTest = 0;
    GameSt.GameLevel = 1;
    GameSt.AmbRate = 1.0f;




#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    GameSt.VoiceLanguage = GameSt.LastLanguage = VOICE_ENGLISH;
#ifdef VERSION_PAL
    GameSt.TextLanguage = TEXT_ENGLISH;
    GameSt.Pal50Hz = 1;
    ResetDraw();
#endif
#endif



    SetPadVibFlag(1);


    for (i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "@padviboff"))
            SetPadVibFlag(0);

    }


    GameSt.KeyConfType = 0;


    sceCdReadClock(&rtc);
    srand(rtc.second);




}






void SetKeyConfig(unsigned char Type)
{
    GameSt.KeyConfType = Type;
}






void SetGoToTitleFlag(void)
{
    GoToTitleFlag = 1;
}
















int CheckGoToTitleFlag(void)
{
    return GoToTitleFlag;
}






void SetGoToTitleFade(void)
{
    SetFadeMng(FADE_TITLE, (int[4]){0, 0, 0, 0}, 30, NULL, SetGoToTitleFlag, 0, 0);
    GameSt.Pause = 0;
    SND_RemoveSound();
}






void SetGoToEndingFlag(void)
{
    GoToEndingFlag = 1;
}
















int CheckGoToEndingFlag(void)
{
    return GoToEndingFlag;
}






void SetGoToEndingFade(void)
{
    SetFadeMng(FADE_OUT, (int[4]){0, 0, 0, 0}, 30, NULL, SetGoToEndingFlag, 0, 0);
    SND_RemoveSound();
}

/* The link removed this function.  The debug information's order of the file's variables has a use of
   GameSt behind SetGoToEndingFade.  Name, member and the form of the statement are derived; the rest
   of its text is not known. */
unsigned char GetKeyConfig(void) /* derived name */
{
    return GameSt.KeyConfType;
}
