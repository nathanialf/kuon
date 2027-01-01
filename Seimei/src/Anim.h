/*
 * Anim.h
 *
 * Animation control and the MI3 animation file (Anim.c). The header's name is derived from the
 * source file's; the image names no header.
 */
#ifndef SEIMEI_ANIM_H
#define SEIMEI_ANIM_H

#include "sce/libvu0.h"

struct _mdlmng;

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
    unsigned short TodKeyNum;         /* 0 */
    unsigned short MimeKeyNum;        /* 2 */
    unsigned short Tp2Id;             /* 4 */
    unsigned short ObjectId;          /* 6 */
    unsigned int InitAngleIndex;      /* 8 */
    unsigned int InitPositionIndex;   /* 12 */
    MI3TOD *lpTodData;                /* 16 */
    MI3MIME *lpMimeData;              /* 20 */
    struct _mi3_object_st *lpChild;   /* 24 */
    struct _mi3_object_st *lpSibling; /* 28 */
};

/* Where an animation starts or ends: type 0 has a value, the others are the first frame. */
typedef struct {
    unsigned char FrmType;     /* 0 */
    unsigned char Reserved[3]; /* 1 */
    float Value;               /* 4 */
} ANIM_FRAME;                  /* derived name */

/* An entry of MDL_DATA.lpAnimParam, sorted by ID. */
typedef struct {
    int ID;                    /* 0 */
    unsigned int bLoop;        /* 4 */
    unsigned short DataType;   /* 8 */
    short DataId;              /* 10 */
    unsigned int AnimGroup;    /* 12 */
    float HokanFrame;          /* 16 */
    ANIM_FRAME StartFrame;     /* 20 */
    ANIM_FRAME EndFrame;       /* 28 */
    float OwnParam;            /* 36 */
    unsigned char Reserved[8]; /* 40 */
} ANIM_PARAM;                  /* derived name */

typedef float ANIM_VECTOR[3]; /* derived name */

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
    struct _mi3_object_st *lpMi3Obj;    /* 48 */
    ANIM_VECTOR *lpVector;              /* 52 */
    MI3TOD *lpTod;                      /* 56 */
    sceVu0FVECTOR Pos;                  /* 64 */
    sceVu0FVECTOR Ang;                  /* 80 */
    sceVu0FVECTOR Scl;                  /* 96 */
    sceVu0FVECTOR UserScl;              /* 112 */
    sceVu0FMATRIX LocalMat;             /* 128 */
    struct _animCtrl *lpParent;         /* 192 */
    struct _animCtrl *lpChild;          /* 196 */
    struct _animCtrl *lpSibling;        /* 200 */
    float (*lpHokanFunc)(float, float); /* 204 */
};

/* struct _animCtrl.Flag */
#define ANIM_FLAG_OFF 0x1      /* derived name */
#define ANIM_FLAG_LOCAL 0x4    /* derived name */
#define ANIM_FLAG_NO_WORLD 0x8 /* derived name: the object's world matrix stays */
#define ANIM_FLAG_NO_MOVE 0x10 /* derived name */
#define ANIM_FLAG_DIRECT 0x20  /* derived name */
#define ANIM_FLAG_KEEP 0x80    /* derived name */

void PlayNoAnim(struct _mdlmng *lpMdlMng);
void AnimCurve(float *ret, float *v0, float *v1, float *v0out, float *v1in, float tt);
void AnimLinear(float *ret, float *v0, float *v1, float tt);
void InitAnimCtrl(struct _mdlmng *lpMdlMng);
void SetAnimFrame(struct _animCtrl *lpAnimCtrl, float Frame);
unsigned int AddAnimFrame(struct _animCtrl *lpAnimCtrl, float AddFrame);
void PlayMi3(struct _mdlmng *lpMdlMng);
void CalcMasterMoveMi3Matrix(struct _mdlmng *lpMdlMng);
void MasterMove(struct _mdlmng *lpMdlMng);
unsigned int ChangeAnimParam(struct _mdlmng *lpMdlMng, int AnimDataID, float Start);
unsigned int CheckAnimParam(struct _mdlmng *lpMdlMng, int AnimID);
unsigned int CheckAnimEndFrame(struct _animCtrl *lpAnimCtrl);
unsigned int CheckAnimNumFrame(struct _animCtrl *lpAnimCtrl, float frame);
void SetMasterInitial(struct _mdlmng *lpMdlMng);
void SetHokanFrame(struct _mdlmng *lpMdlMng, float HokanFrame);
void SetClothJointFlag(struct _mdlmng *lpMdlMng);
void SetAnimUserScale(struct _mdlmng *lpMdlMng, int ObjId, float *Scale);
void SetAnimInitData(struct _mdlmng *lpMdlMng);
void SetAnimLastFrame(struct _mdlmng *lpMdlMng);
void UpdateWorldMatrixInAnim(struct _mdlmng *lpMdlMng);
void ReCalcMi3Matrix(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_ANIM_H */
