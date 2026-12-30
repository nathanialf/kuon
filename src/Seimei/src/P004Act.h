/*
 * P004Act.h
 *
 * Declarations of P004Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P004ACT_H
#define SEIMEI_P004ACT_H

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

void P004ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
float Math_VectorToAngle(float xx, float zz);

#endif /* SEIMEI_P004ACT_H */
