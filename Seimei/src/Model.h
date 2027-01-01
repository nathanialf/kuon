/*
 * Model.h (header name derived: the image names only Model.c)
 *
 * The model file record, the model control record and the model tables. The records the
 * debug information leaves without a tag carry a derived typedef name.
 */
#pragma once

#include "sce/libvu0.h"

/* The element of MdlMng that each kind of model begins at; the map's parts are the first. */
#define MDLMNG_OBJ 48    /* derived name */
#define MDLMNG_ITEM 144  /* derived name */
#define MDLMNG_MY 160    /* derived name */
#define MDLMNG_ENE 161   /* derived name */
#define MDLMNG_EQUIP 211 /* derived name */
#define MDLMNG_MAX 770   /* derived name */

/* The element of MdlData that each kind of model begins at; the player's are the first. */
#define MDLDATA_ENE 4     /* derived name */
#define MDLDATA_EQUIP 20  /* derived name */
#define MDLDATA_MAP 28    /* derived name */
#define MDLDATA_OBJ 76    /* derived name */
#define MDLDATA_DRAMA 124 /* derived name */
#define MDLDATA_SFX 140   /* derived name */
#define MDLDATA_WEP 268   /* derived name */
#define MDLDATA_271 271   /* derived name: no model of this kind is known */
#define MDLDATA_MENU 272  /* derived name */
#define MDLDATA_ITEM 288  /* derived name */
#define MDLDATA_MAX 304   /* derived name */

/* The kinds themselves: MDL_DATA's MdlType. */
#define MDLTYPE_MY 0    /* derived name */
#define MDLTYPE_ENE 1   /* derived name */
#define MDLTYPE_EQUIP 2 /* derived name */
#define MDLTYPE_MAP 3   /* derived name */
#define MDLTYPE_OBJ 4   /* derived name */
#define MDLTYPE_DRAMA 5 /* derived name */
#define MDLTYPE_SFX 6   /* derived name */
#define MDLTYPE_WEP 7   /* derived name */
#define MDLTYPE_8 8     /* derived name: as MDLDATA_271 */
#define MDLTYPE_MENU 9  /* derived name */
#define MDLTYPE_ITEM 10 /* derived name */

/* A riddle's models take the place of a drama's; the weapons' are behind the effects'. */
#define MDLMNG_MAP 0                 /* derived name */
#define MDLMNG_RIDDLE 219            /* derived name */
#define MDLMNG_WEP 751               /* derived name */
#define MDLDATA_RIDDLE MDLDATA_DRAMA /* derived name */

typedef struct {
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR Nrm;
    short ObjectId;
    unsigned char Type;
    unsigned char Id;
    unsigned int unused[3];
} DMY_POLY; /* derived name */

typedef struct {
    int MaxAnimParam;
    unsigned int TexInVmd;
    unsigned short MdlNo;
    unsigned short MdlType;
    unsigned char bMultiDraw;
    unsigned char DmyPolyNum;
    unsigned char DropShadow;
    char unused0;
    void *lpVmdHead;
    void *lpAniHead;
    void *lpHmdHead;
    void *lpSmdHead;
    void *lpMicHead;
    void *lpMi3Index;
    void *lpJcnFileHead;
    void *lpAnimParam;
    void *lpBndFile;
    void *lpMdlFile;
    void *lpAniFile;
    void *lpHdlFile;
    void *lpSdlFile;
    void *lpTexList;
    void *lpDss;
    void *lpPrm;
    unsigned int *lpObjGroupID;
    unsigned int *lpPacket;
    unsigned int *lpCurrent;
    unsigned int *lpTexPacket;
    unsigned int *lpTexCurrent;
    unsigned int MdlPacketSize;
    unsigned int TexPacketSize;
    float aMorphRate[3];
    unsigned int unused[2];
    DMY_POLY DmyPoly[32];
} MDL_DATA; /* derived name */

typedef struct {
    unsigned int TEST : 19;
    unsigned int unused1 : 5;
    unsigned int ZMSK : 1;
    unsigned int unused2 : 7;
} MDL_DRAW_REGS; /* derived name */

typedef struct {
    unsigned char inhibit_mirror_sfx : 1;
    unsigned char dmy : 7;
} MDL_FLAGS; /* derived name */

typedef struct {
    float angY;
    float distXZ;
    float angStep;
    unsigned short stayAnim;
    unsigned short walkAnim;
    unsigned short prevAnim;
    short unused[5];
    struct _mdlmng *lpMdl;
} MDL_TARGET; /* derived name */

typedef struct _mdlmng {
    unsigned char bUse;
    unsigned char bMultiDraw;
    unsigned char bErase;
    unsigned char bEraseByMapDraw;
    unsigned char bPresetMatrix;
    unsigned char FadeType;
    unsigned char Priority;
    unsigned char bUseMdlLight;
    unsigned char bUseMdlAmbient;
    unsigned char bUseWorldMat;
    unsigned char unused0[2];
    MDL_DATA *lpMdlData;
    sceVu0FMATRIX *lpObjMat;
    sceVu0FMATRIX *lpShadowMat;
    sceVu0FMATRIX *lpLocalMat;
    void *lpMi3Head;
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR Ang;
    sceVu0FVECTOR Scl;
    sceVu0FVECTOR Acc;
    sceVu0FVECTOR Dcy;
    sceVu0FVECTOR PosB;
    sceVu0FVECTOR AngB;
    sceVu0FVECTOR LightDir;
    sceVu0FVECTOR LightCol;
    sceVu0FVECTOR AmbientCol;
    sceVu0FMATRIX WorldMat;
    void *lpAnimCtrl;
    short IndexAnim;
    short AnimState;
    float AnimSpeed;
    float Alpha;
    float HitSize;
    float HitHigh;
    float ShadowSize;
    float ShadowHigh;
    int Hp;
    unsigned int timer;
    unsigned char TeamNo;
    unsigned char TeamNoBase;
    unsigned char AttackNo;
    unsigned char Flags;
    short DmgCnt;
    short NoSearched;
    unsigned char HitOff;
    unsigned char GravOff;
    unsigned char MapHitOff;
    unsigned char CharHitOutOff;
    unsigned int HitFlag;
    struct _mdlmng *lpHitMap[2];
    void *lpParts;
    void *lpEventData;
    void *lpCtrlSt;
    float FadeStep;
    MDL_DRAW_REGS DrawRegs;
    int State[10];
    void *lpPathMng;
    int PLightIndex;
    float Z_Offset;
    short DebugAnimState;
    unsigned char CtrlMode;
    unsigned char CtrlModeB;
    unsigned int *lpShiftTexPacket;
    unsigned char sceneNo;
    unsigned short hSfxPLight;
    MDL_FLAGS flags;
    MDL_TARGET Target;
    int remnant_HP;
    unsigned short blood_pool_sfx_idx;
} MDLMNG __attribute__((aligned(16))); /* derived name */

extern unsigned int *lpMdlPacketMem;
extern struct _mdlmng MdlMng[MDLMNG_MAX];
extern MDL_DATA MdlData[MDLDATA_MAX];

void InitMdlMng(void);
void ReadMdlBndFile(char *filename, int Index, void *lpFixBuf);
void SetMdlBndFile(int Index);
void SetMdlData(int Index, void *lpMdlLink);
unsigned int SetMdlMng(struct _mdlmng *lpMdlMng, MDL_DATA *lpMdlData);
void FreeMdlData(MDL_DATA *lpMdlData, int bDataFree);
void FreeMdlMng(struct _mdlmng *lpMdlMng);
void FreeAllMdlMng(void);
void ResetMdlPacketMem(void);
void KickMdlPacket(void);
void SetMdlFade(struct _mdlmng *lpMdlMng, unsigned char Type, float FadeStep);
void MdlFadeProc(struct _mdlmng *lpMdlMng);
int GetClothDataId(struct _mdlmng *lpMdlMng);
void SetModelEraseByMapDraw(struct _mdlmng *lpMdlMng);
void SetModelTargetToPos(struct _mdlmng *lpMdlMng, float *Pos);
void SetModelTargetToModel(struct _mdlmng *lpMdlMng, struct _mdlmng *lpTarget);
void SetModelWorldMatrix(struct _mdlmng *lpMdlMng, sceVu0FMATRIX w_mat);
void SetMdlTexListPacket(MDL_DATA *lpMdlData);
void SetDummyPolyData(MDL_DATA *lpMdlData);
DMY_POLY *GetDummyPolyData(MDL_DATA *lpMdlData, unsigned char type, unsigned char id);
int GetMdlCtrlId(struct _mdlmng *lpMdlMng);
