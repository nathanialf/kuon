/*
 * DrawOT.h (header name derived: the image names only DrawOT.c)
 *
 * The ordering table: what is drawn from the farthest to the nearest.
 */
#ifndef SEIMEI_DRAWOT_H
#define SEIMEI_DRAWOT_H

#include "Model.h"
#include "Sprite.h"

void ClearDrawOT(void);
int SetDrawOTModel(struct _mdlmng *lpMdlMng, float *WorldPos, unsigned char Priority);
int SetDrawOTSprite(SPRITE *lpSprite, float *WorldPos, unsigned char Priority);
void DrawByOT(void);
void DrawReverseByOT(void);

#endif /* SEIMEI_DRAWOT_H */
