/*
 * CharHit.h (header name derived: the image names only CharHit.c)
 *
 * Characters bumping into each other, and what stands between them.
 */
#ifndef SEIMEI_CHARHIT_H
#define SEIMEI_CHARHIT_H

#include "Model.h"

unsigned int CheckHitChar(struct _mdlmng *lpChar);
unsigned int CheckHitTargetMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, int HitOffEnable);
float CheckHitObstructLine(struct _mdlmng *lpChar, float High, float Length);
float CheckHitObstructMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, float High);

/* Defined in Hmd.c. */
typedef struct {
    sceVu0FVECTOR Normal;
    unsigned int Hit;
} HIT_RESULT; /* derived name */

float CheckHitMapLineGetNormal(float (*lpPos)[4], float (*lpVec)[4], HIT_RESULT *lpHitResult);

#endif /* SEIMEI_CHARHIT_H */
