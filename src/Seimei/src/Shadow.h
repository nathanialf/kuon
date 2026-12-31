/*
 * Shadow.h
 *
 * The shadow maps of the models. The image does not name its headers: this one's name is derived
 * from the source's.
 */
#ifndef SEIMEI_SHADOW_H
#define SEIMEI_SHADOW_H

#include "Model.h"
#include "Vmd.h"

extern sceVu0FVECTOR gShadowDir;

void InitShadowMatrix(void);
unsigned int *MakePresetShadowObjPacket(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj);
void DrawShadow(void);
void MGDrawShadow(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_SHADOW_H */
