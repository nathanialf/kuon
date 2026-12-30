/*
 * KnMenuWind.h
 *
 * The wind that moves the menu's flames. The image does not name its headers: this one's name is
 * derived from the source it declares for (KnMenuWind.c).
 */
#ifndef SEIMEI_KNMENUWIND_H
#define SEIMEI_KNMENUWIND_H

/* Declared here until their owners' headers land. */
void fsvu0_AddVector(float *v0, float *v1, float *v2); /* fslib/lib/fslibvu0.c */
void fsvu0_CopyVectorF(float *v0, float *v1);
void fsvu0_Normalize(float *v0, float *v1);
void fsvu0_ScaleVector(float *v0, float *v1, float s);
void fsvu0_SubVector(float *v0, float *v1, float *v2);

int KnMenuWindMng_Init(void);
void KnMenuWindMng_SetTopWindRate(void);
int KnMenuWindMng_Update(void);
int KnMenuWindMng_Delete(void);
int KnMenuWindMng_GetWindVec(float *wind_vec, float *pos, int id);

#endif /* SEIMEI_KNMENUWIND_H */
