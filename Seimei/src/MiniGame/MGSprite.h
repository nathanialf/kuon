/*
 * MGSprite.h
 *
 * The minigame's sprites. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGSprite.c).
 */
#ifndef SEIMEI_MGSPRITE_H
#define SEIMEI_MGSPRITE_H

#include "Sprite.h"
#include "Tex.h"
#include "sce/libvu0.h"

void MGSetSprite(SPRITE *lpSp, int PosX, int PosY, int W, int H, int *col, unsigned short texID,
                 unsigned char Fst, int TexPosX, int TexPosY, int TexW, int TexH,
                 unsigned char Alpha);

#endif /* SEIMEI_MGSPRITE_H */
