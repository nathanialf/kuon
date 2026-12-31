#include "MGSprite.h"
#include "../Model.h"
#include "MiniGame.h"
#include "sce/string.h"

#define SPRITE_NUM 108
#define SPRITE_Z 0xFFFFFFFF

/* The way the blinking sprites' alpha is going, 1 or -1. */
static int g_MenuAnimDir = 1;
/* The link removed this one: name and type are the debug information's (docs/FINISHING.md, F19). */
static MG_SPRITE_DRAW g_stSpriteDraw;

static void BlinkAlpha(int *col) /* derived name */
{
    if (col[3] >= 255) {
        g_MenuAnimDir = -1;
    }
    if (col[3] <= 128) {
        g_MenuAnimDir = 1;
    }
    col[3] += (int)(4.27f * g_MenuAnimDir);
    if (col[3] >= 255) {
        col[3] = 255;
    }
    if (col[3] <= 128) {
        col[3] = 128;
    }
}

void DrawBackSprite(MG_SPRITE_DRAW *lpSprite)
{
    int i;
    SPRITE SpTest;
    TEX_MNG *lpTexMng;
    unsigned int *lpPacket = lpMdlPacketMem;

    for (i = 0; i < SPRITE_NUM; i++) {
        if (lpSprite->a_sprite[i].before_sw) {
            continue;
        }
        if (lpSprite->a_sprite[i].draw_sw == 0) {
            continue;
        }

        if (lpSprite->a_sprite[i].draw_sw == 1) {
            MGSetSprite(&SpTest, lpSprite->a_sprite[i].pos_x, lpSprite->a_sprite[i].pos_y,
                        lpSprite->a_sprite[i].width, lpSprite->a_sprite[i].height,
                        lpSprite->a_sprite[i].col, lpSprite->a_sprite[i].id, 0,
                        lpSprite->a_sprite[i].tex_x, lpSprite->a_sprite[i].tex_y,
                        lpSprite->a_sprite[i].tex_w, lpSprite->a_sprite[i].tex_h,
                        lpSprite->a_sprite[i].alpha);
        } else if (lpSprite->a_sprite[i].draw_sw == 2 || lpSprite->a_sprite[i].draw_sw == 3) {
            MGSetSprite(&SpTest, lpSprite->a_sprite[i].pos_x, lpSprite->a_sprite[i].pos_y,
                        lpSprite->a_sprite[i].width, lpSprite->a_sprite[i].height,
                        lpSprite->a_sprite[i].anime_col, lpSprite->a_sprite[i].id, 0,
                        lpSprite->a_sprite[i].tex_x, lpSprite->a_sprite[i].tex_y,
                        lpSprite->a_sprite[i].tex_w, lpSprite->a_sprite[i].tex_h,
                        lpSprite->a_sprite[i].alpha);
        } else if (lpSprite->a_sprite[i].draw_sw == 4) {
            MGSetSprite(&SpTest, lpSprite->a_sprite[i].pos_x, lpSprite->a_sprite[i].pos_y,
                        lpSprite->a_sprite[i].width, lpSprite->a_sprite[i].height,
                        lpSprite->a_sprite[i].col, lpSprite->a_sprite[i].id, 0,
                        lpSprite->a_sprite[i].tex_x, lpSprite->a_sprite[i].tex_y,
                        lpSprite->a_sprite[i].tex_w, lpSprite->a_sprite[i].tex_h,
                        lpSprite->a_sprite[i].alpha);
            BlinkAlpha(lpSprite->a_sprite[i].col);
        }

        lpTexMng = GetTexMngByID(SpTest.texID);
        lpPacket = MakeTexPacket(lpPacket, lpTexMng);
        lpPacket = MakeSpritePacketUseSpr(&SpTest, lpPacket);
    }

    lpMdlPacketMem = lpPacket;
}

void DrawSprite(MG_SPRITE_DRAW *lpSprite)
{
    int i;
    SPRITE SpTest;
    TEX_MNG *lpTexMng;
    unsigned int *lpPacket = lpMdlPacketMem;

    for (i = 0; i < SPRITE_NUM; i++) {
        if (!lpSprite->a_sprite[i].before_sw) {
            continue;
        }
        if (lpSprite->a_sprite[i].draw_sw == 0) {
            continue;
        }

        if (lpSprite->a_sprite[i].draw_sw == 1) {
            MGSetSprite(&SpTest, lpSprite->a_sprite[i].pos_x, lpSprite->a_sprite[i].pos_y,
                        lpSprite->a_sprite[i].width, lpSprite->a_sprite[i].height,
                        lpSprite->a_sprite[i].col, lpSprite->a_sprite[i].id, 0,
                        lpSprite->a_sprite[i].tex_x, lpSprite->a_sprite[i].tex_y,
                        lpSprite->a_sprite[i].tex_w, lpSprite->a_sprite[i].tex_h,
                        lpSprite->a_sprite[i].alpha);
        } else if (lpSprite->a_sprite[i].draw_sw == 2 || lpSprite->a_sprite[i].draw_sw == 3) {
            MGSetSprite(&SpTest, lpSprite->a_sprite[i].pos_x, lpSprite->a_sprite[i].pos_y,
                        lpSprite->a_sprite[i].width, lpSprite->a_sprite[i].height,
                        lpSprite->a_sprite[i].anime_col, lpSprite->a_sprite[i].id, 0,
                        lpSprite->a_sprite[i].tex_x, lpSprite->a_sprite[i].tex_y,
                        lpSprite->a_sprite[i].tex_w, lpSprite->a_sprite[i].tex_h,
                        lpSprite->a_sprite[i].alpha);
        } else if (lpSprite->a_sprite[i].draw_sw == 4) {
            MGSetSprite(&SpTest, lpSprite->a_sprite[i].pos_x, lpSprite->a_sprite[i].pos_y,
                        lpSprite->a_sprite[i].width, lpSprite->a_sprite[i].height,
                        lpSprite->a_sprite[i].col, lpSprite->a_sprite[i].id, 0,
                        lpSprite->a_sprite[i].tex_x, lpSprite->a_sprite[i].tex_y,
                        lpSprite->a_sprite[i].tex_w, lpSprite->a_sprite[i].tex_h,
                        lpSprite->a_sprite[i].alpha);
            BlinkAlpha(lpSprite->a_sprite[i].col);
        }

        lpTexMng = GetTexMngByID(SpTest.texID);
        lpPacket = MakeTexPacket(lpPacket, lpTexMng);
        lpPacket = MakeSpritePacketUseSpr(&SpTest, lpPacket);
    }

    lpMdlPacketMem = lpPacket;
}

void MGSetSprite(SPRITE *lpSp, int PosX, int PosY, int W, int H, int *col, unsigned short texID,
                 unsigned char Fst, int TexPosX, int TexPosY, int TexW, int TexH,
                 unsigned char Alpha)
{
    TEX_MNG *lpTexMng;

    memset(lpSp, 0, sizeof(SPRITE));

    lpSp->bUse = 1;

    lpSp->ver[0][0] = (PosX + 2048) << 4;
    lpSp->ver[0][1] = (PosY + 2048) << 4;
    lpSp->ver[0][2] = SPRITE_Z;

    lpSp->ver[1][0] = (PosX + W + 2048) << 4;
    lpSp->ver[1][1] = (PosY + 2048) << 4;
    lpSp->ver[1][2] = SPRITE_Z;

    lpSp->ver[2][0] = (PosX + 2048) << 4;
    lpSp->ver[2][1] = (PosY + H + 2048) << 4;
    lpSp->ver[2][2] = SPRITE_Z;

    lpSp->ver[3][0] = (PosX + W + 2048) << 4;
    lpSp->ver[3][1] = (PosY + H + 2048) << 4;
    lpSp->ver[3][2] = SPRITE_Z;

    memcpy(lpSp->col[0], col, sizeof(sceVu0IVECTOR));
    memcpy(lpSp->col[1], col, sizeof(sceVu0IVECTOR));
    memcpy(lpSp->col[2], col, sizeof(sceVu0IVECTOR));
    memcpy(lpSp->col[3], col, sizeof(sceVu0IVECTOR));

    lpSp->test.ATE = 1;
    lpSp->test.ATST = 0;
    lpSp->test.AREF = 0;
    lpSp->test.AFAIL = 3;
    lpSp->test.DATE = 0;
    lpSp->test.DATM = 0;
    lpSp->test.ZTE = 1;
    lpSp->test.ZTST = 1;

    lpSp->texID = texID;
    lpSp->Fst = Fst;
    lpSp->Alpha = Alpha;

    if (lpSp->texID != 0) {
        lpTexMng = GetTexMngByID(texID);

        lpSp->tex0 = lpTexMng->lpTm2->tex0;
        lpSp->tex1 = lpTexMng->lpTm2->tex1;

        if (lpSp->Fst == 0) {
            lpSp->uv[0][0] = TexPosX << 4;
            lpSp->uv[0][1] = TexPosY << 4;
            lpSp->uv[1][0] = (TexPosX + TexW) << 4;
            lpSp->uv[1][1] = TexPosY << 4;
            lpSp->uv[2][0] = TexPosX << 4;
            lpSp->uv[2][1] = (TexPosY + TexH) << 4;
            lpSp->uv[3][0] = (TexPosX + TexW) << 4;
            lpSp->uv[3][1] = (TexPosY + TexH) << 4;
        } else {
            lpSp->st[0][0] = 0.0f;
            lpSp->st[0][1] = 0.0f;
            lpSp->st[0][2] = 1.0f;
            lpSp->st[1][0] = 1.0f;
            lpSp->st[1][1] = 0.0f;
            lpSp->st[1][2] = 1.0f;
            lpSp->st[2][0] = 0.0f;
            lpSp->st[2][1] = 1.0f;
            lpSp->st[2][2] = 1.0f;
            lpSp->st[3][0] = 1.0f;
            lpSp->st[3][1] = 1.0f;
            lpSp->st[3][2] = 1.0f;
        }
    }
}
