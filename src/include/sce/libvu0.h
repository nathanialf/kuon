/*
 * sce/libvu0.h
 *
 * Declarations of libvu0.a's entry points, under the public name of the PS2
 * SDK header for them (libvu0.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBVU0_LIBVU0_H
#define SCE_LIBVU0_LIBVU0_H

/* The 16-byte aligned float quadword and 4x4 matrix the VU0 entry points
   work on, under the names the public PS2 SDK documentation gives them. */
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

typedef int sceVu0IMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0ApplyMatrix(sceVu0FVECTOR dst, sceVu0FMATRIX m, sceVu0FVECTOR src);
void sceVu0MulMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0OuterProduct(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
float sceVu0InnerProduct(sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0Normalize(sceVu0FVECTOR dst, sceVu0FVECTOR src);
void sceVu0TransposeMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src);
void sceVu0InversMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src);
void sceVu0DivVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float q);
void sceVu0DivVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src, float q);
void sceVu0InterVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b, float t);
void sceVu0AddVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0SubVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0MulVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0ScaleVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float scale);
void sceVu0TransMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, sceVu0FVECTOR tv);
void sceVu0CopyVector(sceVu0FVECTOR dst, sceVu0FVECTOR src);
void sceVu0CopyMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src);
void sceVu0FTOI4Vector(sceVu0IVECTOR dst, sceVu0FVECTOR src);
void sceVu0FTOI0Vector(sceVu0IVECTOR dst, sceVu0FVECTOR src);
void sceVu0ITOF4Vector(sceVu0FVECTOR dst, sceVu0IVECTOR src);
void sceVu0ITOF0Vector(sceVu0FVECTOR dst, sceVu0IVECTOR src);
void sceVu0UnitMatrix(sceVu0FMATRIX m);
void sceVu0RotMatrixZ(sceVu0FMATRIX dst, sceVu0FMATRIX src, float rz);
void sceVu0RotMatrixX(sceVu0FMATRIX dst, sceVu0FMATRIX src, float rx);
void sceVu0RotMatrixY(sceVu0FMATRIX dst, sceVu0FMATRIX src, float ry);
void sceVu0RotMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, sceVu0FVECTOR rot);
void sceVu0ClampVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float min, float max);
void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2,
                            sceVu0FVECTOR a);
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
                            float zmin, float zmax, float nearz, float farz);
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, int mode, float a, float b, float c);
void sceVu0RotTransPersN(sceVu0IVECTOR *dst, sceVu0FMATRIX m, sceVu0FVECTOR *src, int n, int mode);
void sceVu0RotTransPers(sceVu0IVECTOR dst, sceVu0FMATRIX m, sceVu0FVECTOR src, int mode);
void sceVu0CopyVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src);
void sceVu0InterVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b, float t);
void sceVu0ScaleVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src, float scale);
int sceVu0ClipScreen(sceVu0FVECTOR v);
int sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
int sceVu0ClipAll(sceVu0FVECTOR min, sceVu0FVECTOR max, sceVu0FMATRIX m, sceVu0FVECTOR *v, int n);
void sceVpu0Reset(void);

#endif /* SCE_LIBVU0_LIBVU0_H */
