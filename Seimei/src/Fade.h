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

/* FADE_MNG.Type. OUT leaves the screen when its time is over, OUT_KEEP stays on it. */
#define FADE_IN 0       /* derived name */
#define FADE_OUT 1      /* derived name */
#define FADE_OUT_IN 2   /* derived name */
#define FADE_DRAMA 3    /* derived name: out, then the drama of SetFadeDrama is read */
#define FADE_SKIP 4     /* derived name: OUT_IN from where the fade of now stands */
#define FADE_OUT_KEEP 5 /* derived name */
#define FADE_SCENE 6    /* derived name: out, then the scene of SetFadeSceneLoad is read */
#define FADE_MOVIE 7    /* derived name: out, then the scene and movie of SetFadeMovieLoad */
#define FADE_DOOR 8     /* derived name: OUT_IN while a door is passed */
#define FADE_MENU_OUT 9 /* derived name */
#define FADE_TITLE 10   /* derived name: out, back to the title */
#define FADE_MENU_IN 11 /* derived name */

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
