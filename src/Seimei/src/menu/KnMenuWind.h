/*
 * KnMenuWind.h
 *
 * The wind that moves the menu's flames. The image does not name its headers: this one's name is
 * derived from the source it declares for (KnMenuWind.c).
 */
#ifndef SEIMEI_KNMENUWIND_H
#define SEIMEI_KNMENUWIND_H

#include "Pad.h"
#include "PointLight.h"
#include "fslibvu0.h"
#include "sce/libvu0.h"

extern sceVu0FVECTOR g_ZeroVec;
extern PADDATA *lpPadData[2]; /* Pad.c */

int KnMenuWindMng_Init(void);
void KnMenuWindMng_SetTopWindRate(void);
int KnMenuWindMng_Update(void);
int KnMenuWindMng_Delete(void);
int KnMenuWindMng_GetWindVec(float *wind_vec, float *pos, int id);

#endif /* SEIMEI_KNMENUWIND_H */
