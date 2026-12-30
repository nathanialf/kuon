/*
 * Ene.h
 *
 * Enemies (Ene.c, EneAct.c, EneThk.c, EneDamage.c and the per-enemy E<no>Act.c, E<no>Thk.c). The
 * header's name is derived from the source file's; the image names no header.
 */
#ifndef SEIMEI_ENE_H
#define SEIMEI_ENE_H

#include "Model.h"
#include "Pad.h"

#ifndef NULL
#define NULL 0
#endif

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
    struct _mdlmng *lpCling;           /* 484 */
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
    struct _mdlmng *lpP019;            /* 576 */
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

/* Ene.c */
void EneAppear(int EneId, int EneDataIndex, struct _mdlmng *lpEne, float *Pos, float AngY,
               float *Scl, unsigned char TeamNo, unsigned short AnimId, unsigned char ActFree,
               ENECTRL *lpCtrlSt, ENESAVE *lpEneSave);
void EnePlayAll(void);
void EnePlay(struct _mdlmng *lpEne);
void EneSetTarget(struct _mdlmng *lpEne, ENECTRL *lpCtrl, struct _mdlmng *lpTarget);
void EneCorrectWalkAngle(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void EneAppearProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void EneDeadProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
int CheckEneStop(struct _mdlmng *lpEne);
int CheckEneDead(struct _mdlmng *lpEne);
int CheckEneRebirth(struct _mdlmng *lpEne);
void InitEneSave(void);
ENESAVE *GetEneSave(unsigned char sceneNo, struct _mdlmng *lpEne);
void SetEneSave(struct _mdlmng *lpEne);
int CheckEneFlick(struct _mdlmng *lpEne);
void CheckEneGetItem(void);
void EneEraseAllFriend(void);
void EneEraseFriend(struct _mdlmng *lpEne);
void EneClearAllPauseDamage(void);
void EneClearAllPullIn(void);
void EneDramaStartFunc(void);
void EneDramaEndFunc(void);

/* EneAct.c */
void EneActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void EneActPlay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void EneActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
int SetEneClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void SetEneFrontClingPos(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void SetEneBackClingPos(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void SetEneClingOut(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimId);
int CheckEneClingOut(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short TargetAnimId);

/* EneThk.c */
void EneThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void EneThkPlay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
unsigned int CheckEneStayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
unsigned int CheckEneWalkState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
unsigned int CheckEneAttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
unsigned int CheckEneRollState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
unsigned int EneSearchAttackRange(struct _mdlmng *lpEne, ENECTRL *lpCtrl, int AttackNo);
void SetEneAttackOff(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
unsigned int CheckEneAttackEnable(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* EneDamage.c */
int CheckEneDamage(struct _mdlmng *lpEne);
int CheckEneLockOn(struct _mdlmng *lpEne);
void SetEneDamageProc(void *lpDamageParam);
int CalcEneDamage(void *lpDamageParam);
int GetEneDamageAnim(void *lpDamageParam);
void EneLifeCutProc(struct _mdlmng *lpEne);
void SetChainDamage(struct _mdlmng *lpEne);

/* Degrees to radians, with the constant the enemies' code uses. */
#define DEG2RAD(deg) ((deg) * 0.01745f) /* derived name */

#define PI 3.14159265f /* derived name */

/* The magnitude of x, which is evaluated twice. */
#define ABS(x) (((x) < 0.0f) ? -(x) : (x)) /* derived name */

/* An angle brought into [-pi, pi). */
#define NORMALIZE_ANGLE(ang) /* derived name */                                                    \
    (((ang) + PI >= 0.0f)                                                                          \
         ? (ang) - (2.0f * PI) * (float)(int)(((ang) + PI) / (2.0f * PI))                          \
         : (2.0f * PI) + ((ang) - (2.0f * PI) * (float)(int)(((ang) + PI) / (2.0f * PI))))

/* The player's control record (My.c). */
typedef struct {
    void (*ThkFunc[32])();    /* 0 */
    void (*ActFunc[32])();    /* 128 */
    unsigned char actID;      /* 256 */
    unsigned char actIDB;     /* 257 */
    unsigned char actFree;    /* 258 */
    unsigned char unused0[1]; /* 259 */
    unsigned int unused1[3];  /* 260 */
} MYFUNC;                     /* derived name */

typedef struct {
    PADDATA *lpPad;            /* 0 */
    char L3H;                  /* 4 */
    char L3V;                  /* 5 */
    char R3H;                  /* 6 */
    char R3V;                  /* 7 */
    char preL3H;               /* 8 */
    char preL3V;               /* 9 */
    char preR3H;               /* 10 */
    char preR3V;               /* 11 */
    unsigned short LStruggle;  /* 12 */
    unsigned short RStruggle;  /* 14 */
    unsigned short LStruggleB; /* 16 */
    unsigned short RStruggleB; /* 18 */
    unsigned int unused1[3];   /* 20 */
} MYKEY;                       /* derived name */

typedef struct {
    MYFUNC func;                   /* 0 */
    MYKEY key;                     /* 272 */
    sceVu0FVECTOR SummonPos;       /* 304 */
    sceVu0FVECTOR LastPreAnimPos;  /* 320 */
    float moveRange[6];            /* 336 */
    float moveAngle[6];            /* 360 */
    float backAngle;               /* 384 */
    float totterAngle;             /* 388 */
    unsigned char bDash;           /* 392 */
    unsigned char bControlOff;     /* 393 */
    unsigned char bClinged;        /* 394 */
    unsigned char bDrawWrist;      /* 395 */
    unsigned char ConcentLoop;     /* 396 */
    unsigned char bDead;           /* 397 */
    unsigned char bDoubleAttack;   /* 398 */
    unsigned char bHeartStop;      /* 399 */
    unsigned char bCrouch;         /* 400 */
    unsigned char WristObjId;      /* 401 */
    unsigned char bBackDisable;    /* 402 */
    unsigned char unused1[1];      /* 403 */
    int sndHeartHdl;               /* 404 */
    int sfxLumpHdl;                /* 408 */
    int HpRecMax;                  /* 412 */
    int HeartBeat;                 /* 416 */
    int HeartBeatTimer;            /* 420 */
    int HeartBeatTimerEnd;         /* 424 */
    unsigned char bFantomDizzy;    /* 428 */
    unsigned char WepId;           /* 429 */
    unsigned char btnId;           /* 430 */
    unsigned char BreakFollow;     /* 431 */
    unsigned char bDashDisable;    /* 432 */
    unsigned char DoorType;        /* 433 */
    unsigned char StairsState;     /* 434 */
    unsigned char bCrouchDisable;  /* 435 */
    struct _mdlmng *lpP030;        /* 436 */
    unsigned int WallHit;          /* 440 */
    int sfxPLightHdl;              /* 444 */
    int sndConcentrateHdl;         /* 448 */
    int UseWait[2];                /* 452 */
    unsigned short ClingedDisable; /* 460 */
    unsigned short stepTimer;      /* 462 */
} MYCTRL;                          /* derived name */

/* Defined outside the enemy files: under sfx/, in Camera.c, Map.c, My.c, MyAct.c, MyDamage.c. */
extern float V0[4];
extern float V1[4];
extern float VW[4];
int GetMdlDataIndexFromMapMdlInfo(int Type, int MdlId);
unsigned int GetCamCtrlMode(void);
void SetMyDamage(struct _mdlmng *lpMy, MYCTRL *lpCtrl, unsigned short AnimIndex);
void ClearMyStruggleStick(struct _mdlmng *lpMy, MYCTRL *lpCtrl);
int CheckMyDamage(struct _mdlmng *lpMy, struct _mdlmng *lpEne);
int SFX_Delete(int hSfx_, int);
int SFX_Create_OnAng_Attach(unsigned short sfx_idx_, float *vPos_, float *vAng_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);
int SFX_Create_OnDir_Dmg(unsigned short sfx_idx_, float *vPos_, float *vDir_, unsigned char dmg_id_,
                         unsigned char atk_no_);
void SfxCalc_MakeMatrixFromPYR(float (*mrx_)[4], float pitch_, float yaw_, float roll_);

/* A matrix from pitch, yaw and roll, and a position. */
static inline void MakeMatrixFromAngPos(float (*mrx_)[4], const float *ang_,
                                        float *pos_) /* derived name */
{
    SfxCalc_MakeMatrixFromPYR(mrx_, ang_[0], ang_[1], ang_[2]);
    sceVu0CopyVector(mrx_[3], pos_);
}

void SetMyCrouchDisable(unsigned char bDisable);

/* The per-enemy act and think tables. */
void E003ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
int SetE003ClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E003ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E011ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
int SetE011ClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E011ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E016ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E016ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
extern float E022JumpDst[2][4];
void E022ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E022ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E023ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E028ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E031ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E032ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E032ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
struct _mdlmng *CheckE032UseSpirit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E033ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E034ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E034ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E035ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E035ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E036ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E037ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E041ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E042ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
int SetE042ClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void E044ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
void SetE044RandomAppear(float *Pos, int Num, int Rate, float Dist);

#endif /* SEIMEI_ENE_H */
