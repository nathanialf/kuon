/*
 * Mirror.c
 *
 * Water surfaces: flat squares that show the frame drawn so far through a grid of texture
 * coordinates two sine waves move.
 */
#include "Mirror.h"

#include "Draw.h"
#include "DrawOT.h"
#include "Main.h"
#include "Model.h"
#include "Packet.h"
#include "Vmd.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/string.h"

#define NULL 0
#define PI 3.14159265f /* derived name */

#define WATER_SURFACE_NUM 32 /* derived name */
#define WATER_GRID_NUM 6     /* derived name: points on a side of a surface */
#define WATER_GRID_SIZE 0.4f /* derived name: the distance between two of them */

#define MIRROR_FBP 0x1DE /* derived name: where the texture is */
#define MIRROR_ZBP 0x1EE /* derived name */
#define PSMCT16 2        /* derived name */
#define PSMZ16 0x32      /* derived name */

#define GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                                 \
    ((unsigned long)(ate) | ((unsigned long)(atst) << 1) | ((unsigned long)(aref) << 4) |          \
     ((unsigned long)(afail) << 12) | ((unsigned long)(date) << 14) |                              \
     ((unsigned long)(datm) << 15) | ((unsigned long)(zte) << 16) |                                \
     ((unsigned long)(ztst) << 17)) /* derived name */

/* Brings an angle back into -PI to PI.  Derived name. */
#define NORM_ANGLE(ang)                                                                            \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

/* A matrix from a position, an angle and a scale, each taken once.  The base has no local for them,
   so a function was expanded here.  Derived name. */
#define MAKE_MATRIX(mat, pos, ang, scl)                                                            \
    {                                                                                              \
        float *_scl = (scl);                                                                       \
        float *_ang = (ang);                                                                       \
        float *_pos = (pos);                                                                       \
        float _r[3];                                                                               \
        float _s[3];                                                                               \
        float _c[3];                                                                               \
        _r[0] = NORM_ANGLE(_ang[0]);                                                               \
        _r[1] = NORM_ANGLE(_ang[1]);                                                               \
        _r[2] = NORM_ANGLE(_ang[2]);                                                               \
        _s[0] = sinf(_r[0]);                                                                       \
        _c[0] = cosf(_r[0]);                                                                       \
        _s[2] = sinf(_r[2]);                                                                       \
        _c[2] = cosf(_r[2]);                                                                       \
        _s[1] = sinf(_r[1]);                                                                       \
        _c[1] = cosf(_r[1]);                                                                       \
        (mat)[0][0] = _scl[0] * _c[1] * _c[2];                                                     \
        (mat)[0][1] = _scl[0] * _s[2];                                                             \
        (mat)[0][2] = _scl[0] * -_s[1] * _c[2];                                                    \
        (mat)[0][3] = 0.0f;                                                                        \
        (mat)[1][0] = _scl[1] * (_s[1] * _s[0] - _c[1] * _s[2] * _c[0]);                           \
        (mat)[1][1] = _scl[1] * _c[2] * _c[0];                                                     \
        (mat)[1][2] = _scl[1] * (_c[1] * _s[0] + _s[1] * _s[2] * _c[0]);                           \
        (mat)[1][3] = 0.0f;                                                                        \
        (mat)[2][0] = _scl[2] * (_s[1] * _c[0] + _c[1] * _s[2] * _s[0]);                           \
        (mat)[2][1] = _scl[2] * -_c[2] * _s[0];                                                    \
        (mat)[2][2] = _scl[2] * (_c[1] * _c[0] - _s[1] * _s[2] * _s[0]);                           \
        (mat)[2][3] = 0.0f;                                                                        \
        (mat)[3][0] = _pos[0];                                                                     \
        (mat)[3][1] = _pos[1];                                                                     \
        (mat)[3][2] = _pos[2];                                                                     \
        (mat)[3][3] = 1.0f;                                                                        \
    }

/* If a screen position is one the GS can draw.  Derived name. */
#define IS_INSIDE_SCREEN(xyz)                                                                      \
    ((xyz)[0] > 0 && (xyz)[0] < 0x10000 && (xyz)[1] > 0 && (xyz)[1] < 0x10000 && (xyz)[2] > 0 &&   \
     (xyz)[2] < 0xFFFFFF)

/* The place of one surface. */
typedef struct {
    float Pos[4];
    float Ang[4];
} WATER_INFO; /* derived name */

/* The surfaces one camera of a scene sees. */
typedef struct {
    unsigned char SceneNo;
    unsigned char CameraNo;
    short InfoNum;
    WATER_INFO *lpWaterInfo;
} WATER_CAMERA_INFO; /* derived name */

typedef struct {
    unsigned char Use;
    unsigned char unused[3];
    float Phase[2];
    float Wavelength[2];
    float Amplitude[2];
    float Speed[2];
    WATER_INFO *lpWaterInfo;
} WATER_SURFACE_MNG; /* derived name */

static void UpdateWaterSurface(WATER_SURFACE_MNG *lpWaterMng);
static void DrawWaterSurface(WATER_SURFACE_MNG *lpWaterMng);
static void MakeMirrorTexture(void);

/* No camera refers to these six: the developer's link removed them, and their contents are not in
   the image (finishing ticket F19). */
static WATER_INFO WaterInfo_6_4[6];
static WATER_INFO WaterInfo_51_4[10];
static WATER_INFO WaterInfo_72_0[7];
static WATER_INFO WaterInfo_77_1[8];
static WATER_INFO WaterInfo_84_3[6];
static WATER_INFO WaterInfo_86_3[20];

static WATER_INFO WaterInfo_6_8[5] = {
#include "Mirror/WaterInfo_6_8.inc"
};
static WATER_INFO WaterInfo_8_2[7] = {
#include "Mirror/WaterInfo_8_2.inc"
};
static WATER_INFO WaterInfo_10_5[9] = {
#include "Mirror/WaterInfo_10_5.inc"
};
static WATER_INFO WaterInfo_10_10[11] = {
#include "Mirror/WaterInfo_10_10.inc"
};
static WATER_INFO WaterInfo_35_0[3] = {
#include "Mirror/WaterInfo_35_0.inc"
};
static WATER_INFO WaterInfo_35_3[4] = {
#include "Mirror/WaterInfo_35_3.inc"
};
static WATER_INFO WaterInfo_35_6[5] = {
#include "Mirror/WaterInfo_35_6.inc"
};
static WATER_INFO WaterInfo_35_7[6] = {
#include "Mirror/WaterInfo_35_7.inc"
};
static WATER_INFO WaterInfo_40_3[6] = {
#include "Mirror/WaterInfo_40_3.inc"
};
static WATER_INFO WaterInfo_51_11[5] = {
#include "Mirror/WaterInfo_51_11.inc"
};
static WATER_INFO WaterInfo_51_21[1] = {
#include "Mirror/WaterInfo_51_21.inc"
};
static WATER_INFO WaterInfo_72_8[7] = {
#include "Mirror/WaterInfo_72_8.inc"
};
static WATER_INFO WaterInfo_72_9[14] = {
#include "Mirror/WaterInfo_72_9.inc"
};
static WATER_INFO WaterInfo_74_4[2] = {
#include "Mirror/WaterInfo_74_4.inc"
};
static WATER_INFO WaterInfo_74_5[5] = {
#include "Mirror/WaterInfo_74_5.inc"
};
static WATER_INFO WaterInfo_74_7[5] = {
#include "Mirror/WaterInfo_74_7.inc"
};
static WATER_INFO WaterInfo_77_3[6] = {
#include "Mirror/WaterInfo_77_3.inc"
};
static WATER_INFO WaterInfo_78_1[5] = {
#include "Mirror/WaterInfo_78_1.inc"
};
static WATER_INFO WaterInfo_78_2[17] = {
#include "Mirror/WaterInfo_78_2.inc"
};
static WATER_INFO WaterInfo_81_1[3] = {
#include "Mirror/WaterInfo_81_1.inc"
};
static WATER_INFO WaterInfo_81_2[6] = {
#include "Mirror/WaterInfo_81_2.inc"
};
static WATER_INFO WaterInfo_82_0[4] = {
#include "Mirror/WaterInfo_82_0.inc"
};
static WATER_INFO WaterInfo_82_1[8] = {
#include "Mirror/WaterInfo_82_1.inc"
};
static WATER_INFO WaterInfo_84_72[3] = {
#include "Mirror/WaterInfo_84_72.inc"
};
static WATER_INFO WaterInfo_86_5[4] = {
#include "Mirror/WaterInfo_86_5.inc"
};
static WATER_INFO WaterInfo_86_8[6] = {
#include "Mirror/WaterInfo_86_8.inc"
};
static WATER_INFO WaterInfo_87_4[6] = {
#include "Mirror/WaterInfo_87_4.inc"
};
static WATER_INFO WaterInfo_87_8[30] = {
#include "Mirror/WaterInfo_87_8.inc"
};
static WATER_CAMERA_INFO WaterCameraInfo[34] = {
#include "Mirror/WaterCameraInfo.inc"
};

static WATER_CAMERA_INFO *sCurWaterCameraInfo;
static WATER_SURFACE_MNG WaterSurfaceMng[WATER_SURFACE_NUM];
static float WorldPos[WATER_GRID_NUM][WATER_GRID_NUM][4];
static int ScreenXYZ[WATER_GRID_NUM][WATER_GRID_NUM][4];
static float ScreenST[WATER_GRID_NUM][WATER_GRID_NUM][4];
static int ScreenRGBA[WATER_GRID_NUM][WATER_GRID_NUM][4];
static unsigned char OuterFlag[WATER_GRID_NUM][WATER_GRID_NUM];
static float SinTable[WATER_GRID_NUM][2];

void InitMirror(void)
{
    int x;
    int z;

    for (x = 0; x < WATER_GRID_NUM; x++) {
        for (z = 0; z < WATER_GRID_NUM; z++) {
            WorldPos[x][z][0] = WATER_GRID_SIZE * ((float)x - 2.5f);
            WorldPos[x][z][1] = 0.0f;
            WorldPos[x][z][2] = WATER_GRID_SIZE * ((float)z - 2.5f);
            WorldPos[x][z][3] = 1.0f;
            ScreenST[x][z][2] = 1.0f;
            ScreenST[x][z][3] = 0.0f;
            ScreenRGBA[x][z][3] = 128;
        }
    }
    sCurWaterCameraInfo = NULL;
}

/* Derived name: the image has no copy of this function. */
static void SetWaterSurface(int No, WATER_INFO *lpWaterInfo)
{
    WATER_SURFACE_MNG *lpWaterMng = &WaterSurfaceMng[No];

    lpWaterMng->Use = 1;
    lpWaterMng->Phase[0] = 0.0f;
    lpWaterMng->Wavelength[0] = 1.0f;
    lpWaterMng->Amplitude[0] = WATER_GRID_SIZE * 0.1f;
    lpWaterMng->Speed[0] = 0.05235f;
    lpWaterMng->Phase[1] = 0.0f;
    lpWaterMng->Wavelength[1] = 2.0f / 3.0f;
    lpWaterMng->Amplitude[1] = WATER_GRID_SIZE * 0.1f;
    lpWaterMng->Speed[1] = 0.05235f;
    lpWaterMng->lpWaterInfo = lpWaterInfo;
}

void SetMirror(unsigned char SceneNo, unsigned char CameraNo)
{
    WATER_INFO *lpWaterInfo;
    int i;

    memset(WaterSurfaceMng, 0, sizeof(WaterSurfaceMng));

    sCurWaterCameraInfo = WaterCameraInfo;
    while (1) {
        if (sCurWaterCameraInfo->SceneNo == 0) {
            sCurWaterCameraInfo = NULL;
            return;
        }
        if (sCurWaterCameraInfo->SceneNo == SceneNo && sCurWaterCameraInfo->CameraNo == CameraNo) {
            break;
        }
        sCurWaterCameraInfo++;
    }

    lpWaterInfo = sCurWaterCameraInfo->lpWaterInfo;
    for (i = 0; i < sCurWaterCameraInfo->InfoNum; i++) {
        SetWaterSurface(i, &lpWaterInfo[i]);
    }
}

void DrawMirror(void)
{
    WATER_SURFACE_MNG *lpWaterMng;
    int i;

    if (sCurWaterCameraInfo == NULL) {
        return;
    }

    MakeMirrorTexture();

    lpWaterMng = WaterSurfaceMng;
    for (i = 0; i < WATER_SURFACE_NUM; i++, lpWaterMng++) {
        if (!lpWaterMng->Use) {
            break;
        }
        UpdateWaterSurface(lpWaterMng);
        DrawWaterSurface(lpWaterMng);
    }
}

static void UpdateWaterSurface(WATER_SURFACE_MNG *lpWaterMng)
{
    int x;
    int z;
    int i;
    float Angle;
    sceVu0FMATRIX lsMat;
    sceVu0FVECTOR WorldST;
    sceVu0IVECTOR ScreenUV;
    float Rate0;
    float Rate1;
    float Rate2;

    if (!GameSt.Pause) {
        for (i = 0; i < 2; i++) {
            for (x = 0; x < WATER_GRID_NUM; x++) {
                Angle = lpWaterMng->Phase[i] +
                        PI * 2.0f * (WorldPos[x][0][0] / lpWaterMng->Wavelength[i]);
                SinTable[x][i] = lpWaterMng->Amplitude[i] * sinf(NORM_ANGLE(Angle));
            }
            lpWaterMng->Phase[i] += lpWaterMng->Speed[i];
        }
    }

    MAKE_MATRIX(lsMat, lpWaterMng->lpWaterInfo->Pos, lpWaterMng->lpWaterInfo->Ang,
                ((sceVu0FVECTOR){1.0f, 1.0f, 1.0f, 1.0f}));
    sceVu0MulMatrix(lsMat, lpDrawMng->wsMat, lsMat);

    sceVu0RotTransPersN(ScreenXYZ[0], lsMat, WorldPos[0], WATER_GRID_NUM * WATER_GRID_NUM, 0);
    for (x = 0; x < WATER_GRID_NUM; x++) {
        for (z = 0; z < WATER_GRID_NUM; z++) {
            sceVu0CopyVector(WorldST, WorldPos[x][z]);
            WorldST[0] += SinTable[x][0];
            WorldST[1] += SinTable[z][1];
            sceVu0RotTransPers(ScreenUV, lsMat, WorldST, 0);
            ScreenST[x][z][0] = (float)(ScreenUV[0] - (1792 << 4)) / (512 << 4);
            ScreenST[x][z][1] = (float)(ScreenUV[1] - (1824 << 4)) / (512 << 4);

            Rate1 = 0.5f * ((lpWaterMng->Amplitude[0] + SinTable[x][0]) / lpWaterMng->Amplitude[0]);
            Rate2 = 0.5f * ((lpWaterMng->Amplitude[1] + SinTable[z][1]) / lpWaterMng->Amplitude[1]);
            Rate0 = Rate1 * Rate1 + Rate2 * Rate2;
            if (Rate0 > 1.0f) {
                Rate0 = 1.0f;
            }
            ScreenRGBA[x][z][0] = ScreenRGBA[x][z][1] = ScreenRGBA[x][z][2] =
                64.0f + 64.0f * (1.0f - Rate0);

            OuterFlag[x][z] = !IS_INSIDE_SCREEN(ScreenXYZ[x][z]);
        }
    }
}

static void DrawWaterSurface(WATER_SURFACE_MNG *lpWaterMng)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    int i;
    int j;
    int Start;
    int End;
    unsigned int PrimNum;

    *lpCurDMA++ = DMA_CNT(7);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECT(7);

    *lpCurDMA++ = 6;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEST(1, 0, 0, 1, 0, 0, 1, 2);
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(MIRROR_FBP << 5, 4, PSMCT16, 8, 8, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0x60;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 2, 2, 1, 64);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = 0x3F80000080808080;
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    for (i = 0; i < WATER_GRID_NUM - 1; i++) {
        Start = -1;
        End = WATER_GRID_NUM;

        for (j = 0; j < WATER_GRID_NUM; j++) {
            if (Start == -1 && !OuterFlag[j][i] && !OuterFlag[j][i + 1]) {
                Start = j;
            }
            if (Start != -1 && End == WATER_GRID_NUM && (OuterFlag[j][i] || OuterFlag[j][i + 1])) {
                End = j;
            }
        }
        if (Start == -1) {
            continue;
        }
        PrimNum = End - Start;

        *lpCurDMA++ = DMA_CNT(PrimNum * 2 * 3 + 1);
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECT(PrimNum * 2 * 3 + 1);

        *lpCurDMA++ = PrimNum * 2;
        *lpCurDMA++ = GIF_PRIM(3, 0x5C);
        *lpCurDMA++ = 0x412;
        *lpCurDMA++ = 0;

        for (; Start < End; Start++) {
            *((u_long128 *)lpCurDMA)++ = *(u_long128 *)ScreenST[Start][i];
            *((u_long128 *)lpCurDMA)++ = *(u_long128 *)ScreenRGBA[Start][i];
            *((u_long128 *)lpCurDMA)++ = *(u_long128 *)ScreenXYZ[Start][i];
            *((u_long128 *)lpCurDMA)++ = *(u_long128 *)ScreenST[Start][i + 1];
            *((u_long128 *)lpCurDMA)++ = *(u_long128 *)ScreenRGBA[Start][i + 1];
            *((u_long128 *)lpCurDMA)++ = *(u_long128 *)ScreenXYZ[Start][i + 1];
        }
    }

    lpMdlPacketMem = lpCurDMA;
}

static void MakeMirrorTexture(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    DRAWENV *lpDrawEnv =
        (lpDrawMng->dbBufID == 0) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;

    *lpCurDMA++ = DMA_CNT(6);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(6);

    *lpCurDMA++ = GIF_EOP(5);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_FRAME(MIRROR_FBP, 4, PSMCT16, 0xFF000000);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYOFFSET((2048 - 128) << 4, (2048 - 112) << 4);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_SCISSOR(0, 255, 0, 223);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(MIRROR_ZBP, PSMZ16, 0);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    *lpCurDMA++ = DMA_CNT(5);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(5);

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_PRIM(1, 6);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = 0x3F80000000000000;
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(1);
    *lpCurDMA++ = 4;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 128 - 1) << 4, (2048 - 112 - 1) << 4, 0);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 128) << 4, (2048 + 112) << 4, 0);

    lpMdlPacketMem = lpCurDMA;

    lpDrawMng->WaterLevel = WaterSurfaceMng[0].lpWaterInfo->Pos[1];
    DrawReverseByOT();

    lpCurDMA = lpMdlPacketMem;

    *lpCurDMA++ = DMA_CNT(6);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(6);

    *lpCurDMA++ = GIF_EOP(5);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->frame1;
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->xyoffset1;
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->scissor1;
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->zbuf1;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    lpMdlPacketMem = lpCurDMA;
}

void SetObjectParamMirror(MDL_DATA *lpMdlData)
{
    VMDHEAD *lpVmdHead = lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj = lpVmdHead->lpObject;
    int i;

    lpVmdHead->lpHeadParam->Mirror = 1;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        lpVmdObj->lpObjParam->Mirror = 1;
    }
}
