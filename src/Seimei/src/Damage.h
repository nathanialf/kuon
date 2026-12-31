/*
 * Damage.h (header name derived: the image names only Damage.c)
 *
 * The attacks of a frame, and one hit as the damage functions of the player and the enemies
 * receive it.
 */
#ifndef SEIMEI_DAMAGE_H
#define SEIMEI_DAMAGE_H

#include "Model.h"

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

/* One attack: where it reaches, whose it is and what is called when it hits. */
typedef struct {
    struct _mdlmng *lpMaster; /* 0 */
    void *lpData;             /* 4 */
    float Size;               /* 8 */
    unsigned char TeamNo;     /* 12 */
    unsigned char AttackNo;   /* 13 */
    short DataId;             /* 14 */
    void (*lpFunc)();         /* 16 */
    int unused1[3];           /* 20 */
    float Pos[4];             /* 32 */
} DAMAGEMNG;                  /* derived name */

void InitDamageMng(void);
void SetDamageMng(struct _mdlmng *lpMaster, unsigned char ObjId, float (*lpHitPos)[4],
                  float HitSize, unsigned char TeamNo, void *lpData, void (*lpFunc)(), short DataId,
                  unsigned char AttackNo);
void DamageProc(void);

/* Of Peep.c, declared here until that source's header declares it. */
int StopPeepCamera(void);

#endif /* SEIMEI_DAMAGE_H */
