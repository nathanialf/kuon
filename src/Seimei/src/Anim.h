/*
 * Anim.h
 *
 * Animation control (Anim.c). The image does not name its headers: this one's name is derived from the source
 * it declares for.
 */
#ifndef SEIMEI_ANIM_H
#define SEIMEI_ANIM_H

#include "Model.h"

typedef struct _animCtrl ANIMCTRL; /* derived name */

typedef struct _mi3_object_st MI3_OBJECT_ST; /* derived name */

typedef struct {
    unsigned int DataSize; /* 0 */
    unsigned int FileId;   /* 4 */
    short ObjectNum;       /* 8 */
    unsigned short Flag;   /* 10 */
    int FrameNum;          /* 12 */
} MI3HEAD;                 /* derived name */

typedef struct {
    unsigned short KeyFrame;     /* 0 */
    unsigned short FrameNum;     /* 2 */
    unsigned int PositionIndex;  /* 4 */
    unsigned int PosInTanIndex;  /* 8 */
    unsigned int PosOutTanIndex; /* 12 */
    unsigned int AngleIndex;     /* 16 */
    unsigned int AngInTanIndex;  /* 20 */
    unsigned int AngOutTanIndex; /* 24 */
    unsigned int ScaleIndex;     /* 28 */
} MI3TOD;                        /* derived name */

typedef struct {
    unsigned short Key;        /* 0 */
    unsigned short FrameNum;   /* 2 */
    unsigned short VertexNum;  /* 4 */
    unsigned short NormalNum;  /* 6 */
    unsigned int *pVertexList; /* 8 */
    unsigned int *pNormalList; /* 12 */
} MI3MIME;                     /* derived name */

struct _mi3_object_st {
    unsigned short TodKeyNum;       /* 0 */
    unsigned short MimeKeyNum;      /* 2 */
    unsigned short Tp2Id;           /* 4 */
    unsigned short ObjectId;        /* 6 */
    unsigned int InitAngleIndex;    /* 8 */
    unsigned int InitPositionIndex; /* 12 */
    MI3TOD *lpTodData;              /* 16 */
    MI3MIME *lpMimeData;            /* 20 */
    MI3_OBJECT_ST *lpChild;         /* 24 */
    MI3_OBJECT_ST *lpSibling;       /* 28 */
};

struct _animCtrl {
    float NumFrame;                     /* 0 */
    float PrevFrame;                    /* 4 */
    float StartFrame;                   /* 8 */
    float EndFrame;                     /* 12 */
    float MaxFrame;                     /* 16 */
    float HokanFrame;                   /* 20 */
    int ObjId;                          /* 24 */
    float AnimSpeed;                    /* 28 */
    unsigned int ObjGroup;              /* 32 */
    unsigned int Flag;                  /* 36 */
    unsigned char Loop;                 /* 40 */
    unsigned char ClothJoint;           /* 41 */
    short State;                        /* 42 */
    MI3HEAD *lpMi3Head;                 /* 44 */
    MI3_OBJECT_ST *lpMi3Obj;            /* 48 */
    float (*lpVector)[3];               /* 52 */
    MI3TOD *lpTod;                      /* 56 */
    sceVu0FVECTOR Pos;                  /* 64 */
    sceVu0FVECTOR Ang;                  /* 80 */
    sceVu0FVECTOR Scl;                  /* 96 */
    sceVu0FVECTOR UserScl;              /* 112 */
    sceVu0FMATRIX LocalMat;             /* 128 */
    ANIMCTRL *lpParent;                 /* 192 */
    ANIMCTRL *lpChild;                  /* 196 */
    ANIMCTRL *lpSibling;                /* 200 */
    float (*lpHokanFunc)(float, float); /* 204 */
};

unsigned int CheckAnimNumFrame(ANIMCTRL *lpAnimCtrl, float frame);
unsigned int CheckAnimEndFrame(ANIMCTRL *lpAnimCtrl);
unsigned int CheckAnimParam(MDLMNG *lpMdlMng, int AnimID);
unsigned int ChangeAnimParam(MDLMNG *lpMdlMng, int AnimDataID, float Start);

#endif /* SEIMEI_ANIM_H */
