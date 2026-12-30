/*
 * KnMenuWind.h
 *
 * The wind that moves the menu's flames. The image does not name its headers: this one's name is
 * derived from the source it declares for (KnMenuWind.c).
 */
#ifndef SEIMEI_KNMENUWIND_H
#define SEIMEI_KNMENUWIND_H

#include "sce/libvu0.h"
#include "../Pad.h"

/* Declared here until their owners' headers land. */
void fsvu0_AddVector(float *v0, float *v1, float *v2); /* fslib/lib/fslibvu0.c */
void fsvu0_CopyVectorF(float *v0, float *v1);
void fsvu0_Normalize(float *v0, float *v1);
void fsvu0_ScaleVector(float *v0, float *v1, float s);
void fsvu0_SubVector(float *v0, float *v1, float *v2);

/* The lights of PointLight.c. */
typedef struct {
    unsigned char bUse;       /* 0 */
    unsigned char ShadowOff;  /* 1 */
    unsigned char unused0[2]; /* 2 */
    float Radius;             /* 4 */
    unsigned int unused1[2];  /* 8 */
    sceVu0FVECTOR Pos;        /* 16 */
    sceVu0FVECTOR Col;        /* 32 */
} POINTLIGHT;                 /* derived name */

extern sceVu0FVECTOR g_ZeroVec;
extern POINTLIGHT PointLightMng[16];
extern PADDATA *lpPadData[2]; /* Pad.c */

int KnMenuWindMng_Init(void);
void KnMenuWindMng_SetTopWindRate(void);
int KnMenuWindMng_Update(void);
int KnMenuWindMng_Delete(void);
int KnMenuWindMng_GetWindVec(float *wind_vec, float *pos, int id);

#endif /* SEIMEI_KNMENUWIND_H */
