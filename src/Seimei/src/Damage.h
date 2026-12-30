/*
 * Damage.h (header name derived: the image names only Damage.c)
 *
 * One hit, as the damage functions of the player and the enemies receive it.
 */
#ifndef SEIMEI_DAMAGE_H
#define SEIMEI_DAMAGE_H

#include "Model.h"

typedef struct {
    float DmgPos[4];          /* 0 */
    struct _mdlmng *lpTarget; /* 16 */
    void *lpMasterPrm;        /* 20 */
    unsigned char TeamNo;     /* 24 */
    unsigned char AttackNo;   /* 25 */
    unsigned short PauseTime; /* 26 */
    unsigned char bFinish;    /* 28 */
    unsigned char unused[3];  /* 29 */
    float PowerScl;           /* 32 */
} DAMAGEPARAM;                /* derived name */

#endif /* SEIMEI_DAMAGE_H */
