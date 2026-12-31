/*
 * P030Act.h
 *
 * Declarations of P030Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P030ACT_H
#define SEIMEI_P030ACT_H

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

void P030ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

#endif /* SEIMEI_P030ACT_H */
