/*
 * Model.h
 *
 * Model instances (Model.c). The image does not name its headers: this one's name is derived from the source
 * it declares for.
 */
#ifndef SEIMEI_MODEL_H
#define SEIMEI_MODEL_H

#include "sce/libvu0.h"

typedef struct _mdlmng MDLMNG; /* derived name */

typedef struct {
    sceVu0FVECTOR Pos;      /* 0 */
    sceVu0FVECTOR Nrm;      /* 16 */
    short ObjectId;         /* 32 */
    unsigned char Type;     /* 34 */
    unsigned char Id;       /* 35 */
    unsigned int unused[3]; /* 36 */
} DMYPOLY;                  /* derived name */

typedef struct {
    int MaxAnimParam;           /* 0 */
    unsigned int TexInVmd;      /* 4 */
    unsigned short MdlNo;       /* 8 */
    unsigned short MdlType;     /* 10 */
    unsigned char bMultiDraw;   /* 12 */
    unsigned char DmyPolyNum;   /* 13 */
    unsigned char DropShadow;   /* 14 */
    char unused0;               /* 15 */
    void *lpVmdHead;            /* 16 */
    void *lpAniHead;            /* 20 */
    void *lpHmdHead;            /* 24 */
    void *lpSmdHead;            /* 28 */
    void *lpMicHead;            /* 32 */
    void *lpMi3Index;           /* 36 */
    void *lpJcnFileHead;        /* 40 */
    void *lpAnimParam;          /* 44 */
    void *lpBndFile;            /* 48 */
    void *lpMdlFile;            /* 52 */
    void *lpAniFile;            /* 56 */
    void *lpHdlFile;            /* 60 */
    void *lpSdlFile;            /* 64 */
    void *lpTexList;            /* 68 */
    void *lpDss;                /* 72 */
    void *lpPrm;                /* 76 */
    unsigned int *lpObjGroupID; /* 80 */
    unsigned int *lpPacket;     /* 84 */
    unsigned int *lpCurrent;    /* 88 */
    unsigned int *lpTexPacket;  /* 92 */
    unsigned int *lpTexCurrent; /* 96 */
    unsigned int MdlPacketSize; /* 100 */
    unsigned int TexPacketSize; /* 104 */
    float aMorphRate[3];        /* 108 */
    unsigned int unused[2];     /* 120 */
    DMYPOLY DmyPoly[32];        /* 128 */
} MDLDATA;                      /* derived name */

typedef struct {
    unsigned int TEST : 19; /* 0 */
    unsigned int unused1 : 5;
    unsigned int ZMSK : 1;
    unsigned int unused2 : 7;
} MDLDRAWREGS; /* derived name */

typedef struct {
    unsigned char inhibit_mirror_sfx : 1; /* 0 */
    unsigned char dmy : 7;
} MDLFLAGS; /* derived name */

typedef struct {
    float angY;              /* 0 */
    float distXZ;            /* 4 */
    float angStep;           /* 8 */
    unsigned short stayAnim; /* 12 */
    unsigned short walkAnim; /* 14 */
    unsigned short prevAnim; /* 16 */
    short unused[5];         /* 18 */
    MDLMNG *lpMdl;           /* 28 */
} MDLTARGET;                 /* derived name */

struct _mdlmng {
    unsigned char bUse;                /* 0 */
    unsigned char bMultiDraw;          /* 1 */
    unsigned char bErase;              /* 2 */
    unsigned char bEraseByMapDraw;     /* 3 */
    unsigned char bPresetMatrix;       /* 4 */
    unsigned char FadeType;            /* 5 */
    unsigned char Priority;            /* 6 */
    unsigned char bUseMdlLight;        /* 7 */
    unsigned char bUseMdlAmbient;      /* 8 */
    unsigned char bUseWorldMat;        /* 9 */
    unsigned char unused0[2];          /* 10 */
    MDLDATA *lpMdlData;                /* 12 */
    sceVu0FMATRIX *lpObjMat;           /* 16 */
    sceVu0FMATRIX *lpShadowMat;        /* 20 */
    sceVu0FMATRIX *lpLocalMat;         /* 24 */
    void *lpMi3Head;                   /* 28 */
    sceVu0FVECTOR Pos;                 /* 32 */
    sceVu0FVECTOR Ang;                 /* 48 */
    sceVu0FVECTOR Scl;                 /* 64 */
    sceVu0FVECTOR Acc;                 /* 80 */
    sceVu0FVECTOR Dcy;                 /* 96 */
    sceVu0FVECTOR PosB;                /* 112 */
    sceVu0FVECTOR AngB;                /* 128 */
    sceVu0FVECTOR LightDir;            /* 144 */
    sceVu0FVECTOR LightCol;            /* 160 */
    sceVu0FVECTOR AmbientCol;          /* 176 */
    sceVu0FMATRIX WorldMat;            /* 192 */
    void *lpAnimCtrl;                  /* 256 */
    short IndexAnim;                   /* 260 */
    short AnimState;                   /* 262 */
    float AnimSpeed;                   /* 264 */
    float Alpha;                       /* 268 */
    float HitSize;                     /* 272 */
    float HitHigh;                     /* 276 */
    float ShadowSize;                  /* 280 */
    float ShadowHigh;                  /* 284 */
    int Hp;                            /* 288 */
    unsigned int timer;                /* 292 */
    unsigned char TeamNo;              /* 296 */
    unsigned char TeamNoBase;          /* 297 */
    unsigned char AttackNo;            /* 298 */
    unsigned char Flags;               /* 299 */
    short DmgCnt;                      /* 300 */
    short NoSearched;                  /* 302 */
    unsigned char HitOff;              /* 304 */
    unsigned char GravOff;             /* 305 */
    unsigned char MapHitOff;           /* 306 */
    unsigned char CharHitOutOff;       /* 307 */
    unsigned int HitFlag;              /* 308 */
    MDLMNG *lpHitMap[2];               /* 312 */
    void *lpParts;                     /* 320 */
    void *lpEventData;                 /* 324 */
    void *lpCtrlSt;                    /* 328 */
    float FadeStep;                    /* 332 */
    MDLDRAWREGS DrawRegs;              /* 336 */
    int State[10];                     /* 340 */
    void *lpPathMng;                   /* 380 */
    int PLightIndex;                   /* 384 */
    float Z_Offset;                    /* 388 */
    short DebugAnimState;              /* 392 */
    unsigned char CtrlMode;            /* 394 */
    unsigned char CtrlModeB;           /* 395 */
    unsigned int *lpShiftTexPacket;    /* 396 */
    unsigned char sceneNo;             /* 400 */
    unsigned short hSfxPLight;         /* 402 */
    MDLFLAGS flags;                    /* 404 */
    MDLTARGET Target;                  /* 408 */
    int remnant_HP;                    /* 440 */
    unsigned short blood_pool_sfx_idx; /* 444 */
};

extern MDLMNG MdlMng[770];

#endif /* SEIMEI_MODEL_H */
