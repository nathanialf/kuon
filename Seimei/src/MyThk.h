/*
 * MyThk.h (header name derived: the image names only MyThk.c)
 *
 * What the player character does with the pad.
 */
#pragma once

#include "My.h"

void MyThkInit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
void MyThkPlay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
unsigned short GetMyAttackAnim(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, int btn);
void SetMyPadMode(int Mode);
