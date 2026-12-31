#include "Camera.h"
#include "Anim.h"
#include "Drama.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Ene.h"
#include "Fade.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Memory.h"
#include "MemoryCard.h"
#include "Mirror.h"
#include "Model.h"
#include "Peep.h"
#include "Scene.h"
#include "Sound/SndReverb.h"
#include "Sound/SndSq.h"
#include "fslib/lib/fslibhit.h"
#include "sfx/SfxCommon.h"
#include "sce/libvu0.h"

#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* What moves the game's camera, SetCamCtrlMode's argument. */
#define CAM_CTRL_PATH 0  /* derived name */
#define CAM_CTRL_EVENT 1 /* derived name */
#define CAM_CTRL_PEEP 2  /* derived name */
#define CAM_CTRL_FREE 3  /* derived name */

/* CAM_REVERB.type, in the order of the sound library's reverb modes. */
#define CAM_REVERB_OFF 0     /* derived name */
#define CAM_REVERB_ROOM 1    /* derived name */
#define CAM_REVERB_STUDIOA 2 /* derived name */
#define CAM_REVERB_STUDIOB 3 /* derived name */
#define CAM_REVERB_STUDIOC 4 /* derived name */
#define CAM_REVERB_HALL 5    /* derived name */
#define CAM_REVERB_SPACE 6   /* derived name */
#define CAM_REVERB_ECHO 7    /* derived name */
#define CAM_REVERB_DELAY 8   /* derived name */
#define CAM_REVERB_PIPE 9    /* derived name */

typedef struct {
    float holy;       /* 0 */
    float vert;       /* 4 */
    float max_timer;  /* 8 */
    float curr_timer; /* 12 */
    int type;         /* 16 */
} CAM_VIB_ACT;        /* derived name */

/* The link removed this one: name and type are the debug information's (docs/FINISHING.md, F19). */
static float s_aVibrationActDat[2];

/* The seconds of a frame. */
#define FRAME_SEC 0.0166666f /* derived name */

/* Adds the file's address to an offset of it; 0 stays 0. */
#define REMAP_OFFSET(lpTop, offset) /* derived name */                                             \
    if (offset)                                                                                    \
    (offset) = (unsigned int)((char *)(lpTop) + (offset))

static void UpdateTargetCam(CAM_INFO *lpCamInfo, int index, struct _mdlmng *lpTarget);
static float GetCamFrame(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget, int CamIndex);
static int CheckHitCamWall(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget, int index);
static void UpdateCamVib(void);
static void UpdateCameraPlane(void);
static void UpdateCamIndex(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget);
static void UpdatePathCam(void);
static int GetCamCharPos(CAM_INFO *lpCamInfo, int index, float *Pos);
static int GetCamCharAng(CAM_INFO *lpCamInfo, int index, float *Ang);
static float GetLineRate(float *PosA, float *PosB, float *Pos);

static CAM_INFO GameCamInfo;
static CAM_INFO DramaCamInfo[64];
static CAM_VIB s_vibration;
static CAM_VIB_ACT s_vibration_act;

static unsigned int CamCtrlMode = 0;
static int CamId4FreeTarget = 0;

sceVu0FVECTOR *GetCameraPos(void)
{
    return &lpDrawMng->camPosB;
}

sceVu0FVECTOR *GetCameraAng(void)
{
    return &lpDrawMng->camAngB;
}

void InitCamera(void)
{
    struct _mdlmng *lpMy = &MdlMng[160];
    sceVu0FVECTOR CharPos, CharAng;
    CAM_INFO *lpCamInfo = &GameCamInfo;
    SAVE_DATA *lpSaveData;

    CamCtrlMode = CAM_CTRL_PATH;

    if (GameSt.GameMode == 4) {
        memset(&GameCamInfo, 0, sizeof(CAM_INFO));
        SetCameraPos((sceVu0FVECTOR){0.0f, -0.5f, -5.0f, 1.0f});
        SetCameraAng((sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});
    } else {
        SetEraseMapData(lpCamInfo);

        lpCamInfo->nowIndex = GetCamIdAfterLoad();

        if (GameSt.LoadStart) {
            lpSaveData = GetSaveData();
            lpMy->Pos[0] = lpSaveData->PlayerInfo.Position[0];
            lpMy->Pos[1] = lpSaveData->PlayerInfo.Position[1];
            lpMy->Pos[2] = lpSaveData->PlayerInfo.Position[2];
            lpMy->Pos[3] = 1.0f;
            lpMy->Ang[1] = lpSaveData->PlayerInfo.Angle;

            sceVu0CopyVector(lpMy->PosB, lpMy->Pos);
            sceVu0CopyVector(lpMy->AngB, lpMy->Ang);

            GameSt.LoadStart = 0;
        } else {
            /* The first camera from this one on that places the character. */
            while (1) {
                if (GetCamCharPos(lpCamInfo, lpCamInfo->nowIndex, CharPos)) {
                    CharPos[3] = 1.0f;
                    sceVu0CopyVector(lpMy->Pos, CharPos);
                    sceVu0CopyVector(lpMy->PosB, lpMy->Pos);
                    if (GetCamCharAng(lpCamInfo, lpCamInfo->nowIndex, CharAng)) {
                        lpMy->Ang[1] = NORMALIZE_ANGLE(CharAng[1]);
                    }
                    break;
                }
                lpCamInfo->nowIndex++;
            }
        }

        InitSceneLoadFlag();
        SetCamEnv(lpCamInfo, lpCamInfo->nowIndex);
        UpdateCamera();

        if (!lpCamInfo->lpCamData)
            GameSt.ControlMode = 1;
    }

    memset(&s_vibration, 0, sizeof(CAM_VIB));
}

void RemapCamData(void *lpBuf)
{
    int i;
    CAM_HEAD *lpCamHead = lpBuf;
    CAM_PATH *lpCamPath;
    CAM_DMY_PATH *lpDmyPath;
    CAM_WALL *lpWallData;

    if (!lpCamHead)
        return;

    REMAP_OFFSET(lpBuf, lpCamHead->camPath);
    REMAP_OFFSET(lpBuf, lpCamHead->dmyPath);
    REMAP_OFFSET(lpBuf, lpCamHead->wallData);

    lpCamPath = (CAM_PATH *)lpCamHead->camPath;
    for (i = 0; i < lpCamHead->cam_num; i++, lpCamPath++) {
        REMAP_OFFSET(lpBuf, lpCamPath->posData);
        REMAP_OFFSET(lpBuf, lpCamPath->angData);
        REMAP_OFFSET(lpBuf, lpCamPath->fovData);
        REMAP_OFFSET(lpBuf, lpCamPath->wallData);
        REMAP_OFFSET(lpBuf, lpCamPath->mapInfo);
        REMAP_OFFSET(lpBuf, lpCamPath->charData);
        REMAP_OFFSET(lpBuf, lpCamPath->ambData);
        REMAP_OFFSET(lpBuf, lpCamPath->reverbData);
    }

    if (!lpCamHead->drama_flag) {
        lpDmyPath = (CAM_DMY_PATH *)lpCamHead->dmyPath;
        for (i = 0; i < lpCamHead->cam_num; i++, lpDmyPath++) {
            REMAP_OFFSET(lpBuf, lpDmyPath->posData);
        }
    }

    lpWallData = (CAM_WALL *)lpCamHead->wallData;
    for (i = 0; i < lpCamHead->wall_num; i++, lpWallData++) {
        REMAP_OFFSET(lpBuf, lpWallData->primData);
        REMAP_OFFSET(lpBuf, lpWallData->vertData);
    }
}

void SetCameraPos(float *pos)
{
    lpDrawMng->camPos[0] = pos[0];
    lpDrawMng->camPos[1] = pos[1];
    lpDrawMng->camPos[2] = pos[2];
    lpDrawMng->camPos[3] = 1.0f;
}

void SetCameraAng(float *ang)
{
    lpDrawMng->camAng[0] = ang[0];
    lpDrawMng->camAng[1] = ang[1];
    lpDrawMng->camAng[2] = ang[2];
    lpDrawMng->camAng[3] = 1.0f;
}

void SetCameraFov(float fov)
{
    lpDrawMng->fov = fov;
    DrawSetViewRange();
}

void UpdateCamera(void)
{
    UpdateCameraPlane();

    if (!GameCamInfo.noneUpdate) {
        switch (CamCtrlMode) {
        case CAM_CTRL_PATH:
            UpdatePathCam();
            break;
        case CAM_CTRL_EVENT:
            UpdateCamIndex(&GameCamInfo, &MdlMng[160]);
            break;
        case CAM_CTRL_FREE:
            UpdateTargetCam(&GameCamInfo, CamId4FreeTarget, &MdlMng[160]);
            UpdateCamIndex(&GameCamInfo, &MdlMng[160]);
            break;
        case CAM_CTRL_PEEP:
            UpdatePeepCamera();
            break;
        }

        UpdateCamVib();
    }
}

/* The plane of the camera: CheckBackOfCamera.  Never emitted: expanded in UpdateCamera.  Derived
   name. */
static void UpdateCameraPlane(void)
{
    sceVu0FVECTOR Vec = {0.0f, 0.0f, -1.0f, 0.0f};
    sceVu0FMATRIX Mat;

    sceVu0UnitMatrix(Mat);
    sceVu0RotMatrixZ(Mat, Mat, lpDrawMng->camAng[2]);
    sceVu0RotMatrixX(Mat, Mat, lpDrawMng->camAng[0]);
    sceVu0RotMatrixY(Mat, Mat, lpDrawMng->camAng[1]);
    sceVu0ApplyMatrix(Vec, Mat, Vec);

    lpDrawMng->PlaneParam[0] = Vec[0];
    lpDrawMng->PlaneParam[1] = Vec[1];
    lpDrawMng->PlaneParam[2] = Vec[2];
    lpDrawMng->PlaneParam[3] = -(lpDrawMng->PlaneParam[0] * lpDrawMng->camPos[0] +
                                 lpDrawMng->PlaneParam[1] * lpDrawMng->camPos[1] +
                                 lpDrawMng->PlaneParam[2] * lpDrawMng->camPos[2]);
}

unsigned int CheckBackOfCamera(float *Pos)
{
    if (lpDrawMng->PlaneParam[0] * Pos[0] + lpDrawMng->PlaneParam[1] * Pos[1] +
            lpDrawMng->PlaneParam[2] * Pos[2] + lpDrawMng->PlaneParam[3] >
        0.0f)
        return 1;
    return 0;
}

unsigned int CheckPosOutOfSight(float *Pos)
{
    float Ang = Math_GetAngleDist(
        Math_VectorToAngle(Pos[0] - lpDrawMng->camPos[0], Pos[2] - lpDrawMng->camPos[2]),
        lpDrawMng->camAng[1]);

    if (ABS(Ang) > DEG2RAD(45.0f)) {
        return 1;
    }
    return 0;
}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. The debug
 * information of the file has an array of eight vectors that no function left in it declares, and
 * 256 lines are free here. That the eight are the corners of a box, tested as CheckPosOutOfSight
 * tests a point, is inference.
 */
unsigned int CheckBoxOutOfSight(float *Min, float *Max) /* derived name */
{
    sceVu0FVECTOR Vert[8];
    int i;

    for (i = 0; i < 8; i++) {
        Vert[i][0] = (i & 1) ? Max[0] : Min[0];
        Vert[i][1] = (i & 2) ? Max[1] : Min[1];
        Vert[i][2] = (i & 4) ? Max[2] : Min[2];
        Vert[i][3] = 1.0f;
        if (!CheckPosOutOfSight(Vert[i]))
            return 0;
    }
    return 1;
}

/* Never emitted: expanded in UpdateCamera.  Derived name. */
static void UpdateCamIndex(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget)
{
    int index = CheckHitCamWall(lpCamInfo, lpTarget, lpCamInfo->nowIndex);

    if (index >= 0) {
        lpCamInfo->nowIndex = index;
        lpCamInfo->LockDirFlag = 1;
        SetCamEnv(lpCamInfo, lpCamInfo->nowIndex);
    }
}

/* Never emitted: expanded in UpdateCamera.  Derived name. */
static void UpdatePathCam(void)
{
    struct _mdlmng *lpTarget = &MdlMng[160];
    CAM_INFO *lpCamInfo = &GameCamInfo;

    if (lpCamInfo->lpCamData) {
        UpdateCamIndex(lpCamInfo, lpTarget);
        lpCamInfo->frame = GetCamFrame(lpCamInfo, lpTarget, lpCamInfo->nowIndex);
        UpdateCamAnim(lpCamInfo, lpTarget);
    }
}

/* Never emitted: expanded in InitCamera.  Derived name. */
static int GetCamCharPos(CAM_INFO *lpCamInfo, int index, float *Pos)
{
    CAM_PATH *lpCamPath = GetCamPathData(lpCamInfo, index);

    if (lpCamPath->charData) {
        sceVu0CopyVector(Pos, (float *)lpCamPath->charData);
        return 1;
    }
    return 0;
}

/* Never emitted: expanded in InitCamera.  Derived name. */
static int GetCamCharAng(CAM_INFO *lpCamInfo, int index, float *Ang)
{
    CAM_PATH *lpCamPath = GetCamPathData(lpCamInfo, index);

    float *lpCharData = (float *)lpCamPath->charData;

    if (!lpCamPath->bUseAng) {
        return 0;
    }
    sceVu0CopyVector(Ang, lpCharData + 4);
    return 1;
}

/* Whether the camera of now shows a map part. */
unsigned int CheckDrawMapByCamParam(int MapNo)
{
    CAM_INFO *lpCamInfo = GetCamInfo();

    switch (CamCtrlMode) {
    case CAM_CTRL_FREE:
        if (lpCamInfo->eraseMap[CamId4FreeTarget][MapNo])
            return 0;
        break;
    default:
        if (lpCamInfo->eraseMap[lpCamInfo->nowIndex][MapNo])
            return 0;
        break;
    }
    return 1;
}

void SetEraseMapData(CAM_INFO *lpCamInfo)
{
    CAM_HEAD *lpCamHead;
    CAM_PATH *lpCamPath;
    int i, j;

    if (!lpCamInfo->lpCamData)
        return;

    lpCamHead = (CAM_HEAD *)lpCamInfo->lpCamData;
    lpCamPath = (CAM_PATH *)lpCamHead->camPath;
    for (i = 0; i < lpCamHead->cam_num; i++, lpCamPath++) {
        for (j = 0; j < lpCamHead->map_parts_num; j++) {
            lpCamInfo->eraseMap[lpCamPath->cam_id][j] = ((unsigned char *)lpCamPath->mapInfo)[j];
        }
    }
}

CAM_PATH *GetCamPathData(CAM_INFO *lpCamInfo, int index)
{
    int i;
    CAM_HEAD *lpCamHead = (CAM_HEAD *)lpCamInfo->lpCamData;
    CAM_PATH *lpCamPath = (CAM_PATH *)lpCamHead->camPath;

    for (i = 0; i < lpCamHead->cam_num; i++, lpCamPath++) {
        if (lpCamPath->cam_id == index) {
            return lpCamPath;
        }
    }
    return NULL;
}

/* Never emitted: expanded in GetCamFrame.  Derived name. */
static CAM_DMY_PATH *GetCamDmyPathData(CAM_INFO *lpCamInfo, int index)
{
    int i;
    CAM_HEAD *lpCamHead = (CAM_HEAD *)lpCamInfo->lpCamData;
    CAM_DMY_PATH *lpDmyPath = (CAM_DMY_PATH *)lpCamHead->dmyPath;

    for (i = 0; i < lpCamHead->cam_num; i++, lpDmyPath++) {
        if (lpDmyPath->dummy_id == index) {
            return lpDmyPath;
        }
    }
    return NULL;
}

/* The camera a wall the target went through switches to, or -1; a wall to another scene loads it. */
static int CheckHitCamWall(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget, int index)
{
    int i, j, k;
    struct __fshit_polygon_st PolyInfo;
    struct __fshit_line_st LineInfo;
    struct __fshit_hit_line_st HitInfo __attribute__((aligned(16)));
    sceVu0FVECTOR moveDir;
    sceVu0FVECTOR PosA, PosB;
    CAM_PATH *lpCamPath;
    CAM_WALL *lpWall;
    unsigned int *lpPrim;
    unsigned int VerNum;
    struct _mdlmng *lpMy;

    if (lpTarget->Hp <= 0) {
        return -1;
    }

    sceVu0CopyVector(PosA, lpTarget->Pos);
    sceVu0CopyVector(PosB, lpTarget->PosB);
    PosA[1] -= 0.5f;
    PosB[1] -= 0.5f;

    sceVu0SubVector(moveDir, PosA, PosB);

    sceVu0CopyVector(LineInfo.P, PosB);
    sceVu0CopyVector(LineInfo.V, moveDir);

    lpCamPath = GetCamPathData(lpCamInfo, index);
    lpWall = (CAM_WALL *)lpCamPath->wallData;

    for (i = 0; i < lpCamPath->wall_num; i++, lpWall++) {
        lpPrim = (unsigned int *)lpWall->primData;
        lpPrim++;
        for (j = 0; j < lpWall->prim_num; j++) {
            VerNum = *lpPrim;
            for (k = 2; k < VerNum; k++) {
                sceVu0CopyVector(PolyInfo.P1, ((sceVu0FVECTOR *)lpWall->vertData)[lpPrim[k - 1]]);
                sceVu0CopyVector(PolyInfo.P2, ((sceVu0FVECTOR *)lpWall->vertData)[lpPrim[k]]);
                sceVu0CopyVector(PolyInfo.P3, ((sceVu0FVECTOR *)lpWall->vertData)[lpPrim[k + 1]]);
                sceVu0SubVector(PolyInfo.V12, PolyInfo.P2, PolyInfo.P1);
                sceVu0SubVector(PolyInfo.V13, PolyInfo.P3, PolyInfo.P1);
                if (fsHit_GetHitPolygonLine(&PolyInfo, &LineInfo, &HitInfo)) {
                    if (lpWall->scene_id == 0xffff) {
                        return lpWall->cam_id;
                    }
                    if (GameSt.sceneNo != lpWall->scene_id) {
                        lpMy = &MdlMng[160];
                        if (CheckNowFade(8)) {
                            SetSceneLoad(lpWall->scene_id, lpWall->cam_id);
                        } else if (!CheckNowFade(6) && lpMy->Hp > 0) {
                            SetFadeMng(6, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
                            SetFadeSceneLoad(lpWall->scene_id, lpWall->cam_id);
                        }
                    }
                    return -1;
                }
            }
            lpPrim += VerNum + 1;
        }
    }
    return -1;
}

/* An angle of view across from one down the 4:3 screen.  Never emitted: expanded in its callers.
   Derived name. */
static float ConvFov(float fov)
{
    return 2.0f * atanf(tanf(fov / 2.0f) / 0.75f);
}

void UpdateCamAnim(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget)
{
    CAM_PATH *lpCamPath = GetCamPathData(lpCamInfo, lpCamInfo->nowIndex);
    CAM_POS_KEY *lpPosData0, *lpPosData1;
    CAM_ANG_KEY *lpAngData0, *lpAngData1;
    CAM_FOV_KEY *lpFovData0;
    float fov;

    if (lpCamPath->pos_key_num) {
        lpPosData0 = (CAM_POS_KEY *)lpCamPath->posData;
        while (lpPosData0->key + lpPosData0->nframe < lpCamInfo->frame) {
            lpPosData0++;
        }
        lpPosData1 = lpPosData0 + 1;
        AnimCurve(lpDrawMng->camPos, lpPosData0->local_pos, lpPosData1->local_pos,
                  lpPosData0->pos_outtan, lpPosData1->pos_intan,
                  (lpCamInfo->frame - lpPosData0->key) / lpPosData0->nframe);
    } else {
        sceVu0CopyVector(lpDrawMng->camPos, lpCamPath->position);
    }

    if (lpCamPath->cam_type == 0) {
        if (lpCamPath->ang_key_num) {
            lpAngData0 = (CAM_ANG_KEY *)lpCamPath->angData;
            while (lpAngData0->key + lpAngData0->nframe < lpCamInfo->frame) {
                lpAngData0++;
            }
            lpAngData1 = lpAngData0 + 1;
            AnimCurve(lpDrawMng->camAng, lpAngData0->local_ang, lpAngData1->local_ang,
                      lpAngData0->ang_outtan, lpAngData1->ang_intan,
                      (lpCamInfo->frame - lpAngData0->key) / lpAngData0->nframe);
        } else {
            sceVu0CopyVector(lpDrawMng->camAng, lpCamPath->angle);
        }
    } else {
        UpdateTargetCam(lpCamInfo, lpCamInfo->nowIndex, lpTarget);
    }

    if (lpCamPath->fov_key_num) {
        lpFovData0 = (CAM_FOV_KEY *)lpCamPath->fovData;
        while (lpFovData0->key + lpFovData0->nframe < lpCamInfo->frame) {
            lpFovData0++;
        }
        fov = ConvFov(lpFovData0->fov_angle +
                      (lpCamInfo->frame - lpFovData0->key) / lpFovData0->nframe *
                          ((lpFovData0 + 1)->fov_angle - lpFovData0->fov_angle));
        if (lpDrawMng->fov != fov)
            SetCameraFov(fov);
    } else {
        fov = ConvFov(lpCamPath->fov);
        if (lpDrawMng->fov != fov) {
            SetCameraFov(fov);
        }
    }

    lpDrawMng->camAng[0] = NORMALIZE_ANGLE(lpDrawMng->camAng[0]);
    lpDrawMng->camAng[1] = NORMALIZE_ANGLE(lpDrawMng->camAng[1]);
    lpDrawMng->camAng[2] = NORMALIZE_ANGLE(lpDrawMng->camAng[2]);
}

/* Turns a fixed camera to the target, no further than its path allows. */
static void UpdateTargetCam(CAM_INFO *lpCamInfo, int index, struct _mdlmng *lpTarget)
{
    CAM_PATH *lpCamPath = GetCamPathData(lpCamInfo, index);
    float xx, yy, zz;
    sceVu0FVECTOR TargetPos;

    sceVu0CopyVector(TargetPos, lpTarget->Pos);
    TargetPos[1] -= 1.3f;

    xx = TargetPos[0] - lpDrawMng->camPos[0];
    yy = TargetPos[1] - lpDrawMng->camPos[1];
    zz = TargetPos[2] - lpDrawMng->camPos[2];

    lpDrawMng->camAng[0] = Math_VectorToAngle(-yy, sqrtf(xx * xx + zz * zz));
    lpDrawMng->camAng[1] = Math_VectorToAngle(xx, zz);

    lpDrawMng->camAng[0] = NORMALIZE_ANGLE(lpDrawMng->camAng[0]);
    lpDrawMng->camAng[1] = NORMALIZE_ANGLE(lpDrawMng->camAng[1]);

    if (lpCamPath->limitAngX) {
        float LimitRadX = DEG2RAD(lpCamPath->limitAngX) / 2.0f;
        if (ABS(Math_GetAngleDist(lpCamPath->angle[0], lpDrawMng->camAng[0])) > LimitRadX) {
            float angXLimitMin = lpCamPath->angle[0] - LimitRadX;
            float angXLimitMax = lpCamPath->angle[0] + LimitRadX;
            float disMin =
                ABS(Math_GetAngleDist(lpDrawMng->camAng[0], angXLimitMin)); /* derived name */
            float disMax =
                ABS(Math_GetAngleDist(lpDrawMng->camAng[0], angXLimitMax)); /* derived name */
            if (disMin < disMax)
                lpDrawMng->camAng[0] = angXLimitMin;
            else
                lpDrawMng->camAng[0] = angXLimitMax;
        }
    }
    if (lpCamPath->limitAngY) {
        float LimitRadY = DEG2RAD(lpCamPath->limitAngY) / 2.0f;
        if (ABS(Math_GetAngleDist(lpCamPath->angle[1], lpDrawMng->camAng[1])) > LimitRadY) {
            float angYLimitMin = lpCamPath->angle[1] - LimitRadY;
            float angYLimitMax = lpCamPath->angle[1] + LimitRadY;
            float disMin =
                ABS(Math_GetAngleDist(lpDrawMng->camAng[1], angYLimitMin)); /* derived name */
            float disMax =
                ABS(Math_GetAngleDist(lpDrawMng->camAng[1], angYLimitMax)); /* derived name */
            if (disMin < disMax)
                lpDrawMng->camAng[1] = angYLimitMin;
            else
                lpDrawMng->camAng[1] = angYLimitMax;
        }
    }
}

/* The frame of a camera's path that goes with where the target stands on its dummy's path. */
static float GetCamFrame(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget, int CamIndex)
{
    CAM_DMY_PATH *lpDmyPath = GetCamDmyPathData(lpCamInfo, CamIndex);
    CAM_POS_KEY *lpPosData0, *lpPosData1;
    float tt;

    lpPosData0 = (CAM_POS_KEY *)lpDmyPath->posData;
    lpPosData1 = lpPosData0 + 1;

    while (1) {
        tt = GetLineRate(lpPosData0->local_pos, lpPosData1->local_pos, lpTarget->Pos);

        if ((0.0f <= tt) & (tt <= 1.0f))
            break;
        if (lpPosData0->key_no == 0 && tt <= 0.0f) {
            tt = 0.0f;
            break;
        }
        if (lpPosData1->key_no == lpDmyPath->pos_key_num - 1 && tt >= 1.0f) {
            tt = 1.0f;
            break;
        }
        lpPosData0++;
        lpPosData1++;
    }

    return lpPosData0->key + lpPosData0->nframe * tt;
}

/* Where between A and B the foot of the perpendicular from Pos is.  Never emitted: expanded in
   GetCamFrame.  Derived name. */
static float GetLineRate(float *PosA, float *PosB, float *Pos)
{
    sceVu0FVECTOR VecAB, VecPA;
    float len2;

    sceVu0SubVector(VecAB, PosB, PosA);
    len2 = VecAB[0] * VecAB[0] + VecAB[1] * VecAB[1] + VecAB[2] * VecAB[2];
    sceVu0SubVector(VecPA, PosA, Pos);
    return -((VecAB[0] * VecPA[0] + VecAB[1] * VecPA[1] + VecAB[2] * VecPA[2]) / len2);
}

/* The stick's direction that stays the character's while it is held through a change of camera. */
void SetCamDirLockFlag(char L3V, char L3H)
{
    CAM_INFO *lpCamInfo = &GameCamInfo;

    if (lpCamInfo->LockDirFlag == 1) {
        lpCamInfo->LockL3V = L3V;
        lpCamInfo->LockL3H = L3H;
        lpCamInfo->LockDirFlag = 2;
    }
}

unsigned int CheckCamDirLock(char L3V, char L3H)
{
    CAM_INFO *lpCamInfo = &GameCamInfo;

    if (lpCamInfo->LockDirFlag < 2)
        return 0;
    if (lpCamInfo->LockDirFlag == 2) {
        if (lpCamInfo->LockL3V - 20 > L3V || lpCamInfo->LockL3V + 20 < L3V ||
            lpCamInfo->LockL3H - 20 > L3H || lpCamInfo->LockL3H + 20 < L3H) {
            lpCamInfo->LockDirFlag++;
        }
    } else {
        if (lpCamInfo->LockDirFlag++ == 5) {
            lpCamInfo->LockDirFlag = 0;
            lpCamInfo->LockL3V = 0;
            lpCamInfo->LockL3H = 0;
            return 0;
        }
    }
    return 1;
}

void FreeGameCamData(int bDataFree)
{
    CAM_INFO *lpCamInfo = &GameCamInfo;

    if (bDataFree)
        MemFree(lpCamInfo->lpCamData);
    memset(lpCamInfo, 0, sizeof(CAM_INFO));
}

void FreeDramaCamData(void)
{
    memset(DramaCamInfo, 0, sizeof(DramaCamInfo));
}

int GetCurCamID(void)
{
    CAM_INFO *lpCamInfo = GetCamInfo();

    if (lpCamInfo) {
        return lpCamInfo->nowIndex;
    }
    return -1;
}

CAM_INFO *GetCamInfo(void)
{
    switch (GameSt.GameMode) {
    case 1:
        return &DramaCamInfo[lpDramaMng->cut_id];
    default:
        return &GameCamInfo;
    }
}

CAM_INFO *GetDramaCamInfo(int cut_id)
{
    return &DramaCamInfo[cut_id];
}

CAM_INFO *GetGameCamInfo(void)
{
    return &GameCamInfo;
}

/* A camera without an ambient colour of its own takes the map's. */
void SetCamAmbient(CAM_PATH *lpCamPath)
{
    sceVu0FVECTOR *lpAmbCol = (sceVu0FVECTOR *)lpCamPath->ambData;

    if ((*lpAmbCol)[0] == 0.0f && (*lpAmbCol)[1] == 0.0f && (*lpAmbCol)[2] == 0.0f) {
        GetMapAmbient(lpAmbCol);
        SetAmbientColor(*lpAmbCol);
    } else {
        SetAmbientColor(*lpAmbCol);
    }
}

void SetCamReverb(CAM_PATH *lpCamPath)
{
    CAM_REVERB *lpReverb = (CAM_REVERB *)lpCamPath->reverbData;
    int i;

    if (!lpReverb) {
        return;
    }

    switch (lpReverb->type) {
    case CAM_REVERB_ROOM:
        break;
    case CAM_REVERB_STUDIOA:
        break;
    case CAM_REVERB_STUDIOB:
        break;
    case CAM_REVERB_STUDIOC:
        SND_SetReverbStudioC(lpReverb->volume);
        break;
    case CAM_REVERB_HALL:
        break;
    case CAM_REVERB_SPACE:
        break;
    case CAM_REVERB_ECHO:
        break;
    case CAM_REVERB_DELAY:
        break;
    case CAM_REVERB_PIPE:
        break;
    case CAM_REVERB_OFF:
    default:
        SND_SetReverbOff();
        break;
    }

    for (i = 0; i < 4; i++) {
        SND_SqVolSetValue(i, lpReverb->envvol[i]);
    }
}

void SetCamCtrlMode(unsigned int mode)
{
    CamCtrlMode = mode;
}

unsigned int GetCamCtrlMode(void)
{
    return CamCtrlMode;
}

/* Has a camera of the scene follow the player from where it stands. */
void SetTargetFreeCamera(int index)
{
    CAM_PATH *lpCamPath = GetCamPathData(&GameCamInfo, index);

    if (lpCamPath) {
        CamCtrlMode = CAM_CTRL_FREE;
        CamId4FreeTarget = index;

        SetCameraPos(lpCamPath->position);
        SetCameraAng(lpCamPath->angle);
        SetCameraFov(ConvFov(lpCamPath->fov));
    }
}

/* What a camera brings with it: the ambient colour, the reverb and the mirror. */
void SetCamEnv(CAM_INFO *lpCamInfo, int Index)
{
    CAM_PATH *lpCamPath = GetCamPathData(lpCamInfo, Index);

    SetCamAmbient(lpCamPath);
    SetCamReverb(lpCamPath);
    SetMirror(GameSt.sceneNo, Index);
}

void SetCamPathDirect(int CamIndex)
{
    GameCamInfo.nowIndex = CamIndex;
    SetCamEnv(&GameCamInfo, GameCamInfo.nowIndex);
}

void SetCamVibration(CAM_VIB *lpVib)
{
    s_vibration = *lpVib;
}

void StartCamVibration(float sec, int type)
{
    s_vibration_act.curr_timer = 0.0f;
    s_vibration_act.max_timer = sec;
    s_vibration_act.type = type;
}

static void UpdateCamVib(void)
{
    if (0.0f < s_vibration_act.max_timer) {
        float coeff;

        if (s_vibration_act.curr_timer < s_vibration_act.max_timer) {
            s_vibration_act.curr_timer += FRAME_SEC;
            if (s_vibration_act.max_timer < s_vibration_act.curr_timer) {
                s_vibration_act.curr_timer = s_vibration_act.max_timer;
            }
        }

        coeff = (0.0f < s_vibration_act.max_timer)
                    ? s_vibration_act.curr_timer / s_vibration_act.max_timer
                    : 0.0f;

        switch (s_vibration_act.type) {
        case 1:
            coeff = 1.0f - coeff;
            break;
        case 2:
            coeff = sinf(PI * coeff);
            break;
        }

        if (0.0f < coeff) {
            s_vibration_act.holy += 2.0f * PI * FRAME_SEC * s_vibration.freq_holy;
            s_vibration_act.vert += 2.0f * PI * FRAME_SEC * s_vibration.freq_vert;
            s_vibration_act.holy = SfxCalc_IntoAngle_0_2PI(s_vibration_act.holy);
            s_vibration_act.vert = SfxCalc_IntoAngle_0_2PI(s_vibration_act.vert);
            lpDrawMng->camAng[0] +=
                coeff * (0.5f * s_vibration.range_vert * sinf(s_vibration_act.vert));
            lpDrawMng->camAng[1] +=
                coeff * (0.5f * s_vibration.range_holy * sinf(s_vibration_act.holy));
        }
    }
}
