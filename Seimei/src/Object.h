/*
 * Object.h (header name derived: the image names only Object.c)
 *
 * Map objects and the people the drama scripts drive.
 */
#pragma once

#include "Model.h"

void SetObjFunc(void);
void InitObjFunc(void);
void ObjAppear(int ObjDataIndex, struct _mdlmng *lpObj, float *Pos, float *Ang, float *Scl);
void ObjPlayAll(void);
void CheckDoorOpen(void *lpEventData, int AnimID);
void InitFadeObj(int ObjId, int Flag);
void SetObjCaveFaceStart(struct _mdlmng *lpObj);
void SetObjMovePath(struct _mdlmng *lpObj, int PathIndex, unsigned short AnimId,
                    unsigned short EndAnimId);
void FreeObjMovePath(struct _mdlmng *lpObj);
void SetObjTalkStart(struct _mdlmng *lpObj, int MsgId, int ReStart, int MsgNum);
void SetObjTalkEnd(struct _mdlmng *lpObj);
void SetObjFollowTarget(struct _mdlmng *lpObj, unsigned short WalkAnimId, unsigned short StayAnimId,
                        struct _mdlmng *lpTarget);
void FreeObjFollowTarget(struct _mdlmng *lpObj);
void ItemAppear(int ItemDataIndex, struct _mdlmng *lpItem, float *Pos, float *Ang, float *Scl);
void InitFadeItem(int ItemId, int Flag);
