#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "Dizzy.h"
#include "Drama.h"
#include "Draw.h"
#include "Dss.h"
#include "Ene.h"
#include "Fade.h"
#include "Filter.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Light.h"
#include "Main.h"
#include "Map.h"
#include "Memory.h"
#include "Model.h"
#include "Pad.h"
#include "Param.h"
#include "PointLight.h"
#include "Script.h"
#include "Sound/SndSq.h"
#include "Sound/SndVoice.h"
#include "sce/libvu0.h"
#include "sce/stdio.h"
#include "sce/string.h"
#include "sfx/SfxFog.h"
#include "sfx/SfxPostEffect.h"

#define FILETYPE_DRAMA 21 /* derived name */

/* Where a drama's models are in MdlMng and MdlData, and the objects of a map in MdlMng. */
#define MDLMNG_OBJ 48       /* derived name */
#define MDLMNG_MY 160       /* derived name */
#define MDLMNG_DRAMA 219    /* derived name */
#define MDLMNG_DRAMA_NUM 20 /* derived name */
#define MDLDATA_DRAMA 124   /* derived name */

#define DRAMA_NO_MDL 99  /* derived name: a voice that comes from no model */
#define DRAMA_NO_DMY 255 /* derived name: an effect at the model itself */

/* The kinds of a frame's data. */
#define DRAMA_KIND_CAM 0 /* derived name */
#define DRAMA_KIND_MDL 1 /* derived name */
#define DRAMA_KIND_ETC 2 /* derived name */

/* Defined in other sources, declared here until their headers declare them. */
extern float g_UnitMat[4][4]; /* String.c */
int FileRead(char *filename, int size, unsigned char **lpBuf, unsigned char bSynch, int index,
             int filetype, unsigned int align); /* File.c: File.h and Sound/Snd.h disagree */
void RemapBinderFile(void *lpBuf);              /* Binder.c: Binder.h and Param.h disagree */
extern PADDATA *lpPadData[2];                   /* Pad.c */
extern float VZ[4];                             /* sfx/SfxCalc.c */
int SFX_EnableDraw(int hSfx_, int bEnable_, unsigned short ctrl_); /* sfx/Sfx.c */
int SFX_EnableAction(int hSfx_, int bEnable_, unsigned short ctrl_);
int SFX_Create_OnDir_Attach(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);
void SetVagStm3D(unsigned char track, float *Pos, float MaxDist,
                 struct _mdlmng *lpMdlMng); /* Sound/VagStm.c */
int PlayVoiceVagStm(int id);
void PlayGeneralVagStm(int id);
void SetVagStmReverb(unsigned char track, int bOn);
void FECard_SetFade(unsigned char fade_, int bAppear_); /* FrontEnd/FrontEnd_Card.c */

static ENEPARAM DmyDramaPrm;
static DRAMA_MNG DramaMng;
DRAMA_MNG *lpDramaMng = &DramaMng;

static void FreeDramaData(void);
static void FreeDramaMdlMng(void);
static void PlayDramaFrameData(DRAMA_CUT *lpDramaCut);
static void PlayDramaEtcCtrl(DRAMA_FRAME_ETC *lpFrameEtc);
static void SetDramaCam(DRAMA_FRAME_CAM *lpFrameCam);
static void SetDramaMdl(DRAMA_FRAME_MDL *lpFrameMdl);
static int CheckDramaStop(void);
static void SetDramaSkipFlag(void);
static void CheckDramaSkip(void);
static void PlayLastDramaFrameData(void);

void InitDramaMng(void)
{
    memset(lpDramaMng, 0, sizeof(DRAMA_MNG));
}

void ReadDramaData(int sceneID, int dramaID, int bSetUp)
{
    char filename[128];

    PadVibAllClear();

    sprintf(filename, "drama/s%04d_%02d.drm", sceneID, dramaID);
    memset(lpDramaMng, 0, sizeof(DRAMA_MNG));
    FileRead(filename, -1, &lpDramaMng->lpDramaData, 0, bSetUp, FILETYPE_DRAMA, 0);
    lpDramaMng->readFlag = 1;
    lpDramaMng->drama_id = dramaID;

    EneDramaStartFunc();
}

/* An offset in the file made an address, if there is one.  Derived name. */
#define REMAP_OFFSET(lpTop, offset)                                                                \
    if (offset) {                                                                                  \
        (offset) = (unsigned int)((char *)(lpTop) + (offset));                                     \
    }

void RemapDramaData(void *lpBuf)
{
    int i;
    DRAMA_HEAD *lpDramaHead = lpBuf;
    DRAMA_DATA_INFO *lpDramaDataInfo = (DRAMA_DATA_INFO *)(lpDramaHead + 1);
    DRAMA_CUT *lpDramaCut;

    REMAP_OFFSET(lpBuf, lpDramaHead->cutData);

    for (i = 0; i < lpDramaHead->cam_num; i++, lpDramaDataInfo++) {
        REMAP_OFFSET(lpBuf, lpDramaDataInfo->offset);
    }
    for (i = 0; i < lpDramaHead->mdl_num; i++, lpDramaDataInfo++) {
        REMAP_OFFSET(lpBuf, lpDramaDataInfo->offset);
    }
    for (i = 0; i < lpDramaHead->lit_num; i++, lpDramaDataInfo++) {
        REMAP_OFFSET(lpBuf, lpDramaDataInfo->offset);
    }

    lpDramaCut = (DRAMA_CUT *)lpDramaHead->cutData;
    for (i = 0; i < lpDramaHead->cut_num; i++, lpDramaCut++) {
        REMAP_OFFSET(lpBuf, lpDramaCut->frameData);
    }
}

void SetDramaData(void)
{
    int i;
    DRAMA_HEAD *lpDramaHead = (DRAMA_HEAD *)lpDramaMng->lpDramaData;
    DRAMA_DATA_INFO *lpDramaDataInfo = (DRAMA_DATA_INFO *)(lpDramaHead + 1);
    MDL_DATA *lpMdlData;
    struct _mdlmng *lpMdlMng;
    CAM_INFO *lpDramaCamInfo;
    LIGHT_ANIM *lpLightAnim;
    ENEPARAM *lpPrm;
    MY_CTRL *lpMyCtrl;

    PadVibAllClear();
    PadUpdate();

    for (i = 0; i < lpDramaHead->cam_num; i++, lpDramaDataInfo++) {
        lpDramaCamInfo = GetDramaCamInfo(lpDramaDataInfo->mdl_id);
        memset(lpDramaCamInfo, 0, sizeof(CAM_INFO));
        lpDramaCamInfo->lpCamData = (unsigned char *)lpDramaDataInfo->offset;
        RemapCamData(lpDramaCamInfo->lpCamData);
        SetEraseMapData(lpDramaCamInfo);
    }

    for (i = 0; i < lpDramaHead->mdl_num; i++, lpDramaDataInfo++) {
        lpMdlData = &MdlData[lpDramaDataInfo->mdl_id + MDLDATA_DRAMA];
        lpMdlData->lpBndFile = (void *)lpDramaDataInfo->offset;
        RemapBinderFile(lpMdlData->lpBndFile);
        SetMdlBndFile(lpDramaDataInfo->mdl_id + MDLDATA_DRAMA);

        lpMdlMng = &MdlMng[lpDramaDataInfo->mdl_id + MDLMNG_DRAMA];
        SetMdlMng(lpMdlMng, lpMdlData);

        lpPrm = lpMdlMng->lpMdlData->lpPrm;
        if (lpPrm == NULL) {
            lpPrm = &DmyDramaPrm;
            lpPrm->hitR = 90;
            lpPrm->hitH = 160;
            lpPrm->scale = 100;
            lpPrm->shadowSize = 100;
            lpPrm->shadowHigh = 0;
        }
        lpMdlMng->lpMdlData->lpPrm = lpPrm;

        sceVu0ScaleVectorXYZ(lpMdlMng->Scl, lpMdlMng->Scl, lpPrm->scale / 100.0f);

        lpMdlMng->HitSize = lpPrm->hitR / 100.0f * lpMdlMng->Scl[0];
        lpMdlMng->HitHigh = lpPrm->hitH / 100.0f * lpMdlMng->Scl[1];
        lpMdlMng->ShadowSize = lpPrm->shadowSize / 100.0f * lpMdlMng->Scl[0];
        lpMdlMng->ShadowHigh = lpPrm->shadowHigh / 100.0f * lpMdlMng->Scl[0];

        PlayMi3(lpMdlMng);
        if (lpMdlMng->lpMdlData->lpDss) {
            DssPlay4Init(lpMdlMng);
        }

        if (GetClothDataId(lpMdlMng) > 0) {
            SetMasterInitial(lpMdlMng);
            ChangeAnimParam(lpMdlMng, (unsigned short)lpMdlMng->IndexAnim, 0.0f);
            SetMasterInitial(lpMdlMng);
            SetHokanFrame(lpMdlMng, 0.0f);
            MasterMove(lpMdlMng);
            CsMngRtaSetMat((unsigned int)lpMdlMng, g_UnitMat, 1);
            PlayMi3(lpMdlMng);
            CsMngStabilize((unsigned int)lpMdlMng, 30);
        }

        lpMdlMng->AnimState = 2;
    }

    for (i = 0; i < lpDramaHead->lit_num; i++, lpDramaDataInfo++) {
        lpLightAnim = GetLightData(lpDramaDataInfo->mdl_id);
        memset(lpLightAnim, 0, sizeof(LIGHT_ANIM));
        lpLightAnim->lpLightData = (unsigned char *)lpDramaDataInfo->offset;
        RemapLightData(lpLightAnim->lpLightData);
    }

    SetPointLightOn(1, (float[4]){1.0f, 0.9f, 0.5f, 0.0f}, 1.0f);

    GameSt.GameMode = 1;

    StopVagStm(0);
    StopVagStm(1);
    StopVagStm(2);
    StopVagStm(3);
    StopVagStm(4);

    SetVagStmReverb(0, 0);

    PlayBgmVagStm(GameSt.sceneNo, lpDramaMng->drama_id);

    SND_SqFadeStart(0, SND_SQSONG_FADE_OUT);
    SND_SqFadeStart(1, SND_SQSONG_FADE_OUT);

    SND_SetLoopSeVolumeScale(0.4f);

    lpMdlMng = &MdlMng[MDLMNG_MY];
    lpMdlMng->bErase = 1;
    SetMyLumpOff();
    StopHeartBeatSnd(lpMdlMng);

    lpMyCtrl = lpMdlMng->lpCtrlSt;

    if (lpMyCtrl->bCrouch) {
        lpMdlMng->HitHigh =
            ((ENEPARAM *)lpMdlMng->lpMdlData->lpPrm)->hitH / 100.0f * lpMdlMng->Scl[1];

        FECard_SetFade(2, 1);
        lpMyCtrl->bCrouch = 0;
    }

    if (!lpDramaHead->cinema_off) {
        TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, 0);
    }

    FECard_Enable_Draw(0);

    {
        int Color[4] = {0, 0, 0, 0};

        if (lpDramaHead->whiteIn) {
            Color = (int[4]){255, 255, 255, 0};
        }
        SetFadeMng(0, Color, 60, NULL, NULL, 0, 0);
    }

    SetMyDizzy(0);

    if (lpDramaHead->bContinue) {
        lpDramaMng->bContinue = 1;
        lpDramaMng->nextDrama = lpDramaHead->nextDrama;
    }

    SfxFog_StartDrama(GameSt.sceneNo, lpDramaMng->drama_id);
}

static void FreeDramaData(void)
{
    int i;
    DRAMA_HEAD *lpDramaHead = (DRAMA_HEAD *)lpDramaMng->lpDramaData;
    DRAMA_DATA_INFO *lpDramaDataInfo = (DRAMA_DATA_INFO *)(lpDramaHead + 1);

    FreeDramaCamData();
    lpDramaDataInfo += lpDramaHead->cam_num;

    for (i = 0; i < lpDramaHead->mdl_num; i++, lpDramaDataInfo++) {
        struct _mdlmng *lpMdlMng = &MdlMng[lpDramaDataInfo->mdl_id + MDLMNG_DRAMA];

        FreeMdlData(lpMdlMng->lpMdlData, 0);
    }

    FreeLightData();

    MemFree(lpDramaMng->lpDramaData);

    KnMsgMng_MsgClear();

    SetMyControlOn();

    TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, 1);

    FECard_Enable_Draw(1);

    SetFog(10.0f, 30.0f, (int[4]){0, 0, 0, 0});

    SfxFog_EndDrama();

    SfxPostEffect_SetEnable(0, 0);

    EneDramaEndFunc();

    if (!lpDramaMng->NoNext) {
        if (lpDramaHead->nextScene || lpDramaHead->nextCamera) {
            SetSceneLoad(lpDramaHead->nextScene, lpDramaHead->nextCamera);
        }

        if (lpDramaMng->bContinue) {
            int DramaId = lpDramaMng->nextDrama;

            memset(lpDramaMng, 0, sizeof(DRAMA_MNG));
            ReadDramaData(GameSt.sceneNo, DramaId, 1);
            return;
        }

        if (GameSt.sceneNo == 37 && lpDramaMng->drama_id == 7) {
            SetGoToEndingFlag();
        }
    } else {
        if (CheckFadeType() == 5) {
            SetFadeMng(0, (int[4]){0, 0, 0, 0}, 60, NULL, NULL, 0, 0);
        }
    }

    memset(lpDramaMng, 0, sizeof(DRAMA_MNG));
}

static void FreeDramaMdlMng(void)
{
    int i;
    DRAMA_HEAD *lpDramaHead = (DRAMA_HEAD *)lpDramaMng->lpDramaData;
    DRAMA_DATA_INFO *lpDramaDataInfo = (DRAMA_DATA_INFO *)(lpDramaHead + 1);

    lpDramaDataInfo += lpDramaHead->cam_num;

    for (i = 0; i < lpDramaHead->mdl_num; i++, lpDramaDataInfo++) {
        FreeMdlMng(&MdlMng[lpDramaDataInfo->mdl_id + MDLMNG_DRAMA]);
    }

    SetLightOff();

    MdlMng[MDLMNG_MY].bErase = 0;
    SetMyLumpOn();

    SetMyDizzy(1);

    SetBlurFilter(0);

    GameSt.PeepMask = 0;

    GameSt.FadedTest = 0;

    PadVibAllClear();

    StopVagStm(0);
    StopVagStm(1);
    StopVagStm(2);
    StopVagStm(3);
    StopVagStm(4);

    SetVagStmReverb(0, 1);

    SND_SqFadeStart(0, SND_SQSONG_FADE_IN);
    SND_SqFadeStart(1, SND_SQSONG_FADE_IN);

    SND_SetLoopSeVolumeScale(1.0f);
}

void PlayDrama(void)
{
    DRAMA_HEAD *lpDramaHead = (DRAMA_HEAD *)lpDramaMng->lpDramaData;
    DRAMA_CUT *lpDramaCut = (DRAMA_CUT *)lpDramaHead->cutData;
    struct _mdlmng *lpMdlMng;
    CAM_INFO *lpDramaCamInfo;
    int PlayFrameData = 0;

    if (GameSt.Pause) {
        return;
    }
    if (lpDramaMng->GameOver) {
        return;
    }

    lpDramaCut += lpDramaMng->cut_id;

    if (lpDramaMng->cut_id == 0 && lpDramaMng->nowFrame == 0.0f) {
        PlayDramaFrameData(lpDramaCut);
        PlayFrameData = 1;
    }

    CheckDramaSkip();

    if (lpDramaMng->DramaSkipFlag) {
        PlayLastDramaFrameData();

        if (lpDramaHead->gameover) {
            lpDramaMng->GameOver = 1;
            SetGameOver();

            TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, 1);
        } else {
            lpDramaMng->DramaFreeFlag = 1;
            FreeDramaMdlMng();
        }
        return;
    }

    lpDramaMng->prevFrame = lpDramaMng->nowFrame;
    if (!CheckDramaStop()) {
        lpDramaMng->nowFrame += 1.0f;
    }
    if (lpDramaMng->nowFrame > lpDramaCut->frames) {
        lpDramaMng->cut_id++;

        if (lpDramaMng->cut_id == lpDramaHead->cut_num && !lpDramaMng->DramaFreeFlag) {
            if (lpDramaHead->gameover) {
                lpDramaMng->GameOver = 1;
                SetGameOver();

                TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, 1);
            } else {
                lpDramaMng->DramaFreeFlag = 1;
                FreeDramaMdlMng();
            }
            return;
        }

        lpDramaCut++;
        lpDramaMng->nowFrame = 0.0f;
        lpDramaMng->prevFrame = lpDramaMng->nowFrame;
    }

    if (lpDramaMng->cut_id < lpDramaHead->cut_num) {
        if (!PlayFrameData) {
            PlayDramaFrameData(lpDramaCut);
        }

        UpdateLightAnim(lpDramaMng->cut_id);

        for (lpMdlMng = &MdlMng[MDLMNG_DRAMA]; lpMdlMng != &MdlMng[MDLMNG_DRAMA + MDLMNG_DRAMA_NUM];
             lpMdlMng++) {
            if (lpMdlMng->bUse) {
                if (lpMdlMng->lpMdlData->MaxAnimParam) {
                    MasterMove(lpMdlMng);
                }
            }
        }

        lpDramaCamInfo = GetDramaCamInfo(lpDramaMng->cut_id);
        UpdateCamAnim(lpDramaCamInfo, NULL);
        if (!CheckDramaStop()) {
            lpDramaCamInfo->frame += 1.0f;
        }
    }
}

static void PlayDramaFrameData(DRAMA_CUT *lpDramaCut)
{
    int i;
    int skip;
    DRAMA_FRAME_HEAD *lpFrameHead;
    DRAMA_FRAME_CAM *lpFrameCam;
    DRAMA_FRAME_MDL *lpFrameMdl;
    DRAMA_FRAME_ETC *lpFrameEtc;

    lpFrameHead = (DRAMA_FRAME_HEAD *)lpDramaCut->frameData;
    for (i = 0; i < lpDramaCut->data_num; i++) {
        skip = 1;

        if (lpDramaMng->prevFrame < lpFrameHead->frame &&
            lpDramaMng->nowFrame >= lpFrameHead->frame) {
            skip = 0;
        } else {
            if (lpDramaMng->nowFrame >= lpFrameHead->frame &&
                lpDramaMng->nowFrame <
                    lpFrameHead->frame + lpFrameHead->framen + (lpFrameHead->framen == 0)) {
                skip = 0;
            }
        }

        switch (lpFrameHead->kind) {
        case DRAMA_KIND_CAM:
            lpFrameCam = (DRAMA_FRAME_CAM *)(lpFrameHead + 1);
            if (!skip) {
                SetDramaCam(lpFrameCam);
            }
            lpFrameHead = (DRAMA_FRAME_HEAD *)(lpFrameCam + 1);
            break;
        case DRAMA_KIND_MDL:
            lpFrameMdl = (DRAMA_FRAME_MDL *)(lpFrameHead + 1);
            if (!skip) {
                SetDramaMdl(lpFrameMdl);
            }
            lpFrameHead = (DRAMA_FRAME_HEAD *)(lpFrameMdl + 1);
            break;
        case DRAMA_KIND_ETC:
            lpFrameEtc = (DRAMA_FRAME_ETC *)(lpFrameHead + 1);
            if (!skip) {
                PlayDramaEtcCtrl(lpFrameEtc);
            }
            lpFrameHead = (DRAMA_FRAME_HEAD *)(lpFrameEtc + 1);
            break;
        }
    }
}

static void PlayDramaEtcCtrl(DRAMA_FRAME_ETC *lpFrameEtc)
{
    switch (lpFrameEtc->act) {
    case 0:
        if (!lpDramaMng->SkipStart) {
            int Color[4] = {0, 0, 0, 0};

            if (lpFrameEtc->flag[1] == 1) {
                Color = (int[4]){255, 255, 255, 0};
            }
            SetFadeMng(2, Color, lpFrameEtc->value[0], NULL, NULL, lpFrameEtc->value[1],
                       lpFrameEtc->value[0] - lpFrameEtc->value[2]);
        }
        break;
    case 1:
        GameSt.PeepMask = lpFrameEtc->flag[0];
        break;
    case 2: {
        int ObjMdlIndex = GetMdlMngIndexByCtrlId(1, lpFrameEtc->value[0]);
        struct _mdlmng *lpObj = &MdlMng[ObjMdlIndex + MDLMNG_OBJ];

        lpObj->bErase = !lpFrameEtc->flag[0];
        break;
    }
    case 3: {
        int MapSfxHdl = GetMapSfxHdl(lpFrameEtc->value[0]);
        SFX_EnableDraw(MapSfxHdl, lpFrameEtc->flag[0], 0);
        SFX_EnableAction(MapSfxHdl, lpFrameEtc->flag[0], 0);
        break;
    }
    case 4: {
        float Col[4] = {lpFrameEtc->value[0] / 100.0f, lpFrameEtc->value[1] / 100.0f,
                        lpFrameEtc->value[2] / 100.0f};

        SetPointLightOff(1);
        SetPointLightOn(1, Col, lpFrameEtc->value[3] / 100.0f);
        break;
    }
    case 5:
        if (lpFrameEtc->flag[0] && lpFrameEtc->flag[1]) {
            SetBlurFilter(2);
        } else {
            SetBlurFilter(lpFrameEtc->flag[0]);
        }
        break;
    case 6:
        if (!lpDramaMng->SkipStart) {
            int Color[4] = {0, 0, 0, 0};

            if (lpFrameEtc->flag[0] == 1) {
                Color = (int[4]){255, 255, 255, 0};
            }
            SetFadeMng(1, Color, lpFrameEtc->value[0], NULL, NULL, 0, 0);
        }
        break;
    case 7:
        if (!lpDramaMng->SkipStart) {
            int Color[4] = {0, 0, 0, 0};

            if (lpFrameEtc->flag[0] == 1) {
                Color = (int[4]){255, 255, 255, 0};
            }
            SetFadeMng(0, Color, lpFrameEtc->value[0], NULL, NULL, 0, 0);
        }
        break;
    case 8:
        ItemMng_GetItemProc(lpFrameEtc->value[0], lpFrameEtc->value[2], -1, -1,
                            lpFrameEtc->value[1]);
        break;
    case 9: {
        int MsgId = lpFrameEtc->value[0] + (GameSt.sceneNo / 10 * 10000 + 400000);
        KnMsgMng_SendMsgEx(MsgId, 0, 1);

        if (lpFrameEtc->flag[0] == 1) {
            int track = PlayVoiceVagStm(MsgId);

            if (lpFrameEtc->value[1] != DRAMA_NO_MDL) {
                struct _mdlmng *lpMdlMng = &MdlMng[lpFrameEtc->value[1] + MDLMNG_DRAMA];
                float Range = lpFrameEtc->value[2] / 100.0f;
                if (lpFrameEtc->value[2] == 0) {
                    Range = 1000.0f;
                }
                SetVagStm3D(track, V0, Range, lpMdlMng);
            }
        }
        break;
    }
    case 10:
        KnMsgMng_MsgClear();
        break;
    case 11:
        PlayGeneralVagStm(lpFrameEtc->value[1]);
        if (lpFrameEtc->value[0] != DRAMA_NO_MDL) {
            SetVagStm3D(5, V0, lpFrameEtc->value[2] / 100.0f,
                        &MdlMng[lpFrameEtc->value[0] + MDLMNG_DRAMA]);
        }
        break;
    case 12:
        SetBlast(0.03f, 120.0f, MdlMng[lpFrameEtc->value[0] + MDLMNG_DRAMA].Pos,
                 MdlMng[lpFrameEtc->value[1] + MDLMNG_DRAMA].Pos, 0);
        break;
    case 13: {
        struct _mdlmng *lpMdlMng = &MdlMng[lpFrameEtc->value[0] + MDLMNG_DRAMA];

        ReCalcMi3Matrix(lpMdlMng);
        UpdateWorldMatrixInAnim(lpMdlMng);
        CsMngStabilize((unsigned int)lpMdlMng, lpFrameEtc->value[1]);
        break;
    }
    case 14:
        if (!lpDramaMng->SkipStart) {
            int Color[4] = {0, 0, 0, 0};

            if (lpFrameEtc->flag[0] == 1) {
                Color = (int[4]){255, 255, 255, 0};
            }
            SetFadeMng(5, Color, lpFrameEtc->value[0], NULL, NULL, 0, 0);
        }
        break;
    case 15:
        GameSt.FadedTest = lpFrameEtc->flag[0];
        if (GameSt.FadedTest) {
            ClearFadedFilter();
        }
        break;
    case 16:
        SfxPostEffect_SetEnable(0, lpFrameEtc->flag[0]);
        if (lpFrameEtc->flag[0]) {
            struct SFXPOSTEFFECT_FLICKER_ST_ SfxFlicker;

            SfxFlicker.amplitude = lpFrameEtc->value[0] / 100.0f;
            SfxFlicker.speed = lpFrameEtc->value[1] / 100.0f;
            SfxFlicker.transparency = lpFrameEtc->value[2] / 100.0f;
            SfxPostEffect_SetFlickerParam(&SfxFlicker);
        }
        break;
    case 17: {
        int FogCol[4] = {0, 0, 0, 0};
        float near = lpFrameEtc->value[3] / 100.0f;
        float far = lpFrameEtc->value[4] / 100.0f;

        FogCol[0] = 128.0f * lpFrameEtc->value[0] / 100.0f;
        FogCol[1] = 128.0f * lpFrameEtc->value[1] / 100.0f;
        FogCol[2] = 128.0f * lpFrameEtc->value[2] / 100.0f;
        SetFog(near, far, FogCol);
        break;
    }
    case 18: {
        int ObjMdlIndex = GetMdlMngIndexByCtrlId(1, lpFrameEtc->value[0]);
        struct _mdlmng *lpObj = &MdlMng[ObjMdlIndex + MDLMNG_OBJ];
        float (*lpPos)[4];
        float (*lpDir)[4];
        unsigned short ObjectId;

        if (lpFrameEtc->value[1] == DRAMA_NO_DMY) {
            lpPos = &VW;
            lpDir = &VZ;
            ObjectId = 0;
        } else {
            DMY_POLY *lpDmyPoly = GetDummyPolyData(lpObj->lpMdlData, 0, lpFrameEtc->value[1]);
            if (!lpDmyPoly) {
                break;
            }
            lpPos = &lpDmyPoly->Pos;
            lpDir = &lpDmyPoly->Nrm;
            ObjectId = lpDmyPoly->ObjectId;
        }
        SFX_Create_OnDir_Attach(lpFrameEtc->value[2], *lpPos, *lpDir, lpObj, ObjectId, 0, 0);
        break;
    }
    case 19:
        SND_SetLoopSeVolumeScale(lpFrameEtc->value[0] / 100.0f);
        break;
    case 20:
        if (lpFrameEtc->value[0]) {
            SetEventFlag(lpFrameEtc->value[0]);
        }
        if (lpFrameEtc->value[1]) {
            ResetEventFlag(lpFrameEtc->value[1]);
        }
        break;
    case 21:
        if (lpFrameEtc->value[0]) {
            SetScriptDirect(lpFrameEtc->value[0]);
        }
        break;
    }
}

/* Never emitted: expanded in PlayDramaFrameData.  Derived name. */
static void SetDramaCam(DRAMA_FRAME_CAM *lpFrameCam)
{
    CAM_INFO *lpDramaCamInfo = GetDramaCamInfo(lpDramaMng->cut_id);

    lpDramaCamInfo->nowIndex = lpFrameCam->cam_id;
    lpDramaCamInfo->frame = lpFrameCam->cam_frame;
    SetCamEnv(lpDramaCamInfo, lpDramaCamInfo->nowIndex);
}

/* Never emitted: expanded in PlayDramaFrameData.  Derived name. */
static void SetDramaMdl(DRAMA_FRAME_MDL *lpFrameMdl)
{
    struct _mdlmng *lpMdlMng = &MdlMng[lpFrameMdl->mdl_id + MDLMNG_DRAMA];

    switch (lpFrameMdl->act) {
    case 0:
        lpMdlMng->AnimState = 0;
        ChangeAnimParam(lpMdlMng, lpFrameMdl->value, 0.0f);
        SetMasterInitial(lpMdlMng);
        UpdateWorldMatrixInAnim(lpMdlMng);
        break;
    case 1:
        lpMdlMng->bErase = !lpFrameMdl->value;
        break;
    }
}

void CheckDramaFreeFlag(void)
{
    if (lpDramaMng->DramaFreeFlag) {
        FreeDramaData();

        GameSt.GameMode = 0;
    }
}

int GetDramaFreeFlag(void)
{
    return lpDramaMng->DramaFreeFlag;
}

int GetDramaReadFlag(void)
{
    return lpDramaMng->readFlag;
}

/* Never emitted: expanded in PlayDrama.  Derived name. */
static int CheckDramaStop(void)
{
    if (GameSt.GameMode == 1 && lpDramaMng->DramaStopFlag) {
        return 1;
    }
    return 0;
}

static void SetDramaSkipFlag(void)
{
    lpDramaMng->DramaSkipFlag = 1;
}

/* Never emitted: expanded in PlayDrama.  Derived name. */
static void CheckDramaSkip(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];

    if (!lpDramaMng->SkipStart && lpPad->edge.bit.start) {
        if (((DRAMA_HEAD *)lpDramaMng->lpDramaData)->gameover) {
            lpDramaMng->DramaSkipFlag = 1;
        } else if (lpDramaMng->bContinue) {
            SetFadeMng(5, (int[4]){0, 0, 0, 0}, 30, NULL, SetDramaSkipFlag, 0, 0);
        } else {
            SetFadeMng(4, (int[4]){0, 0, 0, 0}, 80, SetDramaSkipFlag, NULL, 30, 50);
        }
        lpDramaMng->SkipStart = 1;
    }
}

void CheckFreeDramaData(void)
{
    if (lpDramaMng->lpDramaData) {
        lpDramaMng->NoNext = 1;
        FreeDramaMdlMng();
        FreeDramaData();
    }
}

int CheckDramaGameOver(void)
{
    return lpDramaMng->GameOver != 0;
}

/* What the last cut does on its last frame, for a drama that is skipped. */
static void PlayLastDramaFrameData(void)
{
    int i;
    int skip;
    DRAMA_HEAD *lpDramaHead;
    DRAMA_CUT *lpDramaCut;
    DRAMA_FRAME_HEAD *lpFrameHead;
    DRAMA_FRAME_ETC *lpFrameEtc;
    unsigned short LastFrame;

    lpDramaHead = (DRAMA_HEAD *)lpDramaMng->lpDramaData;
    lpDramaCut = (DRAMA_CUT *)lpDramaHead->cutData;

    lpDramaCut += lpDramaHead->cut_num - 1;
    LastFrame = lpDramaCut->frames;

    lpFrameHead = (DRAMA_FRAME_HEAD *)lpDramaCut->frameData;
    for (i = 0; i < lpDramaCut->data_num; i++) {
        skip = 1;
        if (LastFrame == lpFrameHead->frame) {
            skip = 0;
        }
        switch (lpFrameHead->kind) {
        case DRAMA_KIND_CAM:
            lpFrameHead = (DRAMA_FRAME_HEAD *)((DRAMA_FRAME_CAM *)(lpFrameHead + 1) + 1);
            break;
        case DRAMA_KIND_MDL:
            lpFrameHead = (DRAMA_FRAME_HEAD *)((DRAMA_FRAME_MDL *)(lpFrameHead + 1) + 1);
            break;
        case DRAMA_KIND_ETC:
            lpFrameEtc = (DRAMA_FRAME_ETC *)(lpFrameHead + 1);
            if (!skip) {
                PlayDramaEtcCtrl(lpFrameEtc);
            }
            lpFrameHead = (DRAMA_FRAME_HEAD *)(lpFrameEtc + 1);
            break;
        }
    }
}
