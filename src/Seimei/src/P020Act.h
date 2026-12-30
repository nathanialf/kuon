/*
 * P020Act.h
 *
 * Declarations of P020Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P020ACT_H
#define SEIMEI_P020ACT_H

#include "Ene.h"
#include "Param.h"

float sqrtf(float x);

struct SFX_ADD_CREATE_DATA_ {
    struct _mdlmng *pCreater; /* 0 */
};

void P020ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
extern float V0[4];
int SFX_Create_OnAng(unsigned short sfx_idx_, float *vPos_, float *vAng_);
int SFX_Create_OnDir_Dmg2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                          unsigned char dmg_id_, unsigned char atk_no_,
                          struct SFX_ADD_CREATE_DATA_ *pAddData_);
float Math_VectorToAngle(float xx, float zz);
float Math_GetAngleDist(float ang1, float ang2);
float CheckHitObstructMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, float High);

#endif /* SEIMEI_P020ACT_H */
