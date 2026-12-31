#include "Movie.h"
#include "Draw.h"
#include "File.h"
#include "Font.h"
#include "Main.h"
#include "Memory.h"
#include "Pad.h"
#include "Snd.h"
#include "String.h"
#include "VagStm.h"
#include "Vu1.h"
#include "../../src/fslib/fsmpg/fsmpg.h"
#include "sce/stdio.h"
#include "sce/string.h"

typedef struct {
    unsigned char *lpBuf;
    int sizeBuf;
    unsigned char path[64];
    unsigned char bUse;
    unsigned char unused[3];
} MOVIE_PLAY; /* derived name */

#ifdef VERSION_PAL
/* By GameSt.Pal50Hz and GameSt.VoiceLanguage. */
static unsigned char *MovieFilePath[2][2][6] = {
    {
        {
            (unsigned char *)"opening.pss",
            (unsigned char *)"ending00.pss",
            (unsigned char *)"ending01.pss",
            (unsigned char *)"ending02.pss",
            (unsigned char *)"mid.pss",
            (unsigned char *)"indie.pss",
        },
        {
            (unsigned char *)"opening.pss",
            (unsigned char *)"ending0e.pss",
            (unsigned char *)"ending1e.pss",
            (unsigned char *)"ending2e.pss",
            (unsigned char *)"mide.pss",
            (unsigned char *)"indie.pss",
        },
    },
    {
        {
            (unsigned char *)"opening.pas",
            (unsigned char *)"ending00.pas",
            (unsigned char *)"ending01.pas",
            (unsigned char *)"ending02.pas",
            (unsigned char *)"mid.pas",
            (unsigned char *)"indie.pas",
        },
        {
            (unsigned char *)"opening.pas",
            (unsigned char *)"ending0e.pas",
            (unsigned char *)"ending1e.pas",
            (unsigned char *)"ending2e.pas",
            (unsigned char *)"mide.pas",
            (unsigned char *)"indie.pas",
        },
    },
};

/* By GameSt.Pal50Hz and GameSt.TextLanguage. */
static unsigned char *MovieMessagePath[2][3][5] = {
    {
        {
            (unsigned char *)"",
            (unsigned char *)"mso/us/ending00.mso",
            (unsigned char *)"mso/us/ending01.mso",
            (unsigned char *)"mso/us/ending02.mso",
            (unsigned char *)"mso/us/mid.mso",
        },
        {
            (unsigned char *)"",
            (unsigned char *)"mso/fr/ending00F.mso",
            (unsigned char *)"mso/fr/ending01F.mso",
            (unsigned char *)"mso/fr/ending02F.mso",
            (unsigned char *)"mso/fr/midF.mso",
        },
        {
            (unsigned char *)"",
            (unsigned char *)"mso/ge/ending00G.mso",
            (unsigned char *)"mso/ge/ending01G.mso",
            (unsigned char *)"mso/ge/ending02G.mso",
            (unsigned char *)"mso/ge/midG.mso",
        },
    },
    {
        {
            (unsigned char *)"",
            (unsigned char *)"mso/us/ending00PAL.mso",
            (unsigned char *)"mso/us/ending01PAL.mso",
            (unsigned char *)"mso/us/ending02PAL.mso",
            (unsigned char *)"mso/us/midPAL.mso",
        },
        {
            (unsigned char *)"",
            (unsigned char *)"mso/fr/ending00PALF.mso",
            (unsigned char *)"mso/fr/ending01PALF.mso",
            (unsigned char *)"mso/fr/ending02PALF.mso",
            (unsigned char *)"mso/fr/midPALF.mso",
        },
        {
            (unsigned char *)"",
            (unsigned char *)"mso/ge/ending00PALG.mso",
            (unsigned char *)"mso/ge/ending01PALG.mso",
            (unsigned char *)"mso/ge/ending02PALG.mso",
            (unsigned char *)"mso/ge/midPALG.mso",
        },
    },
#elif defined(VERSION_JPN)
static char MovieFilePath[5][128] = {
    "opening.pss", "ending00.pss", "ending01.pss", "ending02.pss", "mid.pss",
#elif defined(VERSION_KOR)
static unsigned char *MovieFilePath[5] = {
    (unsigned char *)"opening.pss",  (unsigned char *)"ending00.pss",
    (unsigned char *)"ending01.pss", (unsigned char *)"ending02.pss",
    (unsigned char *)"mid.pss",
};


static unsigned char *MovieMessagePath[5] = {
    (unsigned char *)"",
    (unsigned char *)"mso/kr/ending00.mso",
    (unsigned char *)"mso/kr/ending01.mso",
    (unsigned char *)"mso/kr/ending02.mso",
    (unsigned char *)"mso/kr/mid.mso",
#else
static unsigned char *MovieFilePath[5] = {
    (unsigned char *)"opening.pss",  (unsigned char *)"ending00.pss",
    (unsigned char *)"ending01.pss", (unsigned char *)"ending02.pss",
    (unsigned char *)"mid.pss",
};

static unsigned char *MovieFilePathEnglish[5] = {
    (unsigned char *)"opening.pss",  (unsigned char *)"ending0e.pss",
    (unsigned char *)"ending1e.pss", (unsigned char *)"ending2e.pss",
    (unsigned char *)"mide.pss",
};

static unsigned char *MovieMessagePath[5] = {
    (unsigned char *)"",
    (unsigned char *)"mso/us/ending00.mso",
    (unsigned char *)"mso/us/ending01.mso",
    (unsigned char *)"mso/us/ending02.mso",
    (unsigned char *)"mso/us/mid.mso",
#endif
};
static unsigned char s_MovieMessageEndFlag = 0;
static void *s_pMovieMessage = NULL;
static void *s_pMovieMessageWork = NULL;
static MOVIE_PLAY MoviePlay;

static int InitMovie(void *lpWork);
#ifdef VERSION_PAL
static int StartupMovie(void *lpWork, unsigned char *lpPath);
#else
static int StartupMovie(void);
#endif
static int CheckMoviePad(void);
#ifdef VERSION_PAL
static int StartMovie(void *lpWork);
#else
static int StartMovie(void);
#endif
static int PlayMovie(unsigned char *lpPath);
#ifndef VERSION_JPN
static void LoadMovieMessage(int MovieId);
static void SetMovieMessageMovie(void);
static void ClearMovieMessage(void);
#endif
static void _MovieMessage(int);

#ifdef VERSION_PAL
/* The type of the movie library's streams: 3 at 50 Hz.  Derived name: the image has no copy of this function. */
static unsigned short GetMovieType(void)
{
    return GameSt.Pal50Hz ? 3 : 2;
}
#endif

static int InitMovie(void *lpWork)
{
    MOVIE_PLAY *lpMovie = lpWork;

    memset(lpMovie, 0, sizeof(MOVIE_PLAY));

#ifdef VERSION_PAL
    lpMovie->sizeBuf = fsmpg_GetRequiredBufferSize(GetMovieType(), 0);
#else
    MoviePlay.sizeBuf = fsmpg_GetRequiredBufferSize(2, 0);
#endif
    lpMovie->lpBuf = MemAllocAlign(lpMovie->sizeBuf, 16);
    if (lpMovie->lpBuf == NULL)
        return 0;

    lpMovie->bUse = 1;
    return 1;
}

#ifdef VERSION_JPN
void LoadMovieMessage(void) /* derived name */
#else
/* Derived name: the image has no copy of this function. */
static void LoadMovieMessage(int MovieId)
#endif
{
    if (s_pMovieMessage)
        ClearMovieMessage();

#ifdef VERSION_PAL
    FileRead((char *)MovieMessagePath[GameSt.Pal50Hz][GameSt.TextLanguage - 1][MovieId], -1,
             (unsigned char **)&s_pMovieMessage, 1, 0, FILETYPE_MOVIE_MSG, 16);
#elif defined(VERSION_JPN)
    FileRead("title/StaffRoll.mso", -1, (unsigned char **)&s_pMovieMessage, 1, 0, FILETYPE_MOVIE_MSG, 16);
#else
    FileRead((char *)MovieMessagePath[MovieId], -1, (unsigned char **)&s_pMovieMessage, 1, 0,
             FILETYPE_MOVIE_MSG, 16);
#endif
}

#ifdef VERSION_JPN
void SetMovieMessageMovie(void)
#else
static void SetMovieMessageMovie(void)
#endif
{
    int size;

    if (s_pMovieMessage) {
        size = fsmmo_GetMemorySize(s_pMovieMessage);
        if (size) {
            s_pMovieMessageWork = MemAllocAlign(size, 16);
            if (s_pMovieMessageWork) {
                fsmmo_Initialize(s_pMovieMessage, s_pMovieMessageWork);
                fsmmo_SetBlurNum(2);
                s_MovieMessageEndFlag = 0;
                fsmpg_RegisterCallBack(_MovieMessage);
            }
        }
    }
}

#ifdef VERSION_JPN
void ClearMovieMessage(void) /* derived name */
#else
/* Derived name: the image has no copy of this function. */
static void ClearMovieMessage(void)
#endif
{
    fsmpg_RegisterCallBack(NULL);

    if (s_pMovieMessage)
        MemFree(s_pMovieMessage);
    if (s_pMovieMessageWork)
        MemFree(s_pMovieMessageWork);
    s_pMovieMessage = NULL;
    s_pMovieMessageWork = NULL;
}

















































































static int CheckMoviePad(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];

    PadUpdate();
    if (lpPad->edge.bit.start)
        return 1;

    return 0;
}

/* Derived name: the image has no copy of this function. */
#ifdef VERSION_PAL
static int StartupMovie(void *lpWork, unsigned char *lpPath)
#else
static int StartupMovie(void)
#endif
{
#ifdef VERSION_PAL
    MOVIE_PLAY *lpMovie = lpWork;

    sprintf((char *)MoviePlay.path, "%s%s", GetRootPath(), lpPath);
    StringCorrectPath4Disc((char *)MoviePlay.path, 1);

    SND_RebootSpu2();

    if (!fsmpg_Startup(lpMovie->lpBuf, lpMovie->sizeBuf, GetVagMasterVolume(0), GetMovieType(), 0, 0, 0))
#else
    if (!fsmpg_Startup(MoviePlay.lpBuf, MoviePlay.sizeBuf, GetVagMasterVolume(0), 2, 0, 0, 0))
#endif
        return 0;

    fsmpg_SetPriority(64);
    return 1;
}

/* Derived name: the image has no copy of this function. */
#ifdef VERSION_PAL
static int StartMovie(void *lpWork)
#else
static int StartMovie(void)
#endif
{
#ifdef VERSION_PAL
    MOVIE_PLAY *lpMovie = lpWork;

    return fsmpg_MovieStart((char *)lpMovie->path, lpMovie->lpBuf, lpMovie->sizeBuf, CheckMoviePad,
                            GetVagMasterVolume(0), GetMovieType(), 0, 0, 0) != 0;
#else
    return fsmpg_MovieStart((char *)MoviePlay.path, MoviePlay.lpBuf, MoviePlay.sizeBuf,
                            CheckMoviePad, GetVagMasterVolume(0), 2, 0, 0, 0) != 0;
#endif
}

/* Derived name: the image has no copy of this function. */
static int PlayMovie(unsigned char *lpPath)
{
    if (!InitMovie(&MoviePlay))
        return 0;

#ifdef VERSION_PAL
    if (!StartupMovie(&MoviePlay, lpPath))
#else
    sprintf((char *)MoviePlay.path, "%s%s", GetRootPath(), lpPath);
    StringCorrectPath4Disc((char *)MoviePlay.path, 1);

    SND_RebootSpu2();

    if (!StartupMovie())
#endif
        return 0;
#ifdef VERSION_PAL
    if (StartMovie(&MoviePlay) == 0)
#else
    if (StartMovie() == 0)
#endif
        return 0;

    fsmpg_Quit();
    SND_SetVol(0, 127);
    MemFree(MoviePlay.lpBuf);
    memset(&MoviePlay, 0, sizeof(MoviePlay));

    return 1;
}




int SetKuonMovie(int MovieId)
{
#ifdef VERSION_PAL

    int MovieMessage = MovieId != 0 && MovieId != 5;
    int Play;




    if (MovieMessage) {
        LoadMovieMessage(MovieId);
        SetMovieMessageMovie();
    }


    Play = PlayMovie(MovieFilePath[GameSt.Pal50Hz][GameSt.VoiceLanguage][MovieId]);

    if (MovieMessage)
        ClearMovieMessage();


    if (Play) {

#elif defined(VERSION_JPN)
    if (PlayMovie((unsigned char *)MovieFilePath[MovieId])) {
#elif defined(VERSION_KOR)

    int MovieMessage = MovieId != 0;
    int Play;




    if (MovieMessage) {
        LoadMovieMessage(MovieId);
        SetMovieMessageMovie();
    }


    Play = PlayMovie(MovieFilePath[MovieId]);

    if (MovieMessage)
        ClearMovieMessage();


    if (Play) {

#else

    int MovieMessage = MovieId != 0;
    int Play;




    if (MovieMessage) {
        LoadMovieMessage(MovieId);
        SetMovieMessageMovie();
    }


    if (GameSt.VoiceLanguage == 1)
        Play = PlayMovie(MovieFilePathEnglish[MovieId]);

    else
        Play = PlayMovie(MovieFilePath[MovieId]);

    if (MovieMessage)
        ClearMovieMessage();


    if (Play) {

#endif
        TransFontTex();
#ifndef VERSION_JPN

#endif
        ResetDraw();
        Vu1SendProg();
#ifdef VERSION_JPN
        return 1;
#endif
    }
#ifdef VERSION_JPN
    return 0;
#else

    return Play;
#endif
}






static void _MovieMessage(int)
{


    if (!s_pMovieMessageWork && s_MovieMessageEndFlag == 1)

        return;


    if (fsmmo_Exec()) s_MovieMessageEndFlag = 1;
}
