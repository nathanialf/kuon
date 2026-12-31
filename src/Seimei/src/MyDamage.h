/*
 * MyDamage.h (header name derived: the image names only MyDamage.c)
 *
 * Damage dealt to the player character.
 */
#pragma once

#include "Model.h"

/* One hit: where, to whom, and which attack of the attacker's parameters. */
typedef struct {
    float DmgPos[4];
    struct _mdlmng *lpTarget;
    void *lpMasterPrm;
    unsigned char TeamNo;
    unsigned char AttackNo;
    unsigned short PauseTime;
    unsigned char bFinish;
    unsigned char unused[3];
    float PowerScl;
} __attribute__((aligned(16))) DAMAGE_PARAM; /* derived name */

int CheckMyDamage(struct _mdlmng *lpMy, struct _mdlmng *lpEne);
void SetMyDamageProc(void *lpDamageParam);
int CheckP030Counter(void *lpDamageParam, struct _mdlmng *lpMaster);

/* Of sfx/Sfx.c, whose header is not in the tree yet. */
int SFX_BurnModel(struct _mdlmng *pMdl_);
