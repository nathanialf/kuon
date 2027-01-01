#include "SfxDraw.h"
#include "Camera.h"
#include "DrawMng.h"
#include "MathUtil.h"
#include "Packet.h"
#include "SfxCommon.h"
#include "Tex.h"
#include "Vram.h"
#include "sce/libvu0.h"
#include "sce/string.h"

/* derived names */
#define SFX_PI 3.1415927f
#define OFFSET_X 2048 /* the middle of the GS's plane */
#define OFFSET_Y 2048
#define COLOR_ONE 127.0f /* 1.0 of a colour */
#define SCREEN_ASPECT 0.875f
#define IDX_INHIBIT 0x8000 /* the bit of an index that restarts the strip */
#define IDX_MASK 0x7FFF
#define FB_COPY_TBP 0x2A00 /* where the frame's copy lies in the GS's memory */

enum { BLEND_ALPHA, BLEND_ADD, BLEND_SUB, BLEND_COPY }; /* derived names */

enum { TEXMODE_NORMAL, TEXMODE_FRAMEBUFF }; /* derived names */

enum { FVF_COLOR = 1, FVF_TEX = 2, FVF_NORMAL = 4, FVF_POS = 8 }; /* derived names */

typedef struct {
    sceVu0IVECTOR ver[4]; /* 0 */

    union {
        sceVu0IVECTOR uv[4];
        sceVu0FVECTOR st[4];
    }; /* 64 */
} SPRITE_PACKET; /* derived name */

union RENDER_STATE_ {
    u_long128 sb;

    struct {
        unsigned int bZTest : 1;
        unsigned int blend_type : 2;
        unsigned int tex_mode : 2;
        unsigned int bUseTex : 1;
        unsigned int prim_type : 4;
        unsigned int bUseST : 1;
        unsigned int bFog : 1;
        unsigned int texwrap_mode : 2;
        unsigned int dmy : 18;
        unsigned int rgba : 32;
    } b;
};

/* derived name: how one packet's vertex is told to draw */
#define SCR_FLAG_OUT(v)                                                                            \
    ((v)[0] < 0 || 4096 <= (v)[0] || (v)[1] < 0 || 4096 <= (v)[1] || (v)[2] < 0 ||                 \
     16776960.0f < (v)[2])

extern unsigned int *lpMdlPacketMem;

/* The link removed these variables: their names and types are .debug's, their values those the code was
   compiled with (docs/FINISHING.md, F19). */
const unsigned short HALF_SCREEN_W = 256;
const unsigned short HALF_SCREEN_H = 224;

static unsigned short s_fb_width_pow;
static unsigned short s_fb_height_pow;
static TEX_MNG *s_pTex = 0;
static sceVu0FVECTOR s_fb_LURD;
static union RENDER_STATE_ s_rndr_stt;

static unsigned int *_MakePacket_DrawSprite(SPRITE_PACKET *pSprite_, unsigned int *pPacket_,
                                            int *col_);
static unsigned int *_MakePacket_DrawSprite2(sceVu0IVECTOR *aPos_, unsigned int *pPacket_,
                                             sceVu0FVECTOR *aTex, int *col_);
static unsigned int *_MakePacket_SetBlend(unsigned int *lpCurDMA_, unsigned short type_);
static unsigned int *_MakePacket_CopyFrameBuffer(unsigned int *lpCurDMA);
static void _SetSprite(SPRITE_PACKET *pSpr_, float *pos_2d_, float *scale_, float rot_,
                       float *tex_pos_);
static float IntoAngle_PI(float rad);
static int CalcFog(float z);
static void MakeWSMatrix(sceVu0FMATRIX mrx, float *pos, float z_offset);
static void WldToScr(float *scr, float *pos, float z_offset);




















void SfxDraw_SetBlendType(unsigned short type_)
{ s_rndr_stt.b.blend_type = type_; }
void SfxDraw_SetTexWrapMode(unsigned short mode_) { s_rndr_stt.b.texwrap_mode = mode_; }
void SfxDraw_SetColor(unsigned int rgba_)
{ s_rndr_stt.b.rgba = rgba_; }
void SfxDraw_EnableZTest(int bEnable_)
{ s_rndr_stt.b.bZTest = bEnable_; }
void SfxDraw_EnableFog(int bEnable_)
{ s_rndr_stt.b.bFog = bEnable_; }

void SfxDraw_SetRenderStateBlock(u_long128 state_)
{ s_rndr_stt.sb = state_; }
u_long128 SfxDraw_GetRenderStateBlock(void) { return s_rndr_stt.sb; }
void SfxDraw_UseTexture(int bUse_)
{ s_rndr_stt.b.bUseTex = bUse_; }
void SfxDraw_SetPrimitiveType(unsigned short type_) { s_rndr_stt.b.prim_type = type_; }
void SfxDraw_UseST(int bUse_)
{ s_rndr_stt.b.bUseST = bUse_; }







void SfxDraw_Initialize(void)
{
    s_rndr_stt.sb = 0;
    s_rndr_stt.b.bZTest = 1;
    s_rndr_stt.b.blend_type = BLEND_ADD;
    s_rndr_stt.b.tex_mode = TEXMODE_NORMAL;
    s_rndr_stt.b.bUseTex = 1;
    s_rndr_stt.b.rgba = 0x80808080;
    s_rndr_stt.b.prim_type = 4;
    s_rndr_stt.b.bUseST = 1;
    s_rndr_stt.b.bFog = 0;
    s_rndr_stt.b.texwrap_mode = 0;

    s_fb_width_pow = 7;
    s_fb_height_pow = 7;
}



























































/* derived name: the texture and its palette sent to the GS (Tex.c's MakeTexPacket, a copy) */
static unsigned int *MakePacket_Tex(unsigned int *lpCurDMA, const TEX_MNG *lpTexMng)
{
    TM2_PICTURE *lpTm2 = lpTexMng->lpTm2;
    unsigned char *lpImage;
    unsigned char *lpClut;
    int texSize;
    int clutSize;

    texSize = GetTexSize(1 << lpTm2->tex0.TW, 1 << lpTm2->tex0.TH, lpTm2->tex0.PSM);
    lpImage = (unsigned char *)(lpTm2 + 1);
    lpClut = lpImage + lpTm2->wnum;

    lpCurDMA = LoadImage(lpTm2->tex0.TBP0, lpTexMng->texTBW, lpTexMng->texPSM, 0, 0, lpTexMng->texW,
                         lpTexMng->texH, lpImage, texSize, lpCurDMA);

    switch (lpTm2->tex0.PSM)
    {
    case 19:
    case 27:
        clutSize = GetClutSize(lpTm2->tex0.PSM, lpTm2->tex0.CPSM);
        lpCurDMA = LoadImage(lpTm2->tex0.CBP, 1, lpTm2->tex0.CPSM, 0, 0, 16, 16, lpClut, clutSize,
                             lpCurDMA);
        break;
    case 20:
    case 36:
    case 44:
        clutSize = GetClutSize(lpTm2->tex0.PSM, lpTm2->tex0.CPSM);
        lpCurDMA =
            LoadImage(lpTm2->tex0.CBP, 1, lpTm2->tex0.CPSM, 0, 0, 8, 2, lpClut, clutSize, lpCurDMA);
        break;
    }

    return lpCurDMA;
}

void SfxDraw_DrawSprite_Scr(float *pos_, sceVu0FVECTOR *scale_, float rot_, sceVu0FVECTOR *pRGBA_,
                            sceVu0FVECTOR *aTexPos_)
{
    sceVu0IVECTOR col_int;
    SPRITE_PACKET sprite;


    if (pRGBA_)
    {
        col_int[0] = COLOR_ONE * (*pRGBA_)[0];
        col_int[1] = COLOR_ONE * (*pRGBA_)[1];
        col_int[2] = COLOR_ONE * (*pRGBA_)[2];
        col_int[3] = COLOR_ONE * (*pRGBA_)[3];
    }
    else
    {
        col_int[0] = col_int[1] = col_int[2] = col_int[3] = 127;
    }



    _SetSprite(&sprite, pos_, *scale_, rot_, *aTexPos_);



    lpMdlPacketMem = _MakePacket_SetBlend(lpMdlPacketMem, s_rndr_stt.b.blend_type);


    lpMdlPacketMem = _MakePacket_DrawSprite(&sprite, lpMdlPacketMem, col_int);
}










void SfxDraw_DrawSprite_Wld(float *pos_, sceVu0FVECTOR *scale_, float rot_, sceVu0FVECTOR *pRGBA_,
                            sceVu0FVECTOR *aTexPos_, float z_offset_)
{
    sceVu0FVECTOR pos_scr;
    sceVu0FVECTOR scl_scr;


    if (!SfxCalc_CheckInsightCamera(pos_))
    {
        return;
    }

    WldToScr(pos_scr, pos_, z_offset_);
    sceVu0ScaleVector(pos_scr, pos_scr, 1.0f / pos_scr[3]);


    pos_scr[0] += HALF_SCREEN_W - 2048.0f;
    pos_scr[1] += HALF_SCREEN_H - 2048.0f;



    {
        sceVu0FVECTOR vScl = {(*scale_)[0], (*scale_)[1], Math_GetDist(pos_, *GetCameraPos()), 1.0f};
        sceVu0ApplyMatrix(vScl, lpDrawMng->vsMat, vScl);
        sceVu0ScaleVector(vScl, vScl, 1.0f / vScl[3]);
        scl_scr[0] = vScl[0] - 2048.0f;
        scl_scr[1] = vScl[1] - 2048.0f;
    }

    scl_scr[1] *= SCREEN_ASPECT;




    SfxDraw_DrawSprite_Scr(pos_scr, &scl_scr, rot_, pRGBA_, aTexPos_);
}









void SfxDraw_DrawSprite_Wld2(float *pos_, float *scale_, float rot_, float *tex_rect_,
                             float z_offset_)
{

    if (!SfxCalc_CheckInsightCamera(pos_))
    {
        return; }
    {
        sceVu0IVECTOR col_int;
        sceVu0FVECTOR aTexPos[4];
        sceVu0FVECTOR aPos[4] = {{0.5f * -scale_[0], 0.5f * -scale_[1], 0.0f, 1.0f},
                                 {0.5f * scale_[0], 0.5f * -scale_[1], 0.0f, 1.0f},
                                 {0.5f * -scale_[0], 0.5f * scale_[1], 0.0f, 1.0f},
                                 {0.5f * scale_[0], 0.5f * scale_[1], 0.0f, 1.0f}};
        sceVu0IVECTOR aPosInt[4];
        sceVu0FMATRIX mRot;
        sceVu0FMATRIX mTrn;
        sceVu0FMATRIX mWS;
        sceVu0FMATRIX mrx;

        {
            sceVu0FMATRIX mRoll;
            sceVu0FVECTOR vDir;



            sceVu0RotMatrixZ(mRoll, MRX1, IntoAngle_PI(rot_));
            SfxCalc_Ang2Vec(vDir, lpDrawMng->camAng[0], lpDrawMng->camAng[1]);
            sceVu0ScaleVector(vDir, vDir, -1.0f);
            SfxCalc_MakeMatrixFromDir(mRot, vDir);
            SFX_MUL_MATRIX(mRot, mRot, mRoll);
        }



        sceVu0CopyMatrix(mTrn, MRX1);
        sceVu0CopyVector(mTrn[3], pos_);



        SFX_MUL_MATRIX(mrx, mTrn, mRot);
        if (0.0f == z_offset_)
        {

            SFX_MUL_MATRIX(mrx, lpDrawMng->wsMat, mrx);
        }

        else
        {
            MakeWSMatrix(mWS, pos_, z_offset_);
            SFX_MUL_MATRIX(mrx, mWS, mrx);
        }


        sceVu0ApplyMatrix(aPos[0], mrx, aPos[0]);
        sceVu0ApplyMatrix(aPos[1], mrx, aPos[1]);
        sceVu0ApplyMatrix(aPos[2], mrx, aPos[2]);
        sceVu0ApplyMatrix(aPos[3], mrx, aPos[3]);



        sceVu0ScaleVector(aPos[0], aPos[0], 1.0f / aPos[0][3]);
        sceVu0ScaleVector(aPos[1], aPos[1], 1.0f / aPos[1][3]);
        sceVu0ScaleVector(aPos[2], aPos[2], 1.0f / aPos[2][3]);
        sceVu0ScaleVector(aPos[3], aPos[3], 1.0f / aPos[3][3]);


        sceVu0FTOI4Vector(aPosInt[0], aPos[0]);
        sceVu0FTOI4Vector(aPosInt[1], aPos[1]);
        sceVu0FTOI4Vector(aPosInt[2], aPos[2]);
        sceVu0FTOI4Vector(aPosInt[3], aPos[3]);



        if (s_rndr_stt.b.bFog)
        {
            int fog = CalcFog(aPos[0][2]); /* derived name */
            aPosInt[0][3] = fog;
            aPosInt[1][3] = fog;
            aPosInt[2][3] = fog;
            aPosInt[3][3] = fog;
        }
        else
        {
            aPosInt[0][3] = 0;
            aPosInt[1][3] = 0;
            aPosInt[2][3] = 0;
            aPosInt[3][3] = 0;
        }



        col_int[0] = ((int)s_rndr_stt.b.rgba >> 24) & 0xFF;
        col_int[1] = ((int)s_rndr_stt.b.rgba >> 16) & 0xFF;
        col_int[2] = ((int)s_rndr_stt.b.rgba >> 8) & 0xFF;
        col_int[3] = (int)s_rndr_stt.b.rgba & 0xFF;



        if (s_pTex)
        {

            if (s_rndr_stt.b.bUseST)
            {

                if (tex_rect_)
                {
                    aTexPos[0][0] = tex_rect_[0];
                    aTexPos[0][1] = tex_rect_[1];
                    aTexPos[1][0] = tex_rect_[2];
                    aTexPos[1][1] = tex_rect_[1];
                    aTexPos[2][0] = tex_rect_[0];
                    aTexPos[2][1] = tex_rect_[3];
                    aTexPos[3][0] = tex_rect_[2];
                    aTexPos[3][1] = tex_rect_[3];
                }
                else
                {
                    aTexPos[0][0] = 0.0f;
                    aTexPos[0][1] = 0.0f;
                    aTexPos[1][0] = 1.0f;
                    aTexPos[1][1] = 0.0f;
                    aTexPos[2][0] = 0.0f;
                    aTexPos[2][1] = 1.0f;
                    aTexPos[3][0] = 1.0f;
                    aTexPos[3][1] = 1.0f;
                }
                aTexPos[0][2] = aTexPos[1][2] = aTexPos[2][2] = aTexPos[3][2] = 1.0f;
            }

            else
            {
                if (tex_rect_)
                {
                    int left = (int)tex_rect_[0] << 4;
                    int right = (int)tex_rect_[2] << 4;
                    int top = (int)tex_rect_[1] << 4;
                    int botttom = (int)tex_rect_[3] << 4;
                    aTexPos[0][0] = left;
                    aTexPos[0][1] = top;
                    aTexPos[1][0] = right;
                    aTexPos[1][1] = top;
                    aTexPos[2][0] = left;
                    aTexPos[2][1] = botttom;
                    aTexPos[3][0] = right;
                    aTexPos[3][1] = botttom;
                }
                else
                {
                    int right = (unsigned short)(1 << s_pTex->lpTm2->tex0.TW) << 4;
                    int botttom = (unsigned short)(1 << s_pTex->lpTm2->tex0.TH) << 4;
                    aTexPos[0][0] = 0.0f;
                    aTexPos[0][1] = 0.0f;
                    aTexPos[1][0] = right;
                    aTexPos[1][1] = 0.0f;
                    aTexPos[2][0] = 0.0f;
                    aTexPos[2][1] = botttom;
                    aTexPos[3][0] = right;
                    aTexPos[3][1] = botttom;
                }
            }
        }


        lpMdlPacketMem = _MakePacket_SetBlend(lpMdlPacketMem, s_rndr_stt.b.blend_type);


        lpMdlPacketMem = _MakePacket_DrawSprite2(aPosInt, lpMdlPacketMem, aTexPos, col_int);
    }
}












void SfxDraw_DrawSprite_Wld2Pt(float *pos0_, float *pos1_, float scale_, sceVu0FVECTOR *pRGBA_,
                               float z_offset_)
{
    unsigned short i;
    sceVu0FVECTOR src_pos[2];
    sceVu0FVECTOR pos_scr[2];


    sceVu0CopyVector(src_pos[0], pos0_);
    sceVu0CopyVector(src_pos[1], pos1_);


    for (i = 0; i < 2; i++)
    {

        if (!SfxCalc_CheckInsightCamera(src_pos[i]))
        {
            return;
        }

        WldToScr(pos_scr[i], src_pos[i], z_offset_);
        sceVu0ScaleVector(pos_scr[i], pos_scr[i], 1.0f / pos_scr[i][3]);


        pos_scr[i][0] += HALF_SCREEN_W - 2048.0f;
        pos_scr[i][1] += HALF_SCREEN_H - 2048.0f;

    }


    {
        sceVu0FVECTOR vScl = {scale_, scale_, Math_GetDist(src_pos[0], *GetCameraPos()), 1.0f}; sceVu0IVECTOR col_int; SPRITE_PACKET sprite; float scl_scr[2]; /* derived name */
        sceVu0ApplyMatrix(vScl, lpDrawMng->vsMat, vScl);
        sceVu0ScaleVector(vScl, vScl, 1.0f / vScl[3]);
        scl_scr[0] = vScl[0] - 2048.0f;
        scl_scr[1] = vScl[1] - 2048.0f;


        scl_scr[1] *= SCREEN_ASPECT;










        if (pRGBA_)
        {
            col_int[0] = COLOR_ONE * (*pRGBA_)[0];
            col_int[1] = COLOR_ONE * (*pRGBA_)[1];
            col_int[2] = COLOR_ONE * (*pRGBA_)[2];
            col_int[3] = COLOR_ONE * (*pRGBA_)[3];
        }
        else
        {
            col_int[0] = col_int[1] = col_int[2] = col_int[3] = 127;
        }





        memset(&sprite, 0, sizeof(sprite));

        {
            sceVu0FVECTOR dir;
            sceVu0FVECTOR pos[4];
            sceVu0FMATRIX mRotZplus;
            sceVu0FMATRIX mRotZminus;






            sceVu0RotMatrixZ(mRotZplus, MRX1, 0.78539f);
            sceVu0RotMatrixZ(mRotZminus, MRX1, -0.78539f);


            sceVu0SubVector(dir, pos_scr[1], pos_scr[0]);
            dir[2] = dir[3] = 0.0f;
            sceVu0Normalize(dir, dir);


            sceVu0ApplyMatrix(pos[0], mRotZplus, dir);
            pos[0][0] = -pos[0][0] * scl_scr[0];
            pos[0][1] = -pos[0][1] * scl_scr[1];


            sceVu0ApplyMatrix(pos[1], mRotZminus, dir);
            pos[1][0] = -pos[1][0] * scl_scr[0];
            pos[1][1] = -pos[1][1] * scl_scr[1];


            sceVu0ApplyMatrix(pos[2], mRotZminus, dir);
            pos[2][0] = pos[2][0] * scl_scr[0];
            pos[2][1] = pos[2][1] * scl_scr[1];


            sceVu0ApplyMatrix(pos[3], mRotZplus, dir);
            pos[3][0] = pos[3][0] * scl_scr[0];
            pos[3][1] = pos[3][1] * scl_scr[1];


            sceVu0AddVector(pos[0], pos[0], pos_scr[0]);
            pos[0][2] = pos_scr[0][2];
            pos[0][3] = 1.0f;
            sceVu0AddVector(pos[1], pos[1], pos_scr[0]);
            pos[1][2] = pos_scr[0][2];
            pos[1][3] = 1.0f;
            sceVu0AddVector(pos[2], pos[2], pos_scr[1]);
            pos[2][2] = pos_scr[1][2];
            pos[2][3] = 1.0f;
            sceVu0AddVector(pos[3], pos[3], pos_scr[1]);
            pos[3][2] = pos_scr[1][2];
            pos[3][3] = 1.0f;





            sprite.ver[0][0] = ((int)(pos[0][0] - HALF_SCREEN_W) + OFFSET_X) << 4;
            sprite.ver[0][1] = ((int)(pos[0][1] - HALF_SCREEN_H) + OFFSET_Y) << 4;
            sprite.ver[0][2] = (int)pos[0][2] << 4;
            sprite.ver[0][3] = 255;

            sprite.ver[1][0] = ((int)(pos[1][0] - HALF_SCREEN_W) + OFFSET_X) << 4;
            sprite.ver[1][1] = ((int)(pos[1][1] - HALF_SCREEN_H) + OFFSET_Y) << 4;
            sprite.ver[1][2] = (int)pos[1][2] << 4;
            sprite.ver[1][3] = 255;

            sprite.ver[2][0] = ((int)(pos[2][0] - HALF_SCREEN_W) + OFFSET_X) << 4;
            sprite.ver[2][1] = ((int)(pos[2][1] - HALF_SCREEN_H) + OFFSET_Y) << 4;
            sprite.ver[2][2] = (int)pos[2][2] << 4;
            sprite.ver[2][3] = 255;

            sprite.ver[3][0] = ((int)(pos[3][0] - HALF_SCREEN_W) + OFFSET_X) << 4;
            sprite.ver[3][1] = ((int)(pos[3][1] - HALF_SCREEN_H) + OFFSET_Y) << 4;
            sprite.ver[3][2] = (int)pos[3][2] << 4;
            sprite.ver[3][3] = 255;
        }

        if (s_pTex)
        {







            sprite.st[0][0] = 0.0f;
            sprite.st[0][1] = 0.0f;
            sprite.st[0][2] = 1.0f;
            sprite.st[0][3] = 0.0f;
            sprite.st[1][0] = 1.0f;
            sprite.st[1][1] = 0.0f;
            sprite.st[1][2] = 1.0f;
            sprite.st[1][3] = 0.0f;
            sprite.st[2][0] = 0.0f;
            sprite.st[2][1] = 1.0f;
            sprite.st[2][2] = 1.0f;
            sprite.st[2][3] = 0.0f;
            sprite.st[3][0] = 1.0f;
            sprite.st[3][1] = 1.0f;
            sprite.st[3][2] = 1.0f;
            sprite.st[3][3] = 0.0f;





        }




        lpMdlPacketMem = _MakePacket_SetBlend(lpMdlPacketMem, s_rndr_stt.b.blend_type);


        {
            u_long128 sb = SfxDraw_GetRenderStateBlock();
            SfxDraw_UseST(1);
            lpMdlPacketMem = _MakePacket_DrawSprite(&sprite, lpMdlPacketMem, col_int);
            SfxDraw_SetRenderStateBlock(sb);
        }
    }
}

static float IntoAngle_PI(float rad) /* derived names: into -PI to PI */
{
    if (rad + SFX_PI >= 0.0f)
    {
        return rad - 2.0f * SFX_PI * (int)((rad + SFX_PI) / (2.0f * SFX_PI));
    }
    else
    {
        return 2.0f * SFX_PI + (rad - 2.0f * SFX_PI * (int)((rad + SFX_PI) / (2.0f * SFX_PI)));
    }
}

static float Clamp(float x, float min, float max) /* derived names */
{
    if (x < min)
    {
        return min;
    }
    if (max < x)
    {
        return max;
    }
    return x;
}

static int CalcFog(float z) /* derived names */
{
    float f = 0.0243069f * (((int)z << 4) - 587487.4f);

    return Clamp(f, 0.0f, 4080.0f);
}


















































































/* derived names: GS registers by address */
#define GS_PRIM 0
#define GS_RGBAQ 1
#define GS_ST 2
#define GS_UV 3
#define GS_XYZF2 4
#define GS_CLAMP_1 8
#define GS_XYZF3 12
#define GS_AD 14
#define GS_XYOFFSET_1 24
#define GS_TEXA 59
#define GS_SCISSOR_1 64
#define GS_FRAME_1 76
#define GS_ZBUF_1 78

/* derived names: the values of GS registers */
#define SET_TEX0(tbp, tbw, psm, tw, th, tcc)                                                       \
    ((unsigned long)(tbp) | ((unsigned long)(tbw) << 14) | ((unsigned long)(psm) << 20) |          \
     ((unsigned long)(tw) << 26) | ((unsigned long)(th) << 30) | ((unsigned long)(tcc) << 34))
#define SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                                    \
    ((unsigned long)(ate) | ((unsigned long)(atst) << 1) | ((unsigned long)(aref) << 4) |          \
     ((unsigned long)(afail) << 12) | ((unsigned long)(date) << 14) |                              \
     ((unsigned long)(datm) << 15) | ((unsigned long)(zte) << 16) | ((unsigned long)(ztst) << 17))
#define SET_RGBAQ(r, g, b, a, q)                                                                   \
    ((unsigned long)(r) | ((unsigned long)(g) << 8) | ((unsigned long)(b) << 16) |                 \
     ((unsigned long)(a) << 24) | ((unsigned long)(q) << 32))
#define SET_FRAME(fbp, fbw, psm, fbmsk)                                                            \
    ((unsigned long)(fbp) | ((unsigned long)(fbw) << 16) | ((unsigned long)(psm) << 24) |          \
     ((unsigned long)(fbmsk) << 32))
#define SET_XYOFFSET(ofx, ofy) ((unsigned long)(ofx) | ((unsigned long)(ofy) << 32))
#define SET_SCISSOR(x0, x1, y0, y1)                                                                \
    ((unsigned long)(x0) | ((unsigned long)(x1) << 16) | ((unsigned long)(y0) << 32) |             \
     ((unsigned long)(y1) << 48))
#define SET_ZBUF(zbp, psm, zmsk)                                                                   \
    ((unsigned long)(zbp) | ((unsigned long)(psm) << 24) | ((unsigned long)(zmsk) << 32))
#define SET_TEXA(ta0, aem, ta1)                                                                    \
    ((unsigned long)(ta0) | ((unsigned long)(aem) << 15) | ((unsigned long)(ta1) << 32))
#define SET_UV(u, v) ((unsigned long)(u) | ((unsigned long)(v) << 16))
#define SET_XYZ(x, y, z)                                                                           \
    ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define SET_CLAMP(wms, wmt) ((unsigned long)(wms) | ((unsigned long)(wmt) << 2))
#define PRIM_IIP 0x8
#define PRIM_TME 0x10
#define PRIM_FGE 0x20
#define PRIM_ABE 0x40
#define PRIM_FST 0x100

/* derived names: what the packets put in them */
#define Z_TEST() SET_TEST(1, 0, 0, 3, 0, 0, 1, s_rndr_stt.b.bZTest ? 2 : 1)
#define TEX0()                                                                                     \
    (s_rndr_stt.b.tex_mode == TEXMODE_FRAMEBUFF                                                    \
         ? SET_TEX0(FB_COPY_TBP, (unsigned short)((1U << s_fb_width_pow) / 64), 1, s_fb_width_pow, \
                    s_fb_height_pow, 0)                                                            \
         : *(unsigned long *)&s_pTex->lpTm2->tex0)

/* derived name: one register or value of an A+D packet */
#define PUT64(p, value) *((unsigned long *)(p))++ = (value)
#define PUT128(p, value) *((u_long128 *)(p))++ = *(u_long128 *)(value) /* derived name */

static void _SetSprite(SPRITE_PACKET *pSpr_, float *pos_2d_, float *scale_, float rot_,
                       float *tex_pos_)
{

    memset(pSpr_, 0, sizeof(SPRITE_PACKET));

    {
        sceVu0FVECTOR aPos[4];
        sceVu0FMATRIX mrx;




        aPos[0][0] = -0.5f * scale_[0];
        aPos[0][1] = -0.5f * scale_[1];
        aPos[0][2] = 0.0f;
        aPos[0][3] = 1.0f;

        aPos[1][0] = 0.5f * scale_[0];
        aPos[1][1] = -0.5f * scale_[1];
        aPos[1][2] = 0.0f;
        aPos[1][3] = 1.0f;

        aPos[2][0] = -0.5f * scale_[0];
        aPos[2][1] = 0.5f * scale_[1];
        aPos[2][2] = 0.0f;
        aPos[2][3] = 1.0f;

        aPos[3][0] = 0.5f * scale_[0];
        aPos[3][1] = 0.5f * scale_[1];
        aPos[3][2] = 0.0f;
        aPos[3][3] = 1.0f;



        sceVu0RotMatrixZ(mrx, MRX1, IntoAngle_PI(rot_));
        sceVu0ApplyMatrix(aPos[0], mrx, aPos[0]);
        sceVu0ApplyMatrix(aPos[1], mrx, aPos[1]);
        sceVu0ApplyMatrix(aPos[2], mrx, aPos[2]);
        sceVu0ApplyMatrix(aPos[3], mrx, aPos[3]);


        aPos[0][0] += pos_2d_[0] - HALF_SCREEN_W;
        aPos[0][1] += pos_2d_[1] - HALF_SCREEN_H;

        aPos[1][0] += pos_2d_[0] - HALF_SCREEN_W;
        aPos[1][1] += pos_2d_[1] - HALF_SCREEN_H;

        aPos[2][0] += pos_2d_[0] - HALF_SCREEN_W;
        aPos[2][1] += pos_2d_[1] - HALF_SCREEN_H;

        aPos[3][0] += pos_2d_[0] - HALF_SCREEN_W;
        aPos[3][1] += pos_2d_[1] - HALF_SCREEN_H;

        pSpr_->ver[0][0] = ((int)aPos[0][0] + OFFSET_X) << 4;
        pSpr_->ver[0][1] = ((int)aPos[0][1] + OFFSET_Y) << 4;
        pSpr_->ver[1][0] = ((int)aPos[1][0] + OFFSET_X) << 4;
        pSpr_->ver[1][1] = ((int)aPos[1][1] + OFFSET_Y) << 4;
        pSpr_->ver[2][0] = ((int)aPos[2][0] + OFFSET_X) << 4;
        pSpr_->ver[2][1] = ((int)aPos[2][1] + OFFSET_Y) << 4;
        pSpr_->ver[3][0] = ((int)aPos[3][0] + OFFSET_X) << 4;
        pSpr_->ver[3][1] = ((int)aPos[3][1] + OFFSET_Y) << 4;

        pSpr_->ver[0][2] = (int)pos_2d_[2] << 4;
        pSpr_->ver[1][2] = (int)pos_2d_[2] << 4;
        pSpr_->ver[2][2] = (int)pos_2d_[2] << 4;
        pSpr_->ver[3][2] = (int)pos_2d_[2] << 4;
    }


    if (s_rndr_stt.b.bFog)
    {
        int fog = CalcFog(pos_2d_[2]); /* derived name */
        pSpr_->ver[0][3] = fog;
        pSpr_->ver[1][3] = fog;
        pSpr_->ver[2][3] = fog;
        pSpr_->ver[3][3] = fog;
    }



    if (s_pTex)
    {

        if (s_rndr_stt.b.bUseST)
        {

            if (tex_pos_)
            {
                pSpr_->st[0][0] = tex_pos_[0];
                pSpr_->st[0][1] = tex_pos_[1];
                pSpr_->st[1][0] = tex_pos_[2];
                pSpr_->st[1][1] = tex_pos_[1];
                pSpr_->st[2][0] = tex_pos_[0];
                pSpr_->st[2][1] = tex_pos_[3];
                pSpr_->st[3][0] = tex_pos_[2];
                pSpr_->st[3][1] = tex_pos_[3];
            }
            else
            {
                pSpr_->st[0][0] = 0.0f;
                pSpr_->st[0][1] = 0.0f;
                pSpr_->st[1][0] = 1.0f;
                pSpr_->st[1][1] = 0.0f;
                pSpr_->st[2][0] = 0.0f;
                pSpr_->st[2][1] = 1.0f;
                pSpr_->st[3][0] = 1.0f;
                pSpr_->st[3][1] = 1.0f;
            }
            pSpr_->st[0][2] = pSpr_->st[1][2] = pSpr_->st[2][2] = pSpr_->st[3][2] = 1.0f;
        }

        else
        {
            if (tex_pos_)
            {
                int left = (int)tex_pos_[0] << 4;
                int right = (int)tex_pos_[2] << 4;
                int top = (int)tex_pos_[1] << 4;
                int botttom = (int)tex_pos_[3] << 4;
                pSpr_->uv[0][0] = left;
                pSpr_->uv[0][1] = top;
                pSpr_->uv[1][0] = right;
                pSpr_->uv[1][1] = top;
                pSpr_->uv[2][0] = left;
                pSpr_->uv[2][1] = botttom;
                pSpr_->uv[3][0] = right;
                pSpr_->uv[3][1] = botttom;
            }
            else
            {
                int right = (unsigned short)(1 << s_pTex->lpTm2->tex0.TW) << 4;
                int botttom = (unsigned short)(1 << s_pTex->lpTm2->tex0.TH) << 4;
                pSpr_->uv[0][0] = 0;
                pSpr_->uv[0][1] = 0;
                pSpr_->uv[1][0] = right;
                pSpr_->uv[1][1] = 0;
                pSpr_->uv[2][0] = 0;
                pSpr_->uv[2][1] = botttom;
                pSpr_->uv[3][0] = right;
                pSpr_->uv[3][1] = botttom;
            }
        }
    }
}







static unsigned int *_MakePacket_SetBlend(unsigned int *lpCurDMA_, unsigned short type_)
{

    *lpCurDMA_++ = DMA_CNT(2);
    *lpCurDMA_++ = 0;

    *lpCurDMA_++ = 0;
    *lpCurDMA_++ = VIF_DIRECTHL(2);

    *lpCurDMA_++ = 0x8001;
    *lpCurDMA_++ = 0x10000000;
    *lpCurDMA_++ = GS_AD;
    *lpCurDMA_++ = 0;

    switch (type_) {
    case BLEND_ALPHA:
        PUT64(lpCurDMA_, GS_ALPHA(0, 1, 0, 1, 0));
        break;
    case BLEND_ADD:
        PUT64(lpCurDMA_, GS_ALPHA(0, 2, 0, 1, 0));
        break;
    case BLEND_SUB:
        PUT64(lpCurDMA_, GS_ALPHA(2, 0, 0, 1, 0));
        break;
    case BLEND_COPY:
        PUT64(lpCurDMA_, GS_ALPHA(2, 2, 2, 0, 0));
        break;
    default:
        SFXDBG_SET_MSG(0, "Undefined Blending", 1051);
    }
    PUT64(lpCurDMA_, GS_ALPHA_1);

    return lpCurDMA_;
}

























































static unsigned int *_MakePacket_CopyFrameBuffer(unsigned int *lpCurDMA)
{

    sceGsDrawEnv *lpEnv = lpDrawMng->dbBufID == 0 ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    unsigned int tex_width = 1 << s_fb_width_pow;
    unsigned int tex_height = 1 << s_fb_height_pow;





    *lpCurDMA++ = DMA_CNT(21);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(21);


    *lpCurDMA++ = 0x800B;
    *lpCurDMA++ = GIF_PRIM(1, 6 | PRIM_TME | PRIM_ABE | PRIM_FST);
    *lpCurDMA++ = GS_AD;
    *lpCurDMA++ = 0;

    PUT64(lpCurDMA, 0);
    PUT64(lpCurDMA, GS_TEXFLUSH);
    PUT64(lpCurDMA, SET_FRAME(FB_COPY_TBP / 32, (unsigned short)(tex_width / 64), 1, 0xFF000000));
    PUT64(lpCurDMA, GS_FRAME_1);
    PUT64(lpCurDMA, SET_XYOFFSET((OFFSET_X - tex_width / 2) << 4, (OFFSET_Y - tex_height / 2) << 4));
    PUT64(lpCurDMA, GS_XYOFFSET_1);
    PUT64(lpCurDMA, SET_SCISSOR(0, tex_width - 1, 0, tex_height - 1));
    PUT64(lpCurDMA, GS_SCISSOR_1);
    PUT64(lpCurDMA, SET_ZBUF(0, 0, 1));
    PUT64(lpCurDMA, GS_ZBUF_1);
    PUT64(lpCurDMA, 0x60);
    PUT64(lpCurDMA, GS_TEX1_1);
    PUT64(lpCurDMA, SET_TEX0(lpEnv->frame1.FBP * 32, lpEnv->frame1.FBW, lpEnv->frame1.PSM, 9, 9, 0));
    PUT64(lpCurDMA, GS_TEX0_1);
    PUT64(lpCurDMA, 0);
    PUT64(lpCurDMA, GS_TEST_1);
    PUT64(lpCurDMA, GS_ALPHA(0, 1, 0, 1, 0));
    PUT64(lpCurDMA, GS_ALPHA_1);
    PUT64(lpCurDMA, SET_TEXA(0x80, 0, 0x80));
    PUT64(lpCurDMA, GS_TEXA);
    PUT64(lpCurDMA, SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000));
    PUT64(lpCurDMA, GS_RGBAQ);

    *lpCurDMA++ = 0x8002;
    *lpCurDMA++ = 0x24000000;
    *lpCurDMA++ = GS_UV | (GS_XYZF2 << 4);
    *lpCurDMA++ = 0;


    PUT64(lpCurDMA, SET_UV((unsigned short)s_fb_LURD[0] << 4, (unsigned short)s_fb_LURD[1] << 4));
    PUT64(lpCurDMA, SET_XYZ((2047 - tex_width / 2) << 4, (2047 - tex_height / 2) << 4, 0xFFFFFFFF));

    PUT64(lpCurDMA, SET_UV((unsigned short)s_fb_LURD[2] << 4, (unsigned short)s_fb_LURD[3] << 4));
    PUT64(lpCurDMA, SET_XYZ((OFFSET_X + tex_width / 2) << 4, (OFFSET_Y + tex_height / 2) << 4, 0xFFFFFFFF));


    *lpCurDMA++ = 0x8005;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = GS_AD;
    *lpCurDMA++ = 0;

    PUT64(lpCurDMA, 0);
    PUT64(lpCurDMA, GS_TEXFLUSH);
    PUT64(lpCurDMA, *(unsigned long *)&lpEnv->frame1);
    PUT64(lpCurDMA, GS_FRAME_1);
    PUT64(lpCurDMA, *(unsigned long *)&lpEnv->xyoffset1);
    PUT64(lpCurDMA, GS_XYOFFSET_1);
    PUT64(lpCurDMA, *(unsigned long *)&lpEnv->scissor1);
    PUT64(lpCurDMA, GS_SCISSOR_1);
    PUT64(lpCurDMA, *(unsigned long *)&lpEnv->zbuf1);
    PUT64(lpCurDMA, GS_ZBUF_1);





















    return lpCurDMA;
}

static inline unsigned long GetAlpha(unsigned int type) /* derived names */
{
    switch (type)
    {
    case BLEND_ALPHA:
        return GS_ALPHA(0, 1, 0, 1, 0);
    case BLEND_ADD:
        return GS_ALPHA(0, 2, 0, 1, 0);
    case BLEND_SUB:
        return GS_ALPHA(2, 0, 0, 1, 0);
    case BLEND_COPY:
        return GS_ALPHA(2, 2, 2, 0, 0);
    }
    SFXDBG_SET_MSG(0, "Undefined Blending", 1224);
    return GS_ALPHA(2, 2, 2, 0, 0);
}







static unsigned int *_MakePacket_DrawSprite(SPRITE_PACKET *pSprite_, unsigned int *pPacket_,
                                            int *col_)
{
    int i;
    unsigned int Prim;

    if (s_pTex->id == 0)
    {


        *pPacket_++ = DMA_CNT(9);
        *pPacket_++ = 0;

        *pPacket_++ = 0;
        *pPacket_++ = VIF_DIRECTHL(9);

        *pPacket_++ = 3;
        *pPacket_++ = 0x10000000;
        *pPacket_++ = GS_AD;
        *pPacket_++ = 0;

        PUT64(pPacket_, Z_TEST());
        PUT64(pPacket_, GS_TEST_1);
        PUT64(pPacket_, GetAlpha(s_rndr_stt.b.blend_type));
        PUT64(pPacket_, GS_ALPHA_1);
        PUT64(pPacket_, SET_RGBAQ(col_[0], col_[1], col_[2], col_[3], 0x3F800000));
        PUT64(pPacket_, GS_RGBAQ);



        *pPacket_++ = 0x8004;
        *pPacket_++ = GIF_PRIM(1, 4 | PRIM_IIP | PRIM_ABE);
        *pPacket_++ = GS_XYZF2;
        *pPacket_++ = 0;

        for (i = 0; i < 4; i++)
        {
            PUT128(pPacket_, pSprite_->ver[i]);
        }
    }




    else
    {
        *pPacket_++ = DMA_CNT(15);
        *pPacket_++ = 0;

        *pPacket_++ = 0;
        *pPacket_++ = VIF_DIRECTHL(15);

        *pPacket_++ = 5;
        *pPacket_++ = 0x10000000;
        *pPacket_++ = GS_AD;
        *pPacket_++ = 0;

        PUT64(pPacket_, 0);
        PUT64(pPacket_, GS_TEXFLUSH);

        PUT64(pPacket_, Z_TEST());
        PUT64(pPacket_, GS_TEST_1);

        PUT64(pPacket_, *(unsigned long *)&s_pTex->lpTm2->tex1);
        PUT64(pPacket_, GS_TEX1_1);

        PUT64(pPacket_, TEX0());
        PUT64(pPacket_, GS_TEX0_1);

        PUT64(pPacket_, SET_RGBAQ(col_[0], col_[1], col_[2], col_[3], 0x3F800000));
        PUT64(pPacket_, GS_RGBAQ);



        Prim = 4 | PRIM_IIP | PRIM_ABE | (s_rndr_stt.b.bUseST ? 0 : PRIM_FST) |
               (s_rndr_stt.b.bUseTex ? PRIM_TME : 0) | (s_rndr_stt.b.bFog ? PRIM_FGE : 0);



        *pPacket_++ = 0x8004;
        *pPacket_++ = GIF_PRIM(2, Prim);
        *pPacket_++ = (s_rndr_stt.b.bUseST ? GS_ST : GS_UV) | (GS_XYZF2 << 4);
        *pPacket_++ = 0;



        for (i = 0; i < 4; i++)
        {
            PUT128(pPacket_, pSprite_->uv[i]);
            PUT128(pPacket_, pSprite_->ver[i]);
        }
    }

    return pPacket_;
}








static unsigned int *_MakePacket_DrawSprite2(sceVu0IVECTOR *aPos_, unsigned int *pPacket_,
                                             sceVu0FVECTOR *aTex, int *col_)
{
    int i;
    unsigned int Prim;

    if (s_pTex->id == 0)
    {


        *pPacket_++ = DMA_CNT(9);
        *pPacket_++ = 0;

        *pPacket_++ = 0;
        *pPacket_++ = VIF_DIRECTHL(9);

        *pPacket_++ = 3;
        *pPacket_++ = 0x10000000;
        *pPacket_++ = GS_AD;
        *pPacket_++ = 0;

        PUT64(pPacket_, Z_TEST());
        PUT64(pPacket_, GS_TEST_1);
        PUT64(pPacket_, GetAlpha(s_rndr_stt.b.blend_type));
        PUT64(pPacket_, GS_ALPHA_1);
        PUT64(pPacket_, SET_RGBAQ(col_[0], col_[1], col_[2], col_[3], 0x3F800000));
        PUT64(pPacket_, GS_RGBAQ);



        *pPacket_++ = 0x8004;
        *pPacket_++ = GIF_PRIM(1, 4 | PRIM_IIP | PRIM_ABE);
        *pPacket_++ = GS_XYZF2;
        *pPacket_++ = 0;

        for (i = 0; i < 4; i++)
        {
            PUT128(pPacket_, aPos_[i]);
        }
    }




    else
    {
        *pPacket_++ = DMA_CNT(15);
        *pPacket_++ = 0;

        *pPacket_++ = 0;
        *pPacket_++ = VIF_DIRECTHL(15);

        *pPacket_++ = 5;
        *pPacket_++ = 0x10000000;
        *pPacket_++ = GS_AD;
        *pPacket_++ = 0;

        PUT64(pPacket_, 0);
        PUT64(pPacket_, GS_TEXFLUSH);

        PUT64(pPacket_, Z_TEST());
        PUT64(pPacket_, GS_TEST_1);

        PUT64(pPacket_, *(unsigned long *)&s_pTex->lpTm2->tex1);
        PUT64(pPacket_, GS_TEX1_1);

        PUT64(pPacket_, TEX0());
        PUT64(pPacket_, GS_TEX0_1);

        PUT64(pPacket_, SET_RGBAQ(col_[0], col_[1], col_[2], col_[3], 0x3F800000));
        PUT64(pPacket_, GS_RGBAQ);



        Prim = 4 | PRIM_IIP | PRIM_ABE | (s_rndr_stt.b.bUseST ? 0 : PRIM_FST) |
               (s_rndr_stt.b.bUseTex ? PRIM_TME : 0) | (s_rndr_stt.b.bFog ? PRIM_FGE : 0);



        *pPacket_++ = 0x8004;
        *pPacket_++ = GIF_PRIM(2, Prim);
        *pPacket_++ = (s_rndr_stt.b.bUseST ? GS_ST : GS_UV) | (GS_XYZF2 << 4);
        *pPacket_++ = 0;



        for (i = 0; i < 4; i++)
        {
            PUT128(pPacket_, aTex[i]);
            PUT128(pPacket_, aPos_[i]);
        }
    }

    return pPacket_;
}








void SfxDraw_SetTexture(TEX_MNG *pTex_)
{
    s_rndr_stt.b.tex_mode = TEXMODE_NORMAL;
    s_pTex = pTex_;


    lpMdlPacketMem = MakePacket_Tex(lpMdlPacketMem, s_pTex);
}









void SfxDraw_SetTexture_NoLoad(TEX_MNG *pTex_)
{
    s_rndr_stt.b.tex_mode = TEXMODE_NORMAL;
    s_pTex = pTex_;
}




























































void SfxDraw_SetTexture_FrameBuff(unsigned short width_pow_, unsigned short height_pow_,
                                  sceVu0FVECTOR *pLURD_)
{
    s_rndr_stt.b.tex_mode = TEXMODE_FRAMEBUFF;
    s_fb_width_pow = width_pow_;
    s_fb_height_pow = height_pow_;
    if (pLURD_)
    {
        sceVu0CopyVector(s_fb_LURD, *pLURD_);
    }
    else
    {
        sceVu0CopyVector(s_fb_LURD, (sceVu0FVECTOR){0.0f, 0.0f, 512.0f, 448.0f});
    }


    lpMdlPacketMem = _MakePacket_CopyFrameBuffer(lpMdlPacketMem);

}

/* derived names: the camera's matrix with the depth drawn towards the eye by z_offset */
static void MakeWSMatrix(sceVu0FMATRIX mrx, float *pos, float z_offset)
{
    sceVu0FVECTOR vPos;
    sceVu0FMATRIX mCS;

    sceVu0CopyMatrix(mCS, lpDrawMng->lcMat);
    sceVu0ApplyMatrix(vPos, lpDrawMng->wvMat, pos);
    mCS[2][2] *= 1.0f + 10.0f * z_offset / (100.05f * vPos[2] * (vPos[2] + z_offset));
    SFX_MUL_MATRIX(mrx, mCS, lpDrawMng->wvMat);
    SFX_MUL_MATRIX(mrx, lpDrawMng->csMat, mrx);
}

/* derived names: a point of the world on the screen */
static void WldToScr(float *scr, float *pos, float z_offset)
{
    if (0.0f != z_offset)
    {
        sceVu0FMATRIX mWS;

        MakeWSMatrix(mWS, pos, z_offset);
        sceVu0ApplyMatrix(scr, mWS, pos);
    }
    else
    {
        sceVu0ApplyMatrix(scr, lpDrawMng->wsMat, pos);
    }
}













































































































void SfxDraw_DrawIndexedPrimitive(sceVu0FVECTOR *aVert_, sceVu0FVECTOR *aTexPos_,
                                  unsigned short *aIdx_, unsigned short num_vert_)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    unsigned int nQWD = num_vert_ * 2 + 6;


    *lpPacket++ = DMA_CNT(nQWD);
    *lpPacket++ = 0;

    *lpPacket++ = 0;
    *lpPacket++ = 0x50000000 | nQWD;

    *lpPacket++ = 2;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = GS_AD;
    *lpPacket++ = 0;

    PUT64(lpPacket, Z_TEST());
    PUT64(lpPacket, GS_TEST_1);

    PUT64(lpPacket, TEX0());
    PUT64(lpPacket, GS_TEX0_1);

    *lpPacket++ = 1;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = GS_RGBAQ;
    *lpPacket++ = 0;


    {
        sceVu0IVECTOR col = {(s_rndr_stt.b.rgba >> 24) & 0xFF, (s_rndr_stt.b.rgba >> 16) & 0xFF,
                             (s_rndr_stt.b.rgba >> 8) & 0xFF, s_rndr_stt.b.rgba & 0xFF};


        PUT128(lpPacket, col);
    }








    {
        unsigned int Prim =
            s_rndr_stt.b.prim_type | PRIM_IIP | PRIM_ABE | (s_rndr_stt.b.bUseST ? 0 : PRIM_FST) |
            (s_rndr_stt.b.bUseTex ? PRIM_TME : 0) | (s_rndr_stt.b.bFog ? PRIM_FGE : 0);

        *lpPacket++ = 0x8000 | (unsigned short)num_vert_;
        *lpPacket++ = GIF_PRIM(2, Prim);
        *lpPacket++ = (s_rndr_stt.b.bUseST ? GS_ST : GS_UV) | (GS_AD << 4);
        *lpPacket++ = 0;
    }

    {
        int i;


        for (i = 0; i < num_vert_; i++)
        {
            sceVu0IVECTOR ivec;
            unsigned short idx = aIdx_[i]; /* derived name */



            PUT128(lpPacket, aTexPos_[idx & IDX_MASK]);





            sceVu0FTOI0Vector(ivec, aVert_[idx & IDX_MASK]);
            ivec[0] += OFFSET_X - HALF_SCREEN_W;
            ivec[1] += OFFSET_Y - HALF_SCREEN_H;
            ivec[0] <<= 4;
            ivec[1] <<= 4;
            PUT64(lpPacket, SET_XYZ(ivec[0], ivec[1], ivec[2]));
            if (idx & IDX_INHIBIT) { PUT64(lpPacket, GS_XYZF3); }
            else { PUT64(lpPacket, GS_XYZF2); }

        }
    }

    lpMdlPacketMem = lpPacket;
}









void SfxDraw_DrawIndexedPrimitive2(sceVu0FVECTOR *aVert_, unsigned int *aColor_,
                                   sceVu0FVECTOR *aTexPos_, unsigned short *aIdx_,
                                   unsigned short num_vert_)
{
    unsigned int *lpPacket;
    unsigned int nQWD = num_vert_ * 3 + 4;



    lpPacket = _MakePacket_SetBlend(lpMdlPacketMem, s_rndr_stt.b.blend_type);

















    *lpPacket++ = DMA_CNT(nQWD);
    *lpPacket++ = 0;

    *lpPacket++ = 0;
    *lpPacket++ = 0x50000000 | nQWD;

    *lpPacket++ = 2;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = GS_AD;
    *lpPacket++ = 0;

    PUT64(lpPacket, Z_TEST());
    PUT64(lpPacket, GS_TEST_1);

    PUT64(lpPacket, TEX0());
    PUT64(lpPacket, GS_TEX0_1);


    {
        unsigned int Prim =
            s_rndr_stt.b.prim_type | PRIM_IIP | PRIM_ABE | (s_rndr_stt.b.bUseST ? 0 : PRIM_FST) |
            (s_rndr_stt.b.bUseTex ? PRIM_TME : 0) | (s_rndr_stt.b.bFog ? PRIM_FGE : 0);

        *lpPacket++ = 0x8000 | (unsigned short)num_vert_;
        *lpPacket++ = GIF_PRIM(3, Prim);
        *lpPacket++ = (s_rndr_stt.b.bUseST ? GS_ST : GS_UV) | (GS_RGBAQ << 4) | (GS_AD << 8);
        *lpPacket++ = 0;
    }


    {
        int i;
        int bInhibit_last0 = 0;
        int bInhibit_last1 = 0;
        for (i = 0; i < num_vert_; i++)
        {
            unsigned short idx = aIdx_[i]; /* derived name */
            int bInhibit = idx & IDX_INHIBIT;
            sceVu0IVECTOR ivec;
            int bDraw; /* derived name */

            PUT128(lpPacket, aTexPos_[idx & IDX_MASK]);

            {
                unsigned int col[4]; /* derived name */

                col[0] = (aColor_[idx & IDX_MASK] >> 24) & 0xFF;
                col[1] = (aColor_[idx & IDX_MASK] >> 16) & 0xFF;
                col[2] = (aColor_[idx & IDX_MASK] >> 8) & 0xFF;
                col[3] = aColor_[idx & IDX_MASK] & 0xFF;
                PUT64(lpPacket, (unsigned long)col[0] | ((unsigned long)col[1] << 32));
                PUT64(lpPacket, (unsigned long)col[2] | ((unsigned long)col[3] << 32));
            }




            sceVu0FTOI0Vector(ivec, aVert_[idx & IDX_MASK]);
            ivec[0] += OFFSET_X - HALF_SCREEN_W;
            ivec[1] += OFFSET_Y - HALF_SCREEN_H;


            if (SCR_FLAG_OUT(ivec))
            {



                bInhibit = 1;
            }

            ivec[0] <<= 4;
            ivec[1] <<= 4;
            PUT64(lpPacket, SET_XYZ(ivec[0], ivec[1], ivec[2]));

            bDraw = !(bInhibit || bInhibit_last0 || bInhibit_last1);
            if (bDraw) { PUT64(lpPacket, GS_XYZF2); }
            else { PUT64(lpPacket, GS_XYZF3); }



            bInhibit_last0 = bInhibit_last1;
            bInhibit_last1 = bInhibit;
        }
    }

    lpMdlPacketMem = lpPacket;
}

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps two
 * arrays of five vectors that no function left owns. The place is one of 168 free lines (175 and 140
 * are free elsewhere); the name and the uses of the arrays are derived.
 */
void SfxDraw_SetVertex5(int i_, float *pos_, float *tex_) /* derived name */
{
    sceVu0FVECTOR aPos[5];
    sceVu0FVECTOR aTexPos[5];

    sceVu0CopyVector(aPos[i_], pos_);
    sceVu0CopyVector(aTexPos[i_], tex_);
}
























































































































































void SfxDraw_DrawIndexedPrimitive3(unsigned short fvf_, void *aVert_, unsigned short *aIdx_,
                                   unsigned short num_indices_)
{
    int num_flag = 0;
    unsigned int *lpPacket;
    unsigned int nQWD;
    unsigned int size_1vert;



    size_1vert =
        (fvf_ & FVF_TEX ? 8 : 0) +
        ((fvf_ & FVF_COLOR ? 4 : 0) + ((fvf_ & FVF_POS ? 16 : 0) + (fvf_ & FVF_NORMAL ? 16 : 0)));

    if (size_1vert % 16) { size_1vert += 16 - size_1vert % 16; }

    {
        int m;


        for (m = 0; fvf_ >> m; m++) { if ((fvf_ >> m) & 1) { num_flag++; } }
    }




    nQWD = num_indices_ * num_flag + 5;



    lpPacket = _MakePacket_SetBlend(lpMdlPacketMem, s_rndr_stt.b.blend_type);



    *lpPacket++ = DMA_CNT(nQWD);
    *lpPacket++ = 0;

    *lpPacket++ = 0;
    *lpPacket++ = 0x50000000 | nQWD;


    *lpPacket++ = 3;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = GS_AD;
    *lpPacket++ = 0;

    PUT64(lpPacket, Z_TEST());
    PUT64(lpPacket, GS_TEST_1);

    PUT64(lpPacket, TEX0());
    PUT64(lpPacket, GS_TEX0_1);

    PUT64(lpPacket, SET_CLAMP(s_rndr_stt.b.texwrap_mode, s_rndr_stt.b.texwrap_mode));
    PUT64(lpPacket, GS_CLAMP_1);



    {
        unsigned int Prim =
            s_rndr_stt.b.prim_type | PRIM_IIP | PRIM_ABE | (s_rndr_stt.b.bUseST ? 0 : PRIM_FST) |
            (s_rndr_stt.b.bUseTex ? PRIM_TME : 0) | (s_rndr_stt.b.bFog ? PRIM_FGE : 0);

        *lpPacket++ = 0x8000 | (unsigned short)num_indices_;
        *lpPacket++ = GIF_PRIM(3, Prim);
        *lpPacket++ = (fvf_ & FVF_TEX ? (s_rndr_stt.b.bUseST ? GS_ST : GS_UV) : 0) |
                      (fvf_ & FVF_COLOR ? GS_RGBAQ << 4 : 0) | (fvf_ & FVF_POS ? GS_AD << 8 : 0);

        *lpPacket++ = 0;
    }


    {
        int i;
        int bInhibit_last0 = 0;
        int bInhibit_last1 = 0;
        for (i = 0; i < num_indices_; i++)
        {

            int bInhibit = aIdx_[i] & IDX_INHIBIT; int bDraw; /* derived name */
            unsigned char *pVertHead = (unsigned char *)aVert_ + size_1vert * (aIdx_[i] & IDX_MASK);


            if (fvf_ & FVF_TEX)
            {
                float s = ((float *)pVertHead)[0]; /* derived name */
                float t = ((float *)pVertHead)[1];
                float q = ((float *)pVertHead)[2];

                *((float *)lpPacket)++ = s;
                *((float *)lpPacket)++ = t;
                *((float *)lpPacket)++ = q;
                *lpPacket++ = 0;

                pVertHead += sizeof(float[3]);
            }


            if (fvf_ & FVF_COLOR) {
                unsigned int col[4]; /* derived name */
                col[0] = (*(unsigned int *)pVertHead >> 24) & 0xFF;
                col[1] = (*(unsigned int *)pVertHead >> 16) & 0xFF;
                col[2] = (*(unsigned int *)pVertHead >> 8) & 0xFF;
                col[3] = *(unsigned int *)pVertHead & 0xFF;
                PUT64(lpPacket, (unsigned long)col[0] | ((unsigned long)col[1] << 32));
                PUT64(lpPacket, (unsigned long)col[2] | ((unsigned long)col[3] << 32));

                pVertHead += sizeof(unsigned int);
            }


            pVertHead += (unsigned int)pVertHead % 16 ? 16 - (unsigned int)pVertHead % 16 : 0;


            if (fvf_ & FVF_POS)
            {
                sceVu0IVECTOR ivec;
                sceVu0FTOI0Vector(ivec, (float *)pVertHead);


                if (SCR_FLAG_OUT(ivec))
                {


                    bInhibit = 1;
                }

                ivec[0] <<= 4;
                ivec[1] <<= 4;
                PUT64(lpPacket, SET_XYZ(ivec[0], ivec[1], ivec[2]));

                bDraw = !(bInhibit || bInhibit_last0 || bInhibit_last1);
                if (bDraw) { PUT64(lpPacket, GS_XYZF2); }
                else { PUT64(lpPacket, GS_XYZF3); }



            }
            bInhibit_last0 = bInhibit_last1;
            bInhibit_last1 = bInhibit;
        }
    }

    lpMdlPacketMem = lpPacket;
}
