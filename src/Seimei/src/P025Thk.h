/*
 * P025Thk.h
 *
 * Declarations of P025Thk.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P025THK_H
#define SEIMEI_P025THK_H

#include "Anim.h"
#include "Ene.h"

void P025ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
extern float V0[4];
int SFX_Create_OnAng(unsigned short sfx_idx_, float *vPos_, float *vAng_);

#endif /* SEIMEI_P025THK_H */
