#include "Sprite.h"
#include "DrawMng.h"
#include "Packet.h"
#include "Tex.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/string.h"

void SetSprite(SPRITE *lpSp, int PosX, int PosY, int w, int h, int *col, unsigned short texID,
               unsigned char Fst)
{
    TEX_MNG *lpTexMng;

    memset(lpSp, 0, sizeof(SPRITE));

    lpSp->bUse = 1;

    lpSp->ver[0][0] = (PosX + 2048) << 4;
    lpSp->ver[0][1] = (PosY + 2048) << 4;
    lpSp->ver[0][2] = -1;

    lpSp->ver[1][0] = (PosX + w + 2048) << 4;
    lpSp->ver[1][1] = (PosY + 2048) << 4;
    lpSp->ver[1][2] = -1;

    lpSp->ver[2][0] = (PosX + 2048) << 4;
    lpSp->ver[2][1] = (PosY + h + 2048) << 4;
    lpSp->ver[2][2] = -1;

    lpSp->ver[3][0] = (PosX + w + 2048) << 4;
    lpSp->ver[3][1] = (PosY + h + 2048) << 4;
    lpSp->ver[3][2] = -1;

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

    if (lpSp->texID) {
        lpTexMng = GetTexMngByID(texID);
        SetSpriteTexRegs(lpSp, lpTexMng->lpTm2->tex0, lpTexMng->lpTm2->tex1,
                         1 << lpTexMng->lpTm2->tex0.TW, 1 << lpTexMng->lpTm2->tex0.TH);
    }
}

void SetSpriteTexRegs(SPRITE *lpSp, sceGsTex0 tex0, sceGsTex1 tex1, int texW, int texH)
{
    lpSp->tex0 = tex0;
    lpSp->tex1 = tex1;

    if (!lpSp->Fst) {
        lpSp->uv[0][0] = 0;
        lpSp->uv[0][1] = 0;
        lpSp->uv[1][0] = texW << 4;
        lpSp->uv[1][1] = 0;
        lpSp->uv[2][0] = 0;
        lpSp->uv[2][1] = texH << 4;
        lpSp->uv[3][0] = texW << 4;
        lpSp->uv[3][1] = texH << 4;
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

unsigned int *MakeStripPacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket)
{
    int i;

    if (!lpSp->bUse) {
        return lpPacket;
    }

    if (!lpSp->texID) {
        *lpPacket++ = DMA_CNT(12);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(12);

        *lpPacket++ = 2;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->test;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;
        switch (lpSp->Alpha) {
        case 1:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 2, 0, 1, 0);
            break;
        case 2:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 0, 0, 1, 0);
            break;
        default:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
            break;
        }
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;

        *lpPacket++ = 0x8000 | 4;
        *lpPacket++ = GIF_PRIM(2, 76);
        *lpPacket++ = 0x41;
        *lpPacket++ = 0;

        for (i = 0; i < 4; i++) {
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[i];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[i];
        }
    } else {
        *lpPacket++ = DMA_CNT(19);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(19);

        *lpPacket++ = 5;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->test;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;
        switch (lpSp->Alpha) {
        case 1:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 2, 0, 1, 0);
            break;
        case 2:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 0, 0, 1, 0);
            break;
        default:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
            break;
        }
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex1;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex0;
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;

        if (!lpSp->Fst) {
            *lpPacket++ = 0x8000 | 4;
            *lpPacket++ = GIF_PRIM(3, 348);
            *lpPacket++ = 0x413;
            *lpPacket++ = 0;

            for (i = 0; i < 4; i++) {
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->uv[i];
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[i];
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[i];
            }
        } else {
            *lpPacket++ = 0x8000 | 4;
            *lpPacket++ = GIF_PRIM(3, 92);
            *lpPacket++ = 0x412;
            *lpPacket++ = 0;

            for (i = 0; i < 4; i++) {
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->st[i];
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[i];
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[i];
            }
        }
    }

    return lpPacket;
}

unsigned int *MakeSpritePacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket)
{
    if (!lpSp->bUse) {
        return lpPacket;
    }

    if (!lpSp->texID) {
        *lpPacket++ = DMA_CNT(8);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(8);

        *lpPacket++ = 2;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->test;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;
        switch (lpSp->Alpha) {
        case 1:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 2, 0, 1, 0);
            break;
        case 2:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 0, 0, 1, 0);
            break;
        default:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
            break;
        }
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;

        *lpPacket++ = 0x8000 | 2;
        *lpPacket++ = GIF_PRIM(2, 78);
        *lpPacket++ = 0x41;
        *lpPacket++ = 0;

        *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[0];
        *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[0];

        *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[3];
        *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[3];
    } else {
        *lpPacket++ = DMA_CNT(13);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(13);

        *lpPacket++ = 5;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->test;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;
        switch (lpSp->Alpha) {
        case 1:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 2, 0, 1, 0);
            break;
        case 2:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 0, 0, 1, 0);
            break;
        default:
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
            break;
        }
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex1;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex0;
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;

        if (!lpSp->Fst) {
            *lpPacket++ = 0x8000 | 2;
            *lpPacket++ = GIF_PRIM(3, 350);
            *lpPacket++ = 0x413;
            *lpPacket++ = 0;

            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->uv[0];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[0];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[0];

            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->uv[3];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[3];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[3];
        } else {
            *lpPacket++ = 0x8000 | 2;
            *lpPacket++ = GIF_PRIM(3, 94);
            *lpPacket++ = 0x412;
            *lpPacket++ = 0;

            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->st[0];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[0];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[0];

            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->st[3];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[3];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[3];
        }
    }

    return lpPacket;
}

/*
 * Derived. The link removed this function: nothing refers to it. .debug names lpDrawMng, which
 * nothing left here uses. The image does not say where the function stood; lines 350 to 371 are
 * free. It fills the scratchpad buffers of the drawing manager because the two functions above are
 * named for the scratchpad and nothing passes them one; what it does with them is a guess.
 */
void MakeSpritePacket(SPRITE *lpSp) /* derived name */
{
    unsigned int *lpPacket = lpDrawMng->sprBuf[lpDrawMng->sprBufID];

    lpPacket = MakeSpritePacketUseSpr(lpSp, lpPacket);

    *lpPacket++ = DMA_END(0);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = 0;

    lpDrawMng->sprBufID = !lpDrawMng->sprBufID;
}

void MakeAndKickSpritePacket(SPRITE *lpSp)
{
    static unsigned int DMABuf[192];
    unsigned int *lpPacket = DMABuf;
    TEX_MNG *lpTexMng;

    if (lpSp->texID && !lpSp->LoadOff) {
        lpTexMng = GetTexMngByID(lpSp->texID);
        lpPacket = MakeTexPacket(lpPacket, lpTexMng);
    }
    lpPacket = MakeSpritePacketUseSpr(lpSp, lpPacket);

    *lpPacket++ = DMA_END(0);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = 0;

    FlushCache(0);

    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}

    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (int)DMABuf;
    *D1_CHCR = 0x145;

    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}
}
