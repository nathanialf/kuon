/*
 * MyDamage.h (header name derived: the image names only MyDamage.c)
 *
 * Damage dealt to the player character.
 */
#pragma once

#include "Model.h"

int CheckMyDamage(struct _mdlmng *lpMy, struct _mdlmng *lpEne);
void SetMyDamageProc(void *lpDamageParam);
int CheckP030Counter(void *lpDamageParam, struct _mdlmng *lpMaster);
