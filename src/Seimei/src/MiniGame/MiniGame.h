/*
 * MiniGame.h
 *
 * The minigame mode. The image does not name its headers: this one's name is
 * derived from the source it declares for (MiniGame.c).
 */
#ifndef SEIMEI_MINIGAME_H
#define SEIMEI_MINIGAME_H

#include "sce/libvu0.h"

typedef struct {
    unsigned char ctrlID;   /* 0 */
    unsigned char sgmodeID; /* 1 */
} MGPRCSTATUS;              /* derived name */

typedef struct {
    unsigned short id;       /* 0 */
    unsigned char draw_sw;   /* 2 */
    unsigned char before_sw; /* 3 */
    int pos_x;               /* 4 */
    int pos_y;               /* 8 */
    int width;               /* 12 */
    int height;              /* 16 */
    int bk_pos_x;            /* 20 */
    int bk_pos_y;            /* 24 */
    int bk_width;            /* 28 */
    int bk_height;           /* 32 */
    sceVu0IVECTOR col;       /* 48 */
    sceVu0IVECTOR anime_col; /* 64 */
    int tex_x;               /* 80 */
    int tex_y;               /* 84 */
    int tex_w;               /* 88 */
    int tex_h;               /* 92 */
    unsigned char alpha;     /* 96 */
} MG_SPRITE_INFO;            /* derived name */

typedef struct {
    MG_SPRITE_INFO a_sprite[108]; /* 0 */
} MG_SPRITE_DRAW;                 /* derived name */

MGPRCSTATUS *GetMGPrcStatus(void);
MG_SPRITE_DRAW *GetSpriteDraw(void);

/* MGSprite.c */
void DrawBackSprite(MG_SPRITE_DRAW *lpSprite);
void DrawSprite(MG_SPRITE_DRAW *lpSprite);

#endif /* SEIMEI_MINIGAME_H */
