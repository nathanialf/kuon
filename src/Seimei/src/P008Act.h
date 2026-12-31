/*
 * P008Act.h
 *
 * Declarations of P008Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P008ACT_H
#define SEIMEI_P008ACT_H

#include "Anim.h"
#include "Ene.h"
#include "Param.h"
#include "sfx/SfxMatrix.h"

/* The player's model. */
static struct _mdlmng *GetPcMdl(void) /* derived name */
{
    return &MdlMng[160];
}

void P008ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

#endif /* SEIMEI_P008ACT_H */
