/*
 * Draw.h (header name derived: the image names only Draw.c)
 *
 * The drawing of the models: the view, the lights and the packets of a model.
 */
#ifndef SEIMEI_DRAW_H
#define SEIMEI_DRAW_H

#include "DrawMng.h"
#include "Model.h"
#include "Vmd.h"

/* GS pixel formats. */
#define PSMCT32 0 /* derived name */
#define PSMCT24 1 /* derived name */
#define PSMT8H 27 /* derived name */
#define PSMZ24 49 /* derived name */

/* GS registers by address. */
#define GS_RGBAQ 1      /* derived name */
#define GS_FRAME_1 76   /* derived name */
#define GS_ST 2         /* derived name */
#define GS_XYZ2 5       /* derived name */
#define GS_CLAMP_1 8    /* derived name */
#define GS_ZBUF_1 78    /* derived name */
#define GS_BITBLTBUF 80 /* derived name */
#define GS_TRXPOS 81    /* derived name */
#define GS_TRXREG 82    /* derived name */
#define GS_TRXDIR 83    /* derived name */

/* Values of GS registers.  Derived names. */
#define GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm)                                           \
    ((unsigned long)(sbp) | ((unsigned long)(sbw) << 16) | ((unsigned long)(spsm) << 24) |         \
     ((unsigned long)(dbp) << 32) | ((unsigned long)(dbw) << 48) | ((unsigned long)(dpsm) << 56))
#define GS_SET_TRXREG(rrw, rrh) ((unsigned long)(rrw) | ((unsigned long)(rrh) << 32))
#define GS_SET_FRAME(fbp, fbw, psm, fbmsk)                                                         \
    ((unsigned long)((fbp) | ((fbw) << 16) | ((psm) << 24)) | ((unsigned long)(fbmsk) << 32))
#define GS_SET_ZBUF(zbp, psm, zmsk)                                                                \
    ((unsigned long)(zbp) | ((unsigned long)(psm) << 24) | ((unsigned long)(zmsk) << 32))
#define GS_SET_RGBAQ(r, g, b, a, q)                                                                \
    ((unsigned long)(r) | ((unsigned long)(g) << 8) | ((unsigned long)(b) << 16) |                 \
     ((unsigned long)(a) << 24) | ((unsigned long)(q) << 32))
#define GS_SET_ST(s, t) ((unsigned long)(s) | ((unsigned long)(t) << 32))
#define GS_SET_XYZ(x, y, z)                                                                        \
    ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx)                                               \
    ((unsigned long)(tbp) | ((unsigned long)(tbw) << 14) | ((unsigned long)(psm) << 20) |          \
     ((unsigned long)(tw) << 26) | ((unsigned long)(th) << 30) | ((unsigned long)(tcc) << 34) |    \
     ((unsigned long)(tfx) << 35))

void DrawInit(void);
void ResetDraw(void);
void DrawSetViewScreenClipMatrix(sceVu0FMATRIX m, sceVu0FMATRIX mc, sceVu0FMATRIX mcs, float fov,
                                 float ax, float ay, float cx, float cy, float zmin, float zmax,
                                 float nearz, float farz, float clipx, float clipy);
void DrawSetViewRange(void);
void DrawSetViewRange16(void);
void InitLightMat(void);
void SetFog(float FogNear, float FogFar, int *FogColor);
void DrawCalcView(void);
void DrawClearImage(void);
void DrawSynch(void);
void DrawSetClearColor(int *col);
void UpdateWorldMatrixNoAnim(struct _mdlmng *lpMdlMng, sceVu0FMATRIX ParentMat);
void UpdateWorldMatrixWithAnim(struct _mdlmng *lpMdlMng, void *lpAnimCtrlSt,
                               sceVu0FMATRIX ParentMat);
void DrawModel(struct _mdlmng *lpMdlMng);
unsigned int *SetCameraPacket(unsigned int *lpCurDMA);
unsigned int *SetDirLightPacket(unsigned int *lpCurDMA, float ModelScale, float ModelAlpha,
                                void *lpParam);
unsigned int *SetAmbientLightPacket(unsigned int *lpCurDMA, float ModelAlpha, void *lpParam);
unsigned int *SetMatrixPacket(unsigned int *lpCurDMA, void *lpVmdHeadSt, struct _mdlmng *lpMdlMng);
unsigned int CheckDrawModel(struct _mdlmng *lpMdlMng);
void SetAmbientColor(float *Amb);
void GetAmbientColor(sceVu0FVECTOR *Amb);
int CheckPointInBoundBox(float *Pos, struct _mdlmng *lpMdlMng);
void MakePresetMdlMatrix(struct _mdlmng *lpMdlMng);
int CheckDramaDrawModel(struct _mdlmng *lpMdlMng);
int CheckRiddleDrawModel(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_DRAW_H */
