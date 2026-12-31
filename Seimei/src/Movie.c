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

#ifdef VERSION_JPN
static char MovieFilePath[5][128] = {
    "opening.pss", "ending00.pss", "ending01.pss", "ending02.pss", "mid.pss",
};
#else
static unsigned char *MovieFilePath[5] = {
    (unsigned char *)"opening.pss",  (unsigned char *)"ending00.pss",
    (unsigned char *)"ending01.pss", (unsigned char *)"ending02.pss",
    (unsigned char *)"mid.pss",
};

#ifndef VERSION_KOR
static unsigned char *MovieFilePathEnglish[5] = {
    (unsigned char *)"opening.pss",  (unsigned char *)"ending0e.pss",
    (unsigned char *)"ending1e.pss", (unsigned char *)"ending2e.pss",
    (unsigned char *)"mide.pss",
};
#endif

static unsigned char *MovieMessagePath[5] = {
    (unsigned char *)"",
#ifdef VERSION_KOR
    (unsigned char *)"mso/kr/ending00.mso",
    (unsigned char *)"mso/kr/ending01.mso",
    (unsigned char *)"mso/kr/ending02.mso",
    (unsigned char *)"mso/kr/mid.mso",
#else
    (unsigned char *)"mso/us/ending00.mso",
    (unsigned char *)"mso/us/ending01.mso",
    (unsigned char *)"mso/us/ending02.mso",
    (unsigned char *)"mso/us/mid.mso",
#endif
};
#endif

static unsigned char s_MovieMessageEndFlag = 0;
static void *s_pMovieMessage = NULL;
static void *s_pMovieMessageWork = NULL;
static MOVIE_PLAY MoviePlay;

static int InitMovie(void *lpWork);
static int StartupMovie(void);
static int CheckMoviePad(void);
static int StartMovie(void);
static int PlayMovie(unsigned char *lpPath);
#ifndef VERSION_JPN
static void LoadMovieMessage(int MovieId);
static void SetMovieMessageMovie(void);
static void ClearMovieMessage(void);
#endif
static void _MovieMessage(int);

static int InitMovie(void *lpWork)
{
    MOVIE_PLAY *lpMovie = lpWork;

    memset(lpMovie, 0, sizeof(MOVIE_PLAY));

    MoviePlay.sizeBuf = fsmpg_GetRequiredBufferSize(2, 0);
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

#ifdef VERSION_JPN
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
static int StartupMovie(void)
{
    if (!fsmpg_Startup(MoviePlay.lpBuf, MoviePlay.sizeBuf, GetVagMasterVolume(0), 2, 0, 0, 0))
        return 0;

    fsmpg_SetPriority(64);
    return 1;
}

/* Derived name: the image has no copy of this function. */
static int StartMovie(void)
{
    return fsmpg_MovieStart((char *)MoviePlay.path, MoviePlay.lpBuf, MoviePlay.sizeBuf,
                            CheckMoviePad, GetVagMasterVolume(0), 2, 0, 0, 0) != 0;
}

/* Derived name: the image has no copy of this function. */
static int PlayMovie(unsigned char *lpPath)
{
    if (!InitMovie(&MoviePlay))
        return 0;

    sprintf((char *)MoviePlay.path, "%s%s", GetRootPath(), lpPath);
    StringCorrectPath4Disc((char *)MoviePlay.path, 1);

    SND_RebootSpu2();

    if (!StartupMovie())
        return 0;
    if (StartMovie() == 0)
        return 0;

    fsmpg_Quit();
    SND_SetVol(0, 127);
    MemFree(MoviePlay.lpBuf);
    memset(&MoviePlay, 0, sizeof(MoviePlay));

    return 1;
}




int SetKuonMovie(int MovieId)
{
#ifdef VERSION_JPN
    if (PlayMovie((unsigned char *)MovieFilePath[MovieId])) {
        TransFontTex();
        ResetDraw();
        Vu1SendProg();
        return 1;
    }
    return 0;
#else

    int MovieMessage = MovieId != 0;
    int Play;




    if (MovieMessage) {
        LoadMovieMessage(MovieId);
        SetMovieMessageMovie();
    }


#ifdef VERSION_KOR
    Play = PlayMovie(MovieFilePath[MovieId]);
#else
    if (GameSt.VoiceLanguage == 1)
        Play = PlayMovie(MovieFilePathEnglish[MovieId]);

    else
        Play = PlayMovie(MovieFilePath[MovieId]);
#endif

    if (MovieMessage)
        ClearMovieMessage();


    if (Play) {

        TransFontTex();

        ResetDraw();
        Vu1SendProg();
    }

    return Play;
#endif
}






static void _MovieMessage(int)
{


    if (!s_pMovieMessageWork && s_MovieMessageEndFlag == 1)

        return;


    if (fsmmo_Exec()) s_MovieMessageEndFlag = 1;
}
