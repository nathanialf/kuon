/*
 * Sprite.h (header name derived: the image names only Sprite.c)
 *
 * A textured rectangle and its drawing packet.
 */
#pragma once

#include "GsReg.h"
#include "sce/libvu0.h"

typedef struct {
    unsigned long ATE : 1;
    unsigned long ATST : 3;
    unsigned long AREF : 8;
    unsigned long AFAIL : 2;
    unsigned long DATE : 1;
    unsigned long DATM : 1;
    unsigned long ZTE : 1;
    unsigned long ZTST : 2;
    unsigned long pad19 : 45;
} GSTEST; /* derived name */

typedef struct {
    unsigned short bUse : 1;
    unsigned short Fst : 1;
    unsigned short Alpha : 2;
    unsigned short LoadOff : 1;
    unsigned short unused : 11;
    unsigned short texID;
    sceVu0IMATRIX ver;
    sceVu0IMATRIX col;

    union {
        sceVu0IMATRIX uv;
        sceVu0FMATRIX st;
    };

    GSTEX0 tex0;
    GSTEX1 tex1;
    GSTEST test;
} SPRITE; /* derived name */

void SetSprite(SPRITE *lpSp, int PosX, int PosY, int w, int h, int *col, unsigned short texID,
               unsigned char Fst);
unsigned int *MakeSpritePacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket);
void MakeAndKickSpritePacket(SPRITE *lpSp);
