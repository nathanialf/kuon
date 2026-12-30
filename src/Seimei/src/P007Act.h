/*
 * P007Act.h
 *
 * Declarations of P007Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P007ACT_H
#define SEIMEI_P007ACT_H

#include "Anim.h"
#include "Ene.h"

void P007ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
extern float V0[4];
extern float VW[4];
int SFX_Delete(int hSfx_, int);
int SFX_Create_OnDir_Attach(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);

#endif /* SEIMEI_P007ACT_H */
