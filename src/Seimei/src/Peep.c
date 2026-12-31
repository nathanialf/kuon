#include "Peep.h"
#include "Anim.h"
#include "Camera.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Ene.h"
#include "Event.h"
#include "Fade.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "Game.h"
#include "Main.h"
#include "Map.h"
#include "My.h"
#include "Packet.h"
#include "Pad.h"
#include "PointLight.h"
#include "Script.h"
#include "Tex.h"
#include "sce/math.h"

/* Defined under Sound/. */
void PlayBgmVagStm(int sceneNo, int id);
void StopVagStm(unsigned char track);

/* PeepCamera's Status. Derived names. */
#define PEEP_START 0
#define PEEP_FADEIN 1
#define PEEP_PLAY 2
#define PEEP_END 3
#define PEEP_MANUAL_FADE 10
#define PEEP_MANUAL 11

/* TargetObj: none. */
#define PEEP_NONE 255 /* derived name */

/* The tangents of 4 and 8 degrees off the center of the view: seen, and in sight. Derived names. */
#define TAN_4 0.06992681f
#define TAN_8 0.14054083f

#define XYZ(x, y)                                                                                  \
    ((unsigned long)((x) | ((y) << 16)) | ((unsigned long)0xffffffff << 32)) /* derived name */

typedef struct {
    unsigned char CamIndex;
    unsigned char TargetObj[3];
    float MinAngX;
    float MaxAngX;
    float MinAngY;
    float MaxAngY;
    int (*InitEventFunc)(void);
    int (*CtrlEventFunc)(void);
    int (*QuitEventFunc)(void);
} PEEP_CAMERA_INFO; /* derived name */

typedef struct {
    PEEP_CAMERA_INFO *lpInfo;
    CAM_PATH *lpCamPath;
    unsigned char Status;
    unsigned char CamIndex;
    unsigned char CamLock;
    unsigned char Look;
    unsigned char Visible;
    unsigned char Mask;
    unsigned char CancelOff;
    unsigned char unused;
} PEEP_CAMERA; /* derived name */

typedef struct {
    unsigned short key;
    unsigned short nframe;
    unsigned short key_no;
    unsigned short unused1;
    unsigned int unused2[2];
    float local_pos[4];
    float pos_intan[4];
    float pos_outtan[4];
} CAM_POS_DATA; /* derived name */

static int ControlPeepCamera(void);
static int InitOlderSister(void);
static int CtrlOlderSister(void);
static int QuitOlderSister(void);
static int InitPeep23_3(void);
static int QuitPeep23_3(void);
static int InitPeep84_17(void);
static int CtrlPeep84_17(void);
static int InitPeep71_11(void);
static int QuitPeep71_11(void);
static void DrawPeepManual(void);

static PEEP_CAMERA_INFO PeepCameraInfo[] = {
    {25,
     {35, PEEP_NONE, PEEP_NONE},
     DEG2RAD(-15.0f),
     DEG2RAD(5.0f),
     DEG2RAD(-185.0f),
     DEG2RAD(-125.0f),
     InitOlderSister,
     CtrlOlderSister,
     QuitOlderSister},
    {3,
     {PEEP_NONE, PEEP_NONE, PEEP_NONE},
     DEG2RAD(-20.0f),
     DEG2RAD(10.0f),
     DEG2RAD(-220.0f),
     DEG2RAD(-140.0f),
     InitPeep23_3,
     NULL,
     QuitPeep23_3},
    {17,
     {PEEP_NONE, PEEP_NONE, PEEP_NONE},
     DEG2RAD(-30.0f),
     DEG2RAD(30.0f),
     DEG2RAD(-70.0f),
     DEG2RAD(-15.0f),
     InitPeep84_17,
     CtrlPeep84_17,
     NULL},
    {18,
     {PEEP_NONE, PEEP_NONE, PEEP_NONE},
     DEG2RAD(-30.0f),
     DEG2RAD(30.0f),
     DEG2RAD(-70.0f),
     DEG2RAD(-15.0f),
     NULL,
     NULL,
     NULL},
    {11,
     {PEEP_NONE, PEEP_NONE, PEEP_NONE},
     DEG2RAD(-3.0f),
     DEG2RAD(33.0f),
     DEG2RAD(-213.0f),
     DEG2RAD(-33.0f),
     InitPeep71_11,
     NULL,
     QuitPeep71_11},
    {13,
     {PEEP_NONE, PEEP_NONE, PEEP_NONE},
     DEG2RAD(-24.7f),
     DEG2RAD(-4.7f),
     DEG2RAD(-98.4f),
     DEG2RAD(-84.4f),
     NULL,
     NULL,
     NULL},
};
static PEEP_CAMERA PeepCamera;

void SetPeepCamera(int PeepNo)
{
    CAM_INFO *lpCamInfo = GetCamInfo();

    if (GetCamCtrlMode() == 0) {
        if (PeepNo < sizeof(PeepCameraInfo) / sizeof(PEEP_CAMERA_INFO)) {
            SetCamCtrlMode(2);
            PeepCamera.lpInfo = &PeepCameraInfo[PeepNo];
            PeepCamera.CamIndex = lpCamInfo->nowIndex;
            PeepCamera.CamLock = PeepNo == 2;
            PeepCamera.Mask = PeepNo != 1;
            PeepCamera.CancelOff = PeepNo == 5;

            PeepCamera.Status = PEEP_START;
            SetFadeMng(1, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);

            SetMyControlOn();
            SetMyDizzy(0);
        }
    }
}

int StopPeepCamera(void)
{
    if (PeepCamera.Status == PEEP_PLAY) {
        SetFadeMng(1, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
        PeepCamera.Status = PEEP_END;
        return 1;
    }
    return 0;
}

int CheckPeepManual(void)
{
    if (PeepCamera.Status == PEEP_START || PeepCamera.Status == PEEP_MANUAL_FADE ||
        PeepCamera.Status == PEEP_MANUAL) {
        return 1;
    }
    return 0;
}

void UpdatePeepCamera(void)
{
    PeepCamera.Look = PEEP_NONE;
    PeepCamera.Visible = PEEP_NONE;

    if (GameSt.Pause) {
        return;
    }

    switch (PeepCamera.Status) {
    case PEEP_START:
        if (CheckFadeEnd()) {
            CAM_INFO *lpCamInfo = GetCamInfo();

            lpCamInfo->nowIndex = PeepCamera.lpInfo->CamIndex;

            PeepCamera.lpCamPath = GetCamPathData(lpCamInfo, lpCamInfo->nowIndex);
            SetCamAmbient(PeepCamera.lpCamPath);
            SetCamReverb(PeepCamera.lpCamPath);
            sceVu0CopyVector(lpDrawMng->camPos, PeepCamera.lpCamPath->position);
            sceVu0CopyVector(lpDrawMng->camAng, PeepCamera.lpCamPath->angle);
            lpDrawMng->fov = PeepCamera.lpCamPath->fov;
            DrawSetViewRange();

            FECard_Enable_Draw(0);
            SetFadeMng(0, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
            if (PeepCamera.Mask) {
                GameSt.PeepMask = 1;
                if (CheckEventFlag(120)) {
                    PeepCamera.Status++;
                } else {
                    PeepCamera.Status = PEEP_MANUAL_FADE;
                }
            } else {
                PeepCamera.Status++;
            }

            if (PeepCamera.lpInfo->InitEventFunc != NULL) {
                PeepCamera.lpInfo->InitEventFunc();
            }
        }
        break;
    case PEEP_FADEIN:
        if (CheckFadeEnd()) {
            PeepCamera.Status++;
        }
        break;
    case PEEP_PLAY:
        if (ControlPeepCamera()) {
            SetFadeMng(1, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
            PeepCamera.Status++;
        } else {
            if (PeepCamera.lpInfo->CtrlEventFunc != NULL) {
                if (PeepCamera.lpInfo->CtrlEventFunc()) {
                    SetFadeMng(1, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
                    PeepCamera.Status++;
                }
            }
        }
        break;
    case PEEP_END:
        if (CheckFadeEnd()) {
            CAM_INFO *lpCamInfo = GetCamInfo();

            DrawSetViewRange();

            lpCamInfo->nowIndex = PeepCamera.CamIndex;
            PeepCamera.lpCamPath = GetCamPathData(lpCamInfo, lpCamInfo->nowIndex);
            SetCamAmbient(PeepCamera.lpCamPath);
            SetCamReverb(PeepCamera.lpCamPath);

            FECard_Enable_Draw(1);
            SetFadeMng(0, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
            SetCamCtrlMode(0);
            SetMyDizzy(1);
            GameSt.PeepMask = 0;

            if (PeepCamera.lpInfo->QuitEventFunc != NULL) {
                PeepCamera.lpInfo->QuitEventFunc();
            }
        }
        break;
    case PEEP_MANUAL_FADE:
        if (CheckFadeEnd()) {
            PeepCamera.Status++;
        }
        break;
    case PEEP_MANUAL:
        if (lpPadData[GameSt.padport]->edge.bit.Rright) {
            PeepCamera.Status = PEEP_PLAY;
            SetEventFlag(120);
        }
        break;
    }
}

static int ControlPeepCamera(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    float Speed;
    int i;
    float NearTan = TAN_8;
    float NearAng[2]; /* derived name */
    float Stick[2];   /* derived name */

    if (PeepCamera.CamLock) {
        return 0;
    }

    if (lpPad->edge.bit.Rright || lpPad->edge.bit.Rdown) {
        if (!PeepCamera.CancelOff) {
            return 1;
        }
    }

    for (i = 0; i < 3; i++) {
        if (PeepCamera.lpInfo->TargetObj[i] != PEEP_NONE) {
            struct _mdlmng *lpObject =
                &MdlMng[GetMdlMngIndexByCtrlId(1, PeepCamera.lpInfo->TargetObj[i]) + MDLMNG_OBJ];
            float Vec[4];
            float Ang[2]; /* derived name */
            float x;
            float y;
            float l;

            if (lpObject->bUse) {
                if (!lpObject->bErase) {
                    sceVu0SubVector(Vec, lpObject->Pos, lpDrawMng->camPos);
                    Vec[1] -= 0.5f * lpObject->HitHigh;
                    Ang[0] = atan2f(-Vec[1], sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]));
                    Ang[1] = atan2f(Vec[0], Vec[2]);

                    x = tanf(Ang[0] - lpDrawMng->camAng[0]);
                    y = tanf(Ang[1] - lpDrawMng->camAng[1]);
                    l = x * x + y * y;
                    if (l < TAN_4) {
                        PeepCamera.Look = PeepCamera.lpInfo->TargetObj[i];
                    }
                    if (l < TAN_8) {
                        PeepCamera.Visible = PeepCamera.lpInfo->TargetObj[i];

                        if (l < NearTan) {
                            NearTan = l;
                            NearAng[0] = Ang[0];
                            NearAng[1] = Ang[1];
                        }
                    }
                }
            }
        }
    }

    /* The view narrows while a thing is looked at. */
    if (PeepCamera.Look == PEEP_NONE) {
        if (lpDrawMng->fov >= PeepCamera.lpCamPath->fov - DEG2RAD(1.0f)) {
            lpDrawMng->fov = PeepCamera.lpCamPath->fov;
        } else {
            lpDrawMng->fov += DEG2RAD(1.0f);
        }
    } else {
        if (lpDrawMng->fov <= DEG2RAD(26.0f)) {
            lpDrawMng->fov = DEG2RAD(25.0f);
        } else {
            lpDrawMng->fov -= DEG2RAD(1.0f);
        }
    }
    DrawSetViewRange();

    Stick[1] = (128 - lpPad->l3v) / 128.0f;
    Stick[0] = (lpPad->l3h - 128) / 128.0f;

    if (Stick[1] < -0.2f) {
        Speed = PeepCamera.lpInfo->MinAngX - lpDrawMng->camAng[0];
        lpDrawMng->camAng[0] -= Stick[1] * (0.02f * NORMALIZE_ANGLE(Speed));
    } else if (Stick[1] > 0.2f) {
        Speed = PeepCamera.lpInfo->MaxAngX - lpDrawMng->camAng[0];
        lpDrawMng->camAng[0] += Stick[1] * (0.02f * NORMALIZE_ANGLE(Speed));
    } else if (NearTan < TAN_8) {
        /* The stick is at rest: the view is drawn to what is nearest. */
        Speed = NearAng[0] - lpDrawMng->camAng[0];
        lpDrawMng->camAng[0] += 0.02f * NORMALIZE_ANGLE(Speed);
    }

    if (Stick[0] < -0.2f) {
        Speed = PeepCamera.lpInfo->MinAngY - lpDrawMng->camAng[1];
        lpDrawMng->camAng[1] -= Stick[0] * (0.02f * NORMALIZE_ANGLE(Speed));
    } else if (Stick[0] > 0.2f) {
        Speed = PeepCamera.lpInfo->MaxAngY - lpDrawMng->camAng[1];
        lpDrawMng->camAng[1] += Stick[0] * (0.02f * NORMALIZE_ANGLE(Speed));
    } else if (NearTan < TAN_8) {
        /* The stick is at rest: the view is drawn to what is nearest. */
        Speed = NearAng[1] - lpDrawMng->camAng[1];
        lpDrawMng->camAng[1] += 0.02f * NORMALIZE_ANGLE(Speed);
    }

    return 0;
}

static int InitOlderSister(void)
{
    struct _mdlmng *lpSister = &MdlMng[GetMdlMngIndexByCtrlId(1, 35) + MDLMNG_OBJ];

    switch (CheckEventFlag8(120) & 0xf0) {
    case 0x00:
    case 0x30:
    case 0x20:
        lpSister->bErase = 1;
        lpSister->State[1] = 0;
        break;
    case 0x10:
        ChangeAnimParam(lpSister, 0, 0.0f);
        lpSister->bErase = 0;
        lpSister->State[1] = 1;
        lpSister->State[2] = 0;
        break;
    }

    return 0;
}

static int CtrlOlderSister(void)
{
    struct _mdlmng *lpSister = &MdlMng[GetMdlMngIndexByCtrlId(1, 35) + MDLMNG_OBJ];

    switch (lpSister->State[1]) {
    case 1:
        if (PeepCamera.Look == 35) {
            lpSister->State[2]++;
        } else {
            lpSister->State[2] = 0;
        }
        if (lpSister->State[2] > 60) {
            ChangeAnimParam(lpSister, 1, 0.0f);
            lpSister->State[1] = 2;
            SetEventFlag8(120, (CheckEventFlag8(120) & 0xf) + 0x20);

            StopVagStm(0);
            PlayBgmVagStm(3, 51);
        }
        break;
    case 2:
        if (CheckAnimEndFrame(lpSister->lpAnimCtrl)) {
            if (PeepCamera.Visible != 35) {
                lpSister->bErase = 1;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        if (CheckAnimEndFrame(lpSister->lpAnimCtrl)) {
            SetEventFlag8(120, (CheckEventFlag8(120) & 0xf) + 0x30);
            return 1;
        }
        break;
    }

    return 0;
}

static int QuitOlderSister(void)
{
    struct _mdlmng *lpSister = &MdlMng[GetMdlMngIndexByCtrlId(1, 35) + MDLMNG_OBJ];

    lpSister->bErase = 1;

    if (lpSister->State[1] == 2) {
        StopVagStm(0);
    }

    if ((CheckEventFlag8(120) & 0xf0) == 0x30) {
        SetEventFlag(121);
        SetEventFlag8(120, CheckEventFlag8(120) & 0xf);
    }

    return 0;
}

static int InitPeep23_3(void)
{
    struct _mdlmng *lpWindow = &MdlMng[GetMdlMngIndexByCtrlId(1, 1) + MDLMNG_OBJ];

    lpWindow->bErase = 1;
    SetPointLightOn(1, (float[4]){0.3f, 0.3f, 0.3f, 1.0f}, 3.0f);
    UpdatePointLightPos(1, (float[4]){-112.5f, -7.2f, -19.1f, 1.0f});

    return 0;
}

static int QuitPeep23_3(void)
{
    struct _mdlmng *lpWindow = &MdlMng[GetMdlMngIndexByCtrlId(1, 1) + MDLMNG_OBJ];

    lpWindow->bErase = 0;
    SetPointLightOff(1);

    return 0;
}

static int InitPeep84_17(void)
{
    struct _mdlmng *lpUtuki = &MdlMng[GetMdlMngIndexByCtrlId(1, 4) + MDLMNG_OBJ];
    CAM_INFO *lpCamInfo = GetCamInfo();
    CAM_PATH *lpCamPath = GetCamPathData(lpCamInfo, lpCamInfo->nowIndex);
    CAM_POS_DATA *lpPosData = (CAM_POS_DATA *)lpCamPath->posData;
    int TotalFrame = 0;
    int i;

    lpUtuki->State[1] = 0;

    /* The path is played backward, from its last frame. */
    for (i = 0; i < lpCamPath->pos_key_num; i++) {
        TotalFrame += lpPosData->nframe;
        lpPosData++;
    }
    lpCamInfo->frame = TotalFrame;
    UpdateCamAnim(lpCamInfo, NULL);

    return 0;
}

static int CtrlPeep84_17(void)
{
    struct _mdlmng *lpUtuki = &MdlMng[GetMdlMngIndexByCtrlId(1, 4) + MDLMNG_OBJ];
    CAM_INFO *lpCamInfo = GetCamInfo();

    if (lpUtuki->State[1] == 0) {
        ChangeAnimParam(lpUtuki, 10, 0.0f);
        lpUtuki->State[1] = 1;
    }

    UpdateCamAnim(lpCamInfo, NULL);
    lpCamInfo->frame -= 1.0f;
    if (lpCamInfo->frame <= 0.0f) {
        SetEventFlag(440);
        return 1;
    }

    return 0;
}

static int InitPeep71_11(void)
{
    struct _mdlmng *lpObject = &MdlMng[GetMdlMngIndexByCtrlId(1, 1) + MDLMNG_OBJ];

    lpObject->bErase = 1;
    MdlMng[MDLMNG_MY].bErase = 1;
    SetEventFlag(261);

    return 0;
}

static int QuitPeep71_11(void)
{
    struct _mdlmng *lpObject = &MdlMng[GetMdlMngIndexByCtrlId(1, 1) + MDLMNG_OBJ];

    lpObject->bErase = 0;
    MdlMng[MDLMNG_MY].bErase = 0;
    ResetEventFlag(261);

    return 0;
}

/* Whether the page on how to look around is shown. */
static int CheckDrawManual(void) /* derived name */
{
    if (GetCamCtrlMode() == 2 &&
        (PeepCamera.Status == PEEP_MANUAL_FADE || PeepCamera.Status == PEEP_MANUAL)) {
        return 1;
    }
    return 0;
}

void DrawPeepHole(void)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    TEX_MNG *lpTexMng;

    if (!GameSt.PeepMask) {
        return;
    }

    lpTexMng = GetTexMngByName(NULL, "nozoki.tm2");
    if (lpTexMng == NULL) {
        return;
    }
    lpPacket = MakeTexPacket(lpPacket, lpTexMng);

    *lpPacket++ = DMA_CNT(10);
    *lpPacket++ = 0;

    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(10);

    *lpPacket++ = 6;
    *lpPacket++ = GIF_PRIM(1, 0x56);
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEST_1;
    *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 128);
    *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
    *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex0;
    *((unsigned long *)lpPacket)++ = GS_TEX0_1;
    *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex1;
    *((unsigned long *)lpPacket)++ = GS_TEX1_1;
    *((unsigned long *)lpPacket)++ = 0x80808080 | ((unsigned long)0x3f800000 << 32);
    *((unsigned long *)lpPacket)++ = GS_RGBAQ;

    *lpPacket++ = 2;
    *lpPacket++ = GIF_REGLIST(2);
    *lpPacket++ = 0x42;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = XYZ((2048 - 256) * 16, (2048 - 224) * 16);
    *((unsigned long *)lpPacket)++ = 0x3f800000 | ((unsigned long)0x3f800000 << 32);
    *((unsigned long *)lpPacket)++ = XYZ((2048 + 256) * 16, (2048 + 224) * 16);

    lpMdlPacketMem = lpPacket;

    if (CheckDrawManual()) {
        DrawPeepManual();
    }
}

static void DrawPeepManual(void)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    TEX_MNG *lpTexMng;

    lpTexMng = GetTexMngByName(NULL, "manual.tm2");
    if (lpTexMng != NULL) {
        lpPacket = MakeTexPacket(lpPacket, lpTexMng);

        *lpPacket++ = DMA_CNT(10);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(10);

        *lpPacket++ = 6;
        *lpPacket++ = GIF_PRIM(1, 0x56);
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;
        *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 128);
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex0;
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex1;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;
        *((unsigned long *)lpPacket)++ = 0x80808080 | ((unsigned long)0x3f800000 << 32);
        *((unsigned long *)lpPacket)++ = GS_RGBAQ;

        *lpPacket++ = 2;
        *lpPacket++ = GIF_REGLIST(2);
        *lpPacket++ = 0x42;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = XYZ((2048 - 256) * 16, (2048 - 224) * 16);
        *((unsigned long *)lpPacket)++ = 0x3f800000 | ((unsigned long)0x3f800000 << 32);
        *((unsigned long *)lpPacket)++ = XYZ((2048 + 256) * 16, (2048 + 224) * 16);

        lpMdlPacketMem = lpPacket;
    }
}
