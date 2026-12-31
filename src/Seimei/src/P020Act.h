/*
 * P020Act.h
 *
 * Declarations of P020Act.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_P020ACT_H
#define SEIMEI_P020ACT_H

#include "sce/math.h"

#include "Ene.h"
#include "MathUtil.h"
#include "Param.h"
#include "sfx/Sfx.h"

void P020ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* Defined in other sources, declared here until the headers of those sources declare them. */
float CheckHitObstructMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, float High);

#endif /* SEIMEI_P020ACT_H */
