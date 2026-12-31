/*
 * CharHit.h (header name derived: the image names only CharHit.c)
 *
 * Characters bumping into each other, and what stands between them.
 */
#ifndef SEIMEI_CHARHIT_H
#define SEIMEI_CHARHIT_H

#include "Hmd.h"
#include "Model.h"

unsigned int CheckHitChar(struct _mdlmng *lpChar);
unsigned int CheckHitTargetMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, int HitOffEnable);
float CheckHitObstructLine(struct _mdlmng *lpChar, float High, float Length);
float CheckHitObstructMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, float High);

#endif /* SEIMEI_CHARHIT_H */
