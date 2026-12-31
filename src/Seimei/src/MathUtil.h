/*
 * MathUtil.h (header name derived: the image names only MathUtil.c)
 *
 * Distances, angles and stepping toward a target.
 */
#pragma once

/* A vector moved as one quadword.  Derived names. */
typedef struct {
    float v[4];
} __attribute__((aligned(16))) VECTOR_QW;

/* Sets a vector in one move.  Derived name. */
#define VECTOR_SET(vec, x, y, z, w)                                                                \
    (*(VECTOR_QW *)(vec) = *(VECTOR_QW *)(float[4]){(x), (y), (z), (w)})

#include "sce/libvu0.h"

float Math_GetPosToAngle(float *pos1, float *pos2);
unsigned int Math_GotoVector2(float *now, float *end, float per, float min, float max);
unsigned int Math_GotoVector(float *now, float *end, float add);
unsigned int Math_GotoVectorXZ(float *now, float *end, float add);
float Math_GetAngleDist(float ang1, float ang2);
float Math_GetAngle360(float ang);
float Math_GetDistXZ(float *v1, float *v2);
float Math_GetDist2(float *v1, float *v2);
float Math_GetDist(float *v1, float *v2);
float Math_GotoAngle(float FromAngle, float ToAngle, float Rate);
void Math_VectorToAngleXY(float *Ang, float *Vec);
float Math_VectorToAngle(float xx, float zz);

extern sceVu0FVECTOR V0;
extern sceVu0FVECTOR V1;
extern sceVu0FVECTOR VX;
extern sceVu0FVECTOR VY;
extern sceVu0FVECTOR VZ;
extern sceVu0FVECTOR VW;
extern sceVu0FMATRIX MRX0;
extern sceVu0FMATRIX MRX1;
