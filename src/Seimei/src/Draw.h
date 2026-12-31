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

void DrawInit(void);
void ResetDraw(void);
void DrawSetViewScreenClipMatrix(float (*m)[4], float (*mc)[4], float (*mcs)[4], float fov,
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
void UpdateWorldMatrixNoAnim(struct _mdlmng *lpMdlMng, float (*ParentMat)[4]);
void UpdateWorldMatrixWithAnim(struct _mdlmng *lpMdlMng, void *lpAnimCtrlSt, float (*ParentMat)[4]);
void DrawModel(struct _mdlmng *lpMdlMng);
unsigned int *SetCameraPacket(unsigned int *lpCurDMA);
unsigned int *SetDirLightPacket(unsigned int *lpCurDMA, float ModelScale, float ModelAlpha,
                                void *lpParam);
unsigned int *SetAmbientLightPacket(unsigned int *lpCurDMA, float ModelAlpha, void *lpParam);
unsigned int *SetMatrixPacket(unsigned int *lpCurDMA, void *lpVmdHeadSt, struct _mdlmng *lpMdlMng);
unsigned int CheckDrawModel(struct _mdlmng *lpMdlMng);
void SetAmbientColor(float *Amb);
void GetAmbientColor(float (*Amb)[4]);
int CheckPointInBoundBox(float *Pos, struct _mdlmng *lpMdlMng);
void MakePresetMdlMatrix(struct _mdlmng *lpMdlMng);
int CheckDramaDrawModel(struct _mdlmng *lpMdlMng);
int CheckRiddleDrawModel(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_DRAW_H */
