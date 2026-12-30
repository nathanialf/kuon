/*
 * Event.h (header name derived: the image names only Event.c)
 *
 * Scene events: the table the scene's SetEventFuncS<scene>() fills, and the helpers they share.
 */
#ifndef SEIMEI_EVENT_H
#define SEIMEI_EVENT_H

#include "Model.h"
#include "sce/libvu0.h"

typedef struct {
    void (*InitFunc)();                      /* 0 */
    void (*PlayFunc)();                      /* 4 */
    void (*ActiFunc)();                      /* 8 */
    int State[10];                           /* 12 */
    struct _mdlmng *lpMdl[10];               /* 52 */
} __attribute__((aligned(16))) EVENT_MNG_ST; /* derived name */

extern EVENT_MNG_ST EventMngSt[50];

/* What stands in the first element of the table of MdlMng a kind of model owns. */
#define MDLMNG_OBJ 48   /* derived name */
#define MDLMNG_ITEM 144 /* derived name */
#define MDLMNG_MY 160   /* derived name */
#define MDLMNG_ENE 161  /* derived name */

void SetEventFunc(void);
void InitEventFunc(void);
void PlayEventFunc(void);
void ActiEventFunc(unsigned int EventNo, unsigned int Id);
int CheckSquareRange(float *Pos, float *Range);
void EasyEneAppear(int CtrlId);
void EasyEneAppearEx(int CtrlId, unsigned short AnimId, unsigned char bLogicFree);
void EventEneHitCheck(struct _mdlmng *lpEne);
void SetEventModelDrawAndHit(struct _mdlmng *lpMdl, unsigned char OnOff);

void SetEventFuncS0001(void);
void SetEventFuncS0002(void);
void SetEventFuncS0006(void);
void SetEventFuncS0008(void);
void SetEventFuncS0009(void);
void SetEventFuncS0010(void);
void SetEventFuncS0031(void);
void SetEventFuncS0032(void);
void SetEventFuncS0033(void);
void SetEventFuncS0034(void);
void SetEventFuncS0035(void);
void SetEventFuncS0040(void);
void SetEventFuncS0041(void);
void SetEventFuncS0051(void);
void SetEventFuncS0083(void);
void SetEventFuncS0085(void);

/* Defined in other sources, declared here until the headers of those sources declare them. */
int CheckEventFlag(int EventFlag);
void SetEventFlag(int EventFlag);
void ResetEventFlag(int EventFlag);
int KnMsgMng_SendMsg(int id);
int KnMsgMng_SendMsgEx(int id, int priority, int user_data);
int KnMsgMng_CheckMsgNone(void);
int KnMsgMng_GetSelectNum(void);
void SetBloodDripScroll(int Mode, int Index);
void SetBloodPoolScale(float Scale);
int GetRiddleResult(void);
void SetRiddleMode(int RiddleNo);
int Menu_TD_IsPlay(void);
extern float V0[4];
int SFX_Create_OnAng(unsigned short sfx_idx_, float *vPos_, float *vAng_);
int SND_Play3D(int iSndId, short sVol, short sPitch, sceVu0FVECTOR *pPos, float fDist);

#endif /* SEIMEI_EVENT_H */
