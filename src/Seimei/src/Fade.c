#include "Fade.h"
#include "Drama.h"
#include "Main.h"
#include "Scene.h"
#include "Sprite.h"
#include "sce/stddef.h"
#include "sce/string.h"

static int FadeDramaId = -1;
static int FadeLoadScene = -1;
static int FadeLoadCam = -1;
static int FadeLoadMovie = -1;
FADE_MNG FadeMng;

void InitFadeControl(void)
{
    memset(&FadeMng, 0, sizeof(FadeMng));
    FadeDramaId = -1;
    FadeLoadScene = -1;
    FadeLoadCam = -1;
}

unsigned int CheckFadeEnd(void)
{
    return FadeMng.Timer == 0;
}

void SetFadeMng(unsigned char Type, int *Col, int Timer, void (*lpMidFunc)(void),
                void (*lpEndFunc)(void), int OutEnd, int StartIn)
{
    int NowFade = 0;

    if (FadeMng.Timer)
        NowFade = 1;
    else if (FadeMng.Type == 5)
        NowFade = 1;

    FadeMng.Type = Type;
    FadeMng.Timer = Timer;
    switch (FadeMng.Type) {
    case 0:
    case 11:
        FadeMng.Alpha = 128.0f;
        FadeMng.AlphaStep = 128.0f / Timer;
        FadeMng.Col[0] = Col[0];
        FadeMng.Col[1] = Col[1];
        FadeMng.Col[2] = Col[2];
        FadeMng.Col[3] = FadeMng.Alpha;
        break;

    case 1:
    case 3:
    case 7:
        FadeMng.Alpha = 0.0f;
        FadeMng.AlphaStep = 128.0f / Timer;
        FadeMng.Col[0] = Col[0];
        FadeMng.Col[1] = Col[1];
        FadeMng.Col[2] = Col[2];
        FadeMng.Col[3] = FadeMng.Alpha;
        break;

    case 10:
        FadeMng.Alpha = 0.0f;
        FadeMng.AlphaStep = 128.0f / (Timer - 3);
        FadeMng.Col[0] = Col[0];
        FadeMng.Col[1] = Col[1];
        FadeMng.Col[2] = Col[2];
        FadeMng.Col[3] = FadeMng.Alpha;
        break;
    case 6:
        FadeMng.Alpha = 0.0f;
        FadeMng.AlphaStep = 128.0f / ((float)Timer - (float)OutEnd - 3.0f);
        FadeMng.Col[0] = Col[0];
        FadeMng.Col[1] = Col[1];
        FadeMng.Col[2] = Col[2];
        FadeMng.Col[3] = FadeMng.Alpha;
        break;

    case 5:
        if (NowFade) {
            FadeMng.AlphaStep = (128.0f - FadeMng.Alpha) / Timer;
        } else {
            FadeMng.Alpha = 0.0f;
            FadeMng.AlphaStep = 128.0f / Timer;
            FadeMng.Col[0] = Col[0];
            FadeMng.Col[1] = Col[1];
            FadeMng.Col[2] = Col[2];
            FadeMng.Col[3] = FadeMng.Alpha;
        }
        break;

    case 9:
        if (NowFade) {
            FadeMng.AlphaStep = (128.0f - FadeMng.Alpha) / (Timer - 3);
        } else {
            FadeMng.Alpha = 0.0f;
            FadeMng.AlphaStep = 128.0f / (Timer - 3);
            FadeMng.Col[0] = Col[0];
            FadeMng.Col[1] = Col[1];
            FadeMng.Col[2] = Col[2];
            FadeMng.Col[3] = FadeMng.Alpha;
        }
        break;

    case 2:
    case 8:
        FadeMng.Alpha = 0.0f;
        FadeMng.OutEnd = Timer - OutEnd;
        FadeMng.StartIn = Timer - StartIn;
        FadeMng.AlphaStep = 128.0f / OutEnd;
        FadeMng.Col[0] = Col[0];
        FadeMng.Col[1] = Col[1];
        FadeMng.Col[2] = Col[2];
        FadeMng.Col[3] = FadeMng.Alpha;
        break;

    case 4:
        FadeMng.OutEnd = Timer - OutEnd;
        FadeMng.StartIn = Timer - StartIn;
        if (NowFade) {
            FadeMng.AlphaStep = (128.0f - FadeMng.Alpha) / OutEnd;
        } else {
            FadeMng.Alpha = 0.0f;
            FadeMng.Col[0] = Col[0];
            FadeMng.Col[1] = Col[1];
            FadeMng.Col[2] = Col[2];
            FadeMng.Col[3] = FadeMng.Alpha;
            FadeMng.AlphaStep = 128.0f / OutEnd;
        }
        break;
    }
    FadeMng.lpMidFunc = lpMidFunc;
    FadeMng.lpEndFunc = lpEndFunc;
}

void UpdateFadeMng(void)
{
    SPRITE SpFade;

    if (FadeMng.Timer == 0) {
        switch (FadeMng.Type) {
        case 5:
        case 3:
        case 9:
            FadeMng.Col[3] = FadeMng.Alpha;
            SetSprite(&SpFade, -256, -224, 512, 448, FadeMng.Col, 0, 0);
            MakeAndKickSpritePacket(&SpFade);
            break;
        }
        return;
    }

    FadeMng.Col[3] = FadeMng.Alpha;
    SetSprite(&SpFade, -256, -224, 512, 448, FadeMng.Col, 0, 0);
    MakeAndKickSpritePacket(&SpFade);

    if (GameSt.Pause != 1) {
        FadeMng.Timer--;

        switch (FadeMng.Type) {
        case 0:
        case 11:
            FadeMng.Alpha -= FadeMng.AlphaStep;
            if (FadeMng.Alpha < 0.0f)
                FadeMng.Alpha = 0.0f;
            break;
        case 1:
        case 5:
        case 9:
        case 10:
            FadeMng.Alpha += FadeMng.AlphaStep;
            if (FadeMng.Alpha > 128.0f)
                FadeMng.Alpha = 128.0f;
            break;
        case 3:
            FadeMng.Alpha += FadeMng.AlphaStep;
            if (FadeMng.Alpha > 128.0f)
                FadeMng.Alpha = 128.0f;
            if (FadeMng.Timer == 0 && FadeDramaId != -1) {
                if (!GetDramaReadFlag())
                    ReadDramaData(GameSt.sceneNo, FadeDramaId, 1);
                FadeDramaId = -1;
            }
            break;
        case 6:
            FadeMng.Alpha += FadeMng.AlphaStep;
            if (FadeMng.Alpha > 128.0f)
                FadeMng.Alpha = 128.0f;
            if (FadeMng.Timer == 0 && FadeLoadScene != -1) {
                SetSceneLoad(FadeLoadScene, FadeLoadCam);
                FadeLoadScene = -1;
                FadeLoadCam = -1;
            }
            break;
        case 7:
            FadeMng.Alpha += FadeMng.AlphaStep;
            if (FadeMng.Alpha > 128.0f)
                FadeMng.Alpha = 128.0f;
            if (FadeMng.Timer == 0 && FadeLoadMovie != -1) {
                SetSceneLoad(FadeLoadScene, FadeLoadCam);
                SetLoadMovieId(FadeLoadMovie);
                FadeLoadScene = -1;
                FadeLoadCam = -1;
                FadeLoadMovie = -1;
            }
            break;
        case 2:
        case 4:
        case 8:
            if (FadeMng.Timer < FadeMng.StartIn) {
                FadeMng.Alpha -= FadeMng.AlphaStep;
                if (FadeMng.Alpha < 0.0f) {
                    FadeMng.Alpha = 0.0f;
                }
            } else if (FadeMng.Timer >= FadeMng.OutEnd) {
                FadeMng.Alpha += FadeMng.AlphaStep;
                if (FadeMng.Alpha > 128.0f) {
                    FadeMng.Alpha = 128.0f;
                    FadeMng.AlphaStep = 128.0f / FadeMng.StartIn;
                }
                if (FadeMng.Timer == FadeMng.OutEnd + 1) {
                    if (FadeMng.lpMidFunc)
                        FadeMng.lpMidFunc();
                }
            }
            break;
        }
    }
    if (FadeMng.Timer == 0) {
        if (FadeMng.lpEndFunc)
            FadeMng.lpEndFunc();
    }
}

void SetFadeDrama(int DramaId)
{
    FadeDramaId = DramaId;
}

int GetFadeDrama(void)
{
    return FadeDramaId;
}

int CheckNowFade(int Type)
{
    if (FadeMng.Type == Type && FadeMng.Timer)
        return 1;
    return 0;
}

int CheckFadeType(void)
{
    return FadeMng.Type;
}

void SetFadeSceneLoad(int SceneNo, int CamId)
{
    FadeLoadScene = SceneNo;
    FadeLoadCam = CamId;
}

void SetFadeMovieLoad(int SceneNo, int CamId, int MovieId)
{
    FadeLoadScene = SceneNo;
    FadeLoadCam = CamId;
    FadeLoadMovie = MovieId;
}
