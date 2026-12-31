#include "Dss.h"
#include "Anim.h"
#include "Blast.h"
#include "Damage.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "My.h"
#include "Pad.h"
#include "Param.h"
#include "SndVoice.h"
#include "sfx/Sfx.h"
#include "sce/libvu0.h"
#include "sce/stdio.h"
#include "sce/stdlib.h"

#define DSS_PLAY_MAX 150 /* derived name */

/* A record's place is the model itself, not one of its dummy polygons. */
#define DSS_DMY_NONE 255 /* derived name */

static DSS_PLAY DssPlaySt[DSS_PLAY_MAX];

static void DssPlaySfx(struct _mdlmng *lpMdlMng, DSS_SFX *lpDssSfx);
static void DssPlaySnd(struct _mdlmng *lpMdlMng, DSS_SND *lpDssSnd);
static void DssPlayFlg(struct _mdlmng *lpMdlMng, DSS_FLG *lpDssFlg);
static void ChangeFootStepSnd(struct _mdlmng *lpMdlMng, unsigned short *sndIndex);
static int ChangeSfxId(struct _mdlmng *lpMdlMng, unsigned short *sfxIndex);

/* Never emitted: expanded in DssInit and FreeDss.  Derived name. */
static void ClearDss(DSS_PLAY *lpDss)
{
    if (lpDss) {
        lpDss->lpMdl = NULL;
        lpDss->nowFrame = 0.0f;
        lpDss->nowAnimID = -1;
    }
}

void DssInit(void)
{
    DSS_PLAY *lpDss;

    for (lpDss = DssPlaySt; lpDss != &DssPlaySt[DSS_PLAY_MAX]; lpDss++) {
        ClearDss(lpDss);
    }
}

void FreeDss(struct _mdlmng *lpMdlMng)
{
    DSS_PLAY *lpDss;

    for (lpDss = DssPlaySt; lpDss != &DssPlaySt[DSS_PLAY_MAX]; lpDss++) {
        if (lpDss->lpMdl == lpMdlMng) {
            ClearDss(lpDss);
            break;
        }
    }
}

/* Never emitted: expanded in SetDss.  Derived name. */
static DSS_PLAY *GetFreeDss(void)
{
    DSS_PLAY *lpDss;

    for (lpDss = DssPlaySt; lpDss != &DssPlaySt[DSS_PLAY_MAX]; lpDss++) {
        if (!lpDss->lpMdl) {
            return lpDss;
        }
    }
    return NULL;
}

DSS_PLAY *SetDss(struct _mdlmng *lpMdlMng)
{
    DSS_PLAY *lpDss = GetFreeDss();

    if (lpDss == NULL) {
        return NULL;
    }

    lpDss->lpMdl = lpMdlMng;
    return lpDss;
}

/* Never emitted: expanded in DssPlay and DssPlay4Init.  Derived name. */
static void DssPlayDmg(struct _mdlmng *lpMdlMng, DSS_DMG *lpDssDmg)
{
    DMY_POLY *lpDmyPoly;
    float (*lpPos)[4];
    unsigned short ObjectId;

    if (lpDssDmg->dmyID == DSS_DMY_NONE) {
        lpPos = &VW;
        ObjectId = 0;
    } else {
        lpDmyPoly = GetDummyPolyData(lpMdlMng->lpMdlData, 1, lpDssDmg->dmyID);
        if (lpDmyPoly == NULL) {
            return;
        }
        lpPos = &lpDmyPoly->Pos;
        ObjectId = lpDmyPoly->ObjectId;
    }

    SetDamageMng(lpMdlMng, ObjectId, lpPos, (float)lpDssDmg->r / 100.0f * lpMdlMng->Scl[0],
                 lpMdlMng->TeamNo, NULL, NULL, -1, lpMdlMng->AttackNo);
}

void DssPlay(struct _mdlmng *lpMdlMng)
{
    DSS_PLAY *lpDssPlay;
    int i;
    int skip;
    float AnimStep;
    DSS_HEAD *dssHead;
    DSS_ANIM *dssAnim;
    DSS_DATA *dssData;
    DSS_DMG *dssDmg;
    DSS_SND *dssSnd;
    DSS_SFX *dssSfx;
    DSS_FLG *dssFlg;
    struct _animCtrl *lpAnimCtrl;

    if (lpMdlMng->lpMi3Head == NULL) {
        return;
    }

    for (lpDssPlay = DssPlaySt; lpDssPlay != &DssPlaySt[DSS_PLAY_MAX]; lpDssPlay++) {
        if (lpDssPlay->lpMdl == lpMdlMng) {
            break;
        }
    }
    if (lpDssPlay == &DssPlaySt[DSS_PLAY_MAX]) {
        return;
    }

    lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    if (lpMdlMng->IndexAnim == lpDssPlay->nowAnimID) {
        if (lpAnimCtrl->NumFrame == lpAnimCtrl->PrevFrame) {
            return;
        }
    } else {
        lpDssPlay->nowAnimID = lpMdlMng->IndexAnim;
    }

    /* The script runs one step behind the animation. */
    AnimStep = lpAnimCtrl->NumFrame - lpAnimCtrl->PrevFrame;
    lpDssPlay->nowFrame = lpAnimCtrl->NumFrame - AnimStep;
    lpDssPlay->prvFrame = lpAnimCtrl->PrevFrame - AnimStep;

    dssHead = lpMdlMng->lpMdlData->lpDss;
    dssAnim = (DSS_ANIM *)(dssHead + 1);
    for (i = 0; i < dssHead->anim_tablen; i++, dssAnim++) {
        if (dssAnim->animID == lpDssPlay->nowAnimID) {
            break;
        }
    }
    if (i == dssHead->anim_tablen) {
        return;
    }

    dssData = (DSS_DATA *)((unsigned char *)dssHead + dssAnim->data_offset);
    for (i = 0; i < dssAnim->data_num; i++) {
        skip = 1;
        if (lpDssPlay->prvFrame < dssData->frame && lpDssPlay->nowFrame >= dssData->frame) {
            skip = 0;
        } else if (lpDssPlay->nowFrame >= dssData->frame &&
                   lpDssPlay->nowFrame <
                       dssData->frame + dssData->framen + (dssData->framen == 0)) {
            skip = 0;
        }

        switch (dssData->kind) {
        case DSS_KIND_DMG:
            dssDmg = (DSS_DMG *)(dssData + 1);
            if (!skip) {
                DssPlayDmg(lpMdlMng, dssDmg);
            }
            dssData = (DSS_DATA *)(dssDmg + 1);
            break;
        case DSS_KIND_SFX:
            dssSfx = (DSS_SFX *)(dssData + 1);
            if (lpMdlMng->lpMdlData->MdlType == 0) {
                MY_CTRL *lpCtrl = lpMdlMng->lpCtrlSt;

                /* The player's footstep effects. */
                switch (dssSfx->sfxID) {
                case 201:
                case 302:
                case 303:
                case 304:
                case 305:
                    if (lpCtrl && lpCtrl->stepTimer == 0) {
                        skip = 1;
                    }
                    break;
                }
            } else if (lpMdlMng->lpMdlData->MdlType == 1) {
                ENECTRL *lpCtrl = lpMdlMng->lpCtrlSt;

                /* An enemy on fire leaves no blood. */
                switch (dssSfx->sfxID) {
                case 701:
                case 702:
                case 703:
                    if (lpCtrl && lpCtrl->bFired) {
                        skip = 1;
                    }
                    break;
                }
            }
            if (!skip) {
                if (lpMdlMng->lpMdlData->MdlType == 1) {
                    if (SFX_IsBloodPool(dssSfx->sfxID)) {
                        if (((ENECTRL *)lpMdlMng->lpCtrlSt)->func.actID != ENEACT_REBIRTH) {
                            lpMdlMng->blood_pool_sfx_idx = dssSfx->sfxID;
                        }
                    }
                }
                DssPlaySfx(lpMdlMng, dssSfx);
            }
            dssData = (DSS_DATA *)(dssSfx + 1);
            break;
        case DSS_KIND_SND:
            dssSnd = (DSS_SND *)(dssData + 1);
            if (lpMdlMng->AnimState == 1) {
                skip = 1;
            }
            if (!skip) {
                DssPlaySnd(lpMdlMng, dssSnd);
            }
            dssData = (DSS_DATA *)(dssSnd + 1);
            break;
        case DSS_KIND_FLG:
            dssFlg = (DSS_FLG *)(dssData + 1);
            if (!skip) {
                DssPlayFlg(lpMdlMng, dssFlg);
            }
            dssData = (DSS_DATA *)(dssFlg + 1);
            break;
        }
    }
}

void DssPlay4Init(struct _mdlmng *lpMdlMng)
{
    DSS_PLAY *lpDssPlay;
    int i;
    DSS_HEAD *dssHead;
    DSS_ANIM *dssAnim;
    DSS_DATA *dssData;
    DSS_DMG *dssDmg;
    DSS_SND *dssSnd;
    DSS_SFX *dssSfx;
    DSS_FLG *dssFlg;

    for (lpDssPlay = DssPlaySt; lpDssPlay != &DssPlaySt[DSS_PLAY_MAX]; lpDssPlay++) {
        if (lpDssPlay->lpMdl == lpMdlMng) {
            break;
        }
    }
    if (lpDssPlay == &DssPlaySt[DSS_PLAY_MAX]) {
        return;
    }

    lpDssPlay->nowAnimID = 999;

    dssHead = lpMdlMng->lpMdlData->lpDss;
    dssAnim = (DSS_ANIM *)(dssHead + 1);
    for (i = 0; i < dssHead->anim_tablen; i++, dssAnim++) {
        if (dssAnim->animID == lpDssPlay->nowAnimID) {
            break;
        }
    }
    if (i == dssHead->anim_tablen) {
        return;
    }

    dssData = (DSS_DATA *)((unsigned char *)dssHead + dssAnim->data_offset);
    for (i = 0; i < dssAnim->data_num; i++) {
        switch (dssData->kind) {
        case DSS_KIND_DMG:
            dssDmg = (DSS_DMG *)(dssData + 1);
            DssPlayDmg(lpMdlMng, dssDmg);
            dssData = (DSS_DATA *)(dssDmg + 1);
            break;
        case DSS_KIND_SFX:
            dssSfx = (DSS_SFX *)(dssData + 1);
            DssPlaySfx(lpMdlMng, dssSfx);
            dssData = (DSS_DATA *)(dssSfx + 1);
            break;
        case DSS_KIND_SND:
            dssSnd = (DSS_SND *)(dssData + 1);
            DssPlaySnd(lpMdlMng, dssSnd);
            dssData = (DSS_DATA *)(dssSnd + 1);
            break;
        case DSS_KIND_FLG:
            dssFlg = (DSS_FLG *)(dssData + 1);
            DssPlayFlg(lpMdlMng, dssFlg);
            dssData = (DSS_DATA *)(dssFlg + 1);
            break;
        }
    }
}

static void DssPlaySfx(struct _mdlmng *lpMdlMng, DSS_SFX *lpDssSfx)
{
    float (*lpPos)[4];
    float (*lpDir)[4];
    unsigned short ObjectId;
    unsigned short sfxId;
    ENEPARAM *lpEnePrm = lpMdlMng->lpMdlData->lpPrm;
    DMY_POLY *lpDmyPoly;
    char comment[256];
    MAP_PARTS_INFO *lpParts;
    struct SFX_ADD_CREATE_DATA_ add_data;
    float pos[4];
    float dir[4];

    if (GameSt.GameMode == 2) {
        return;
    }

    if (lpDssSfx->dmyID == DSS_DMY_NONE) {
        lpPos = &VW;
        lpDir = &VZ;
        ObjectId = 0;
    } else {
        lpDmyPoly = GetDummyPolyData(lpMdlMng->lpMdlData, 0, lpDssSfx->dmyID);
        if (lpDmyPoly == NULL) {
            lpParts = lpMdlMng->lpParts;
            if (lpParts) {
                sprintf(comment, "マップ配置OBJ %d - \"%s\" の設定を確認してください",
                        lpParts->ModelID, lpParts->Name);
            } else {
                sprintf(comment, "");
            }
            return;
        }
        lpPos = &lpDmyPoly->Pos;
        lpDir = &lpDmyPoly->Nrm;
        ObjectId = lpDmyPoly->ObjectId;
    }

    sfxId = lpDssSfx->sfxID;
    if (!ChangeSfxId(lpMdlMng, &sfxId)) {
        return;
    }

    add_data.pCreater = lpMdlMng;
    if (lpDssSfx->noAttach) {
        sceVu0ApplyMatrix(pos, lpMdlMng->lpObjMat[ObjectId], *lpPos);
        sceVu0ApplyMatrix(dir, lpMdlMng->lpObjMat[ObjectId], *lpDir);
        SFX_Create_OnDir_Dmg2(sfxId, pos, dir, lpEnePrm ? lpEnePrm->no : 0, lpMdlMng->AttackNo,
                              &add_data);
    } else {
        SFX_Create_OnDir_Attach2(sfxId, *lpPos, *lpDir, lpMdlMng, ObjectId,
                                 lpEnePrm ? lpEnePrm->no : 0, lpMdlMng->AttackNo, &add_data);
    }
}

static void DssPlaySnd(struct _mdlmng *lpMdlMng, DSS_SND *lpDssSnd)
{
    unsigned short sndIndex = lpDssSnd->index;
    short pitch;
    short vol;
    float range;
    int rndvol;
    int rndpitch;

    if (lpDssSnd->random && rand() % 100 > lpDssSnd->random) {
        return;
    }

    range = (lpDssSnd->range == 0) ? 25.0f : (float)lpDssSnd->range;

    if (lpDssSnd->random_vol == 0) {
        vol = lpDssSnd->vol;
    } else {
        rndvol = rand() % lpDssSnd->random_vol * 2 - lpDssSnd->random_vol;
        vol = rndvol + lpDssSnd->vol;
        if (vol < 0) {
            vol = 0;
        } else if (vol > 127) {
            vol = 127;
        }
    }

    if (lpDssSnd->random_pitch == 0) {
        pitch = lpDssSnd->pitch;
    } else {
        rndpitch = rand() % lpDssSnd->random_pitch * 2 - lpDssSnd->random_pitch;
        pitch = rndpitch + lpDssSnd->pitch;
        if (pitch < -2400) {
            pitch = -2400;
        } else if (pitch > 2400) {
            pitch = 2400;
        }
    }

    ChangeFootStepSnd(lpMdlMng, &sndIndex);
    SND_Play3DPoint(sndIndex, vol, pitch, lpMdlMng->Pos, range);
}

static void DssPlayFlg(struct _mdlmng *lpMdlMng, DSS_FLG *lpDssFlg)
{
    float Alpha;
    int MdlType;

    switch (lpDssFlg->flagID) {
    case 0:
        lpMdlMng->bUseMdlLight = 1;
        lpMdlMng->LightDir[0] = lpDssFlg->value[0] / 100.0f;
        lpMdlMng->LightDir[1] = lpDssFlg->value[1] / 100.0f;
        lpMdlMng->LightDir[2] = lpDssFlg->value[2] / 100.0f;
        lpMdlMng->LightCol[0] = lpDssFlg->value[4] / 100.0f;
        lpMdlMng->LightCol[1] = lpDssFlg->value[5] / 100.0f;
        lpMdlMng->LightCol[2] = lpDssFlg->value[6] / 100.0f;
        break;
    case 1:
        lpMdlMng->bUseMdlLight = 0;
        break;
    case 2:
        lpMdlMng->bUseMdlAmbient = 1;
        lpMdlMng->AmbientCol[0] = lpDssFlg->value[0] / 100.0f;
        lpMdlMng->AmbientCol[1] = lpDssFlg->value[1] / 100.0f;
        lpMdlMng->AmbientCol[2] = lpDssFlg->value[2] / 100.0f;
        break;
    case 3:
        lpMdlMng->bUseMdlAmbient = 0;
        break;
    case 4:
        MdlType = lpMdlMng->lpMdlData->MdlType;
        if (MdlType != 1 && MdlType != 2) {
            break;
        }
        ((ENECTRL *)lpMdlMng->lpCtrlSt)->noDamage = lpDssFlg->value[0];
        break;
    case 5:
        SetBlast(0.03f, 120.0f, lpMdlMng->Pos, MdlMng[MDLMNG_MY].Pos, 40);
        break;
    case 6:
        SetChainDamage(lpMdlMng);
        break;
    case 7:
        lpMdlMng->NoSearched = lpDssFlg->value[0];
        break;
    case 8:
        Alpha = lpMdlMng->Alpha;
        if (Alpha != 1.0f) {
            Alpha += lpDssFlg->value[0] / 100.0f;
            if (Alpha > 1.0f) {
                Alpha = 1.0f;
            }
            lpMdlMng->Alpha = Alpha;
        }
        break;
    case 9:
        Alpha = lpMdlMng->Alpha;
        if (Alpha != 0.0f) {
            Alpha -= lpDssFlg->value[0] / 100.0f;
            if (Alpha < 0.0f) {
                Alpha = 0.0f;
            }
            lpMdlMng->Alpha = Alpha;
        }
        break;
    case 10:
        PadSetVib(GameSt.padport, lpDssFlg->value[0], lpDssFlg->value[1], 0, 0, 0);
        break;
    case 11:
        PadSetVib(GameSt.padport, lpDssFlg->value[0], lpDssFlg->value[1], 1, 0, 0);
        break;
    case 12:
        SetPadVibHeart();
        break;
    case 13:
        PadSetVib(GameSt.padport, lpDssFlg->value[0], 1.0f, 0, 1, 0);
        break;
    }
}

/* The footstep's sound by the kind of floor under the model. */
static void ChangeFootStepSnd(struct _mdlmng *lpMdlMng, unsigned short *sndIndex)
{
    unsigned short baseIndex;
    unsigned short difIndex;

    if (*sndIndex < 1010 || *sndIndex > 1014) {
        return;
    }
    difIndex = *sndIndex - 1010;

    if (lpMdlMng->HitFlag & 0x1000) {
        baseIndex = 1035;
    } else if (lpMdlMng->HitFlag & 0x2) {
        baseIndex = 1110;
    } else if (lpMdlMng->HitFlag & 0x4) {
        baseIndex = 1115;
    } else if (lpMdlMng->HitFlag & 0x8) {
        baseIndex = 1000;
    } else if (lpMdlMng->HitFlag & 0x10) {
        baseIndex = 1105;
    } else if (lpMdlMng->HitFlag & 0x20) {
        baseIndex = 1120;
    } else if (lpMdlMng->HitFlag & 0x40) {
        baseIndex = 1015;
    } else if (lpMdlMng->HitFlag & 0x80) {
        baseIndex = 1000;
    } else if (lpMdlMng->HitFlag & 0x100) {
        baseIndex = 1005;
    } else {
        baseIndex = 1010;
    }
    *sndIndex = difIndex + baseIndex;
}

/* The effect of the weapon in hand; 0 for an effect not to be shown. */
static int ChangeSfxId(struct _mdlmng *lpMdlMng, unsigned short *sfxIndex)
{
    unsigned short index = *sfxIndex;
    unsigned char WepId; /* derived name */

    if (index == 390 || index == 393) {
        if (((MY_CTRL *)lpMdlMng->lpCtrlSt)->func.actID == 3) {
            if (lpMdlMng->lpMdlData->MdlType == 0) {
                WepId = ((MY_CTRL *)lpMdlMng->lpCtrlSt)->WepId;
                if (WepId == 0)
                    return 0;
                index += WepId;

                *sfxIndex = index;
            }
        }
    } else if (index >= 710 && index <= 714) {
        if (lpMdlMng->lpMdlData->MdlType == 1 || lpMdlMng->lpMdlData->MdlType == 2) {
            if (((ENECTRL *)lpMdlMng->lpCtrlSt)->func.actID == ENEACT_REBIRTH) {
                return 0;
            }
        }
    }
    return 1;
}
