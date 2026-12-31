/*
 * Fade.h (header name derived: the image names only Fade.c)
 *
 * The screen fade, and what runs between the fade out and the fade in.
 */
#pragma once

#include "sce/libvu0.h"

typedef struct {
    sceVu0IVECTOR Col;
    unsigned char Type;
    unsigned char unused[3];
    int Timer;
    int OutEnd;
    int StartIn;
    float AlphaStep;
    float Alpha;
    void (*lpMidFunc)(void);
    void (*lpEndFunc)(void);
} FADE_MNG; /* derived name */

extern FADE_MNG FadeMng;

void InitFadeControl(void);
unsigned int CheckFadeEnd(void);
void SetFadeMng(unsigned char Type, int *Col, int Timer, void (*lpMidFunc)(void),
                void (*lpEndFunc)(void), int OutEnd, int StartIn);
void UpdateFadeMng(void);
void SetFadeDrama(int DramaId);
int GetFadeDrama(void);
int CheckNowFade(int Type);
int CheckFadeType(void);
void SetFadeSceneLoad(int SceneNo, int CamId);
void SetFadeMovieLoad(int SceneNo, int CamId, int MovieId);
