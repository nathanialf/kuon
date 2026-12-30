/*
 * P025Act.h
 *
 * Declarations of P025Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P025ACT_H
#define SEIMEI_P025ACT_H

#include "Anim.h"
#include "Ene.h"
#include "Param.h"

/* What a damage function is given (Damage.c). */
typedef struct {
    sceVu0FVECTOR DmgPos;     /* 0 */
    struct _mdlmng *lpTarget; /* 16 */
    void *lpMasterPrm;        /* 20 */
    unsigned char TeamNo;     /* 24 */
    unsigned char AttackNo;   /* 25 */
    unsigned short PauseTime; /* 26 */
    unsigned char bFinish;    /* 28 */
    unsigned char unused[3];  /* 29 */
    float PowerScl;           /* 32 */
} DAMAGEPARAM;                /* derived name */

void P025ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
float Math_VectorToAngle(float xx, float zz);
int SFX_Create_OnAng_Attach(unsigned short sfx_idx_, float *vPos_, float *vAng_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);
extern float V0[4];
extern float VW[4];

#endif /* SEIMEI_P025ACT_H */
