/*
 * fslibvu0.h: declarations of fslibvu0.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef FSLIBVU0_H
#define FSLIBVU0_H

#include "sce/libvu0.h"

void fsvu0_CopyVectorF(float *v0, const float *v1);
void fsvu0_MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);
void fsvu0_ApplyMatrix(float *v0, sceVu0FMATRIX m0, const float *v1);
void fsvu0_AddVector(float *v0, const float *v1, const float *v2);
void fsvu0_SubVector(float *v0, const float *v1, const float *v2);
void fsvu0_ScaleVector(float *v0, const float *v1, float s);
void fsvu0_OuterProduct(float *op, const float *v0, const float *v1);
void fsvu0_Normalize(float *v0, const float *v1);

#endif /* FSLIBVU0_H */
