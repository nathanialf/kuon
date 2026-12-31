/*
 * MathUtil.h (header name derived: the image names only MathUtil.c)
 *
 * Distances, angles and stepping toward a target.
 */
#pragma once

#include "sce/libvu0.h"

/* A vector moved as one quadword.  Derived names. */
typedef struct {
    sceVu0FVECTOR v;
} __attribute__((aligned(16))) VECTOR_QW;

/* Sets a vector in one move.  Derived name. */
#define VECTOR_SET(vec, x, y, z, w)                                                                \
    (*(VECTOR_QW *)(vec) = *(VECTOR_QW *)(sceVu0FVECTOR){(x), (y), (z), (w)})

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

#define PI 3.14159265f /* derived name */

/* Brings an angle back into -PI to PI.  Derived name. */
#define NORM_ANGLE(ang)                                                                            \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

/* The three angles of a vector brought back into -PI to PI.  Derived name: expanded where it is
   used, the image has no copy of it. */
static void NormAngles(float *Dst, float *Src)
{
    Dst[0] = NORM_ANGLE(Src[0]);
    Dst[1] = NORM_ANGLE(Src[1]);
    Dst[2] = NORM_ANGLE(Src[2]);
}

/* A matrix from a position, an angle and a scale.  Derived name. */
#define MAKE_MATRIX(mat, pos, ang, scl)                                                            \
    {                                                                                              \
        float _r[3];                                                                               \
        float _s[3];                                                                               \
        float _c[3];                                                                               \
        NormAngles(_r, (ang));                                                                     \
        _s[0] = sinf(_r[0]);                                                                       \
        _c[0] = cosf(_r[0]);                                                                       \
        _s[2] = sinf(_r[2]);                                                                       \
        _c[2] = cosf(_r[2]);                                                                       \
        _s[1] = sinf(_r[1]);                                                                       \
        _c[1] = cosf(_r[1]);                                                                       \
        (mat)[0][0] = (scl)[0] * _c[1] * _c[2];                                                    \
        (mat)[0][1] = (scl)[0] * _s[2];                                                            \
        (mat)[0][2] = (scl)[0] * -_s[1] * _c[2];                                                   \
        (mat)[0][3] = 0.0f;                                                                        \
        (mat)[1][0] = (scl)[1] * (_s[1] * _s[0] - _c[1] * _s[2] * _c[0]);                          \
        (mat)[1][1] = (scl)[1] * _c[2] * _c[0];                                                    \
        (mat)[1][2] = (scl)[1] * (_c[1] * _s[0] + _s[1] * _s[2] * _c[0]);                          \
        (mat)[1][3] = 0.0f;                                                                        \
        (mat)[2][0] = (scl)[2] * (_s[1] * _c[0] + _c[1] * _s[2] * _s[0]);                          \
        (mat)[2][1] = (scl)[2] * -_c[2] * _s[0];                                                   \
        (mat)[2][2] = (scl)[2] * (_c[1] * _c[0] - _s[1] * _s[2] * _s[0]);                          \
        (mat)[2][3] = 0.0f;                                                                        \
        (mat)[3][0] = (pos)[0];                                                                    \
        (mat)[3][1] = (pos)[1];                                                                    \
        (mat)[3][2] = (pos)[2];                                                                    \
        (mat)[3][3] = 1.0f;                                                                        \
    }

extern sceVu0FVECTOR V0;
extern sceVu0FVECTOR V1;
extern sceVu0FVECTOR VX;
extern sceVu0FVECTOR VY;
extern sceVu0FVECTOR VZ;
extern sceVu0FVECTOR VW;
extern sceVu0FMATRIX MRX0;
extern sceVu0FMATRIX MRX1;
