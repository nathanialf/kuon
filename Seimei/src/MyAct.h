/*
 * MyAct.h (header name derived: the image names only MyAct.c)
 *
 * The player character's actions.
 */
#pragma once

#include "My.h"

void MyActInit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl); /* lpMy is unused */
void MyActPlay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
void SetMyStay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex);
void SetMyDamage(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex);
void SetMyDead(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex);
void SetMyDoor(struct _mdlmng *lpMy, sceVu0FVECTOR *Pos, float AngY, unsigned short AnimIndex,
               unsigned char DoorType);
void SetMyBlast(struct _mdlmng *lpMy, unsigned short AnimIndex);
void SetMyCrouch(struct _mdlmng *lpMy);
void SetMyJump(struct _mdlmng *lpMy, unsigned short AnimIndex, float DistAng, float *OneStepPos);
void SetMyFall(struct _mdlmng *lpMy, float DistAng, float *FallPos);
void SetMyPullIn(struct _mdlmng *lpMy);
