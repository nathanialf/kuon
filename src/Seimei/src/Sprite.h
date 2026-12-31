/*
 * Sprite.h
 *
 * Sprites drawn with one GS packet.
 * The image does not name its headers: this one's name is derived
 * from the source's.
 */
#ifndef SEIMEI_SPRITE_H
#define SEIMEI_SPRITE_H

#include "sce/eestruct.h"
#include "sce/libvu0.h"

typedef struct {
    unsigned short bUse : 1;
    unsigned short Fst : 1;
    unsigned short Alpha : 2;
    unsigned short LoadOff : 1;
    unsigned short unused : 11;
    unsigned short texID;
    sceVu0IVECTOR ver[4];
    sceVu0IVECTOR col[4];

    union {
        sceVu0IVECTOR uv[4];
        sceVu0FVECTOR st[4];
    };

    sceGsTex0 tex0;
    sceGsTex1 tex1;
    sceGsTest test;
} SPRITE; /* derived name */

void SetSprite(SPRITE *lpSp, int PosX, int PosY, int w, int h, int *col, unsigned short texID,
               unsigned char Fst);
void SetSpriteTexRegs(SPRITE *lpSp, sceGsTex0 tex0, sceGsTex1 tex1, int texW, int texH);
unsigned int *MakeStripPacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket);
unsigned int *MakeSpritePacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket);
void MakeAndKickSpritePacket(SPRITE *lpSp);

#endif /* SEIMEI_SPRITE_H */
