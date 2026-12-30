/*
 * Ene.h
 *
 * Enemies (Ene.c, EneAct.c, EneThk.c). The image does not name its headers: this one's name is derived from the source
 * it declares for.
 */
#ifndef SEIMEI_ENE_H
#define SEIMEI_ENE_H

#include "Model.h"
#include "Pad.h"
#include "Param.h"

/* Act IDs, the index of ThkFunc, ActFunc and SetActFunc; EneAct.c fills the first nine. */
#define ENEACT_STAY 0    /* derived name */
#define ENEACT_WALK 1    /* derived name */
#define ENEACT_ATTACK 2  /* derived name */
#define ENEACT_DAMAGE 3  /* derived name */
#define ENEACT_DEAD 4    /* derived name */
#define ENEACT_APPEAR 5  /* derived name */
#define ENEACT_FREE 6    /* derived name */
#define ENEACT_REBIRTH 7 /* derived name */
#define ENEACT_GUARD 8   /* derived name */

/* An enemy's think, act and act-setting functions, by act ID. */
typedef struct {
    void (*ThkFunc[32])();    /* 0 */
    void (*ActFunc[32])();    /* 128 */
    void (*SetActFunc[32])(); /* 256 */
    unsigned char actID;      /* 384 */
    unsigned char actIDB;     /* 385 */
    unsigned char freeEnd;    /* 386 */
    unsigned char unused0[1]; /* 387 */
    int (*GetDmgAnimFunc)();  /* 388 */
    int (*CalcDmgFunc)();     /* 392 */
    void (*FrameLastFunc)();  /* 396 */
    void (*DramaStartFunc)(); /* 400 */
    void (*DramaEndFunc)();   /* 404 */
    int unused[2];            /* 408 */
} ENEFUNC;                    /* derived name */

typedef struct {
    ENEFUNC func;                      /* 0 */
    PADKEY key;                        /* 416 */
    sceVu0FVECTOR InitPos;             /* 432 */
    sceVu0FVECTOR DstPos;              /* 448 */
    float moveRange;                   /* 464 */
    float moveAngle;                   /* 468 */
    unsigned char bDash;               /* 472 */
    unsigned char Rebirth;             /* 473 */
    unsigned char bHitOff;             /* 474 */
    unsigned char bDead;               /* 475 */
    unsigned short stayTimer;          /* 476 */
    unsigned short walkTimer;          /* 478 */
    unsigned short approachTimer;      /* 480 */
    unsigned short ClingDmgMyAnim;     /* 482 */
    MDLMNG *lpCling;                   /* 484 */
    int attackOff;                     /* 488 */
    short RebirthTimer;                /* 492 */
    unsigned short PauseTime;          /* 494 */
    unsigned char bWeak;               /* 496 */
    unsigned char UseSfxHdlNum;        /* 497 */
    unsigned char bFired;              /* 498 */
    unsigned char bFree;               /* 499 */
    float rollAng;                     /* 500 */
    unsigned short lifecut;            /* 504 */
    unsigned short noDamage;           /* 506 */
    short DisableSearch;               /* 508 */
    short GuardFrame;                  /* 510 */
    int SfxHdl[8];                     /* 512 */
    int SeHdl[8];                      /* 544 */
    MDLMNG *lpP019;                    /* 576 */
    unsigned char lifecutscl;          /* 580 */
    unsigned char captureLock;         /* 581 */
    unsigned char ClingPos;            /* 582 */
    unsigned char ClingFree;           /* 583 */
    unsigned char NoSave;              /* 584 */
    unsigned char FreeDamage;          /* 585 */
    unsigned char bEraseDisable;       /* 586 */
    unsigned char NoFloorDeadTimer;    /* 587 */
    unsigned char bNoFloorDeadDisable; /* 588 */
    unsigned char AppearTypeAlpha;     /* 589 */
    unsigned char unused0[2];          /* 590 */
    float PowerScl;                    /* 592 */
    int MaxHp;                         /* 596 */
    int ItemId;                        /* 600 */
    float SclLimit;                    /* 604 */
} ENECTRL;                             /* derived name */

typedef struct {
    unsigned char bUse;                /* 0 */
    unsigned char SceneNo;             /* 1 */
    unsigned char MdlMngIndex;         /* 2 */
    unsigned char ActID;               /* 3 */
    unsigned short AnimID;             /* 4 */
    unsigned short blood_pool_sfx_idx; /* 6 */
    float Frame;                       /* 8 */
    int Hp;                            /* 12 */
    sceVu0FVECTOR Pos;                 /* 16 */
    sceVu0FVECTOR Ang;                 /* 32 */
    sceVu0FVECTOR Scl;                 /* 48 */
    short RebirthTimer;                /* 64 */
    unsigned char Rebirth;             /* 66 */
    unsigned char HitOff;              /* 67 */
    unsigned char GravOff;             /* 68 */
    unsigned char MapHitOff;           /* 69 */
    unsigned char Weak;                /* 70 */
    unsigned char bFired;              /* 71 */
    int ItemId;                        /* 72 */
} ENESAVE;                             /* derived name */

void EneAppear(int EneId, int EneDataIndex, MDLMNG *lpEne, float *Pos, float AngY, float *Scl,
               unsigned char TeamNo, unsigned short AnimId, unsigned char ActFree,
               ENECTRL *lpCtrlSt, ENESAVE *lpEneSave);
void EneDeadProc(MDLMNG *lpEne, ENECTRL *lpCtrl);
void EneSetTarget(MDLMNG *lpEne, MDLMNG *lpTarget);

void E023ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);
void E028ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);
void E031ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);
void E033ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);
void E036ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);
void E037ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);
void E041ActInit(MDLMNG *lpEne, ENECTRL *lpCtrl);

#endif /* SEIMEI_ENE_H */
