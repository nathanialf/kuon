/*
 * Model.h (header name derived: the image names only Model.c)
 *
 * The model file record, the model control record and the model tables. The records the
 * debug information leaves without a tag carry a derived typedef name.
 */
#pragma once

#include "sce/libvu0.h"

typedef struct {
    float Pos[4];
    float Nrm[4];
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

struct _mdlmng {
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
    float (*lpObjMat)[4][4];
    float (*lpShadowMat)[4][4];
    float (*lpLocalMat)[4][4];
    void *lpMi3Head;
    float Pos[4];
    float Ang[4];
    float Scl[4];
    float Acc[4];
    float Dcy[4];
    float PosB[4];
    float AngB[4];
    float LightDir[4];
    float LightCol[4];
    float AmbientCol[4];
    float WorldMat[4][4];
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
};

extern unsigned int *lpMdlPacketMem;
extern struct _mdlmng MdlMng[770];
extern MDL_DATA MdlData[304];
extern unsigned int MdlPacketMem[524288];
extern unsigned int FrdFixMdlPacketBuf[2][11812];
extern unsigned int FrdFixTexPacketBuf[2][220];
extern unsigned int TmpTexBuf[8192];
extern unsigned int TmpMdlBuf[98304];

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
void SetModelWorldMatrix(struct _mdlmng *lpMdlMng, float (*w_mat)[4]);
void SetDummyPolyData(MDL_DATA *lpMdlData);
DMY_POLY *GetDummyPolyData(MDL_DATA *lpMdlData, unsigned char type, unsigned char id);
int GetMdlCtrlId(struct _mdlmng *lpMdlMng);

void SetHdlData(int Index, void *lpMdlLink); /* Hmd.c, until its header is in the tree */
