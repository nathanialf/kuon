/*
 * P019Act.h
 *
 * Declarations of P019Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P019ACT_H
#define SEIMEI_P019ACT_H

#include "Anim.h"
#include "Ene.h"

void P019ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
extern float V0[4];
extern float VW[4];
int SFX_Create_OnAng_Attach(unsigned short sfx_idx_, float *vPos_, float *vAng_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);
int SFX_Delete(int hSfx_, int);
int SND_Play3D(int iSndId, short sVol, short sPitch, sceVu0FVECTOR *pPos, float fDist);
void SND_FadeStop(int iVoiceHandle);

#endif /* SEIMEI_P019ACT_H */
