/*
 * Fade.h (header name derived: the image names only Fade.c)
 *
 * The screen fade, and what runs between the fade out and the fade in.
 */
#pragma once

typedef struct {
    int Col[4];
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

/* The other sources' entry points this file calls, whose headers are not in the tree yet. */
int GetDramaReadFlag(void);                                        /* Drama.c */
void ReadDramaData(int sceneID, int dramaID, int bSetUp);          /* Drama.c */
void SetSceneLoad(unsigned short scene_id, unsigned short cam_id); /* Scene.c */
void SetLoadMovieId(unsigned char MovieId);                        /* Scene.c */
