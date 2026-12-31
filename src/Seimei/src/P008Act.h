/*
 * P008Act.h
 *
 * Declarations of P008Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P008ACT_H
#define SEIMEI_P008ACT_H

#include "Anim.h"
#include "Ene.h"
#include "Param.h"

/* The player's model. */
static inline struct _mdlmng *GetPcMdl(void) /* derived name */
{
    return &MdlMng[160];
}

void P008ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
void NM_GetPcHeadPos(float *pos_);
void SfxCalc_PY_To_Dir(float pitch_, float yaw_, sceVu0FVECTOR *pDir_);
struct _mdlmng *SfxUtil_FindChar_Corn(int bEnemy, float *pos_, float *dir_, float range_,
                                      float theta_, int bEnableObstacle_);
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1);

#endif /* SEIMEI_P008ACT_H */
