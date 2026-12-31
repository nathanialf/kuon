#include "SfxDomanString.h"
#include "DrawMng.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "MyDamage.h"
#include "Param.h"
#include "Sfx.h"
#include "SfxCommon.h"
#include "SfxDraw.h"
#include "Tex.h"
#include "sce/libvu0.h"
#include "sce/stdio.h"
#include "sce/string.h"

/* TexEffect.c */
unsigned int *MakeCircleTexture(unsigned int *lpCurDMA, unsigned char *FileName, float Scale);

/* derived names */
#define TEX_FILE "ito.tm2"
#define HIT_CHAR_NUM 3
#define CHAR_TOP 160 /* MdlMng's first character and the end of them */
#define CHAR_END 219

/*
 * derived names. PLATE_SIZE is a typed constant, not a macro: the sums SfxDomanString_Draw makes
 * with it show the type, and CENTER below is one too (it stands in .rodata).
 */
static const float PLATE_SIZE = 4.55f; /* half the side of the plate */
static const float CIRCLE_SIZE = 4.0f; /* the circle's radius at the end */

enum { PHASE_EXPAND, PHASE_FADE };

/* derived: the line table gives each expansion one source line */
#define SFX_SCALE_MATRIX(mrx, scale)                                                               \
    {                                                                                              \
        sceVu0UnitMatrix(mrx);                                                                     \
        (mrx)[0][0] = scale;                                                                       \
        (mrx)[1][1] = scale;                                                                       \
        (mrx)[2][2] = scale;                                                                       \
    }

/* derived name */
#define SET_ST(vert, s, t)                                                                         \
    {                                                                                              \
        (vert).stq[0] = s;                                                                         \
        (vert).stq[1] = t;                                                                         \
    }

struct VERT_ST_ {
    float stq[3];      /* 0 */
    unsigned int rgba; /* 12 */
    float pos[4];      /* 16 */
};

/*
 * derived name. The image has s_apHitChar on 16 bytes, and the compiler puts an array of pointers
 * there only when the type pointed to is a typedef with this alignment.
 */
typedef struct _mdlmng MDLMNG __attribute__((aligned(16)));

static struct VERT_ST_ s_stage_mdl[4];
static sceVu0FVECTOR s_pos;
static MDLMNG *s_apHitChar[HIT_CHAR_NUM];
static const sceVu0FVECTOR CENTER = {-195.007f, -1.0f, -226.995f, 1.0f};
static unsigned short s_aIdx[4] = {0, 1, 2, 3};
static unsigned short s_fvf = 11;
static float s_azim;
static unsigned short s_dmg_id;
static float s_max_time;
static float s_curr_time;
static int s_bAct;
static int s_phase;

static void _SetPlateVert(struct VERT_ST_ *aVert_);

void SfxDomanString_SetPos(float *pos_)
{
    sceVu0CopyVector(s_pos, pos_);
}

void SfxDomanString_SetAzim(float azim_)
{
    s_azim = azim_;
}

void SfxDomanString_Start(float max_time_, unsigned short dmg_id_)
{
    s_max_time = max_time_;
    s_curr_time = 0.0f;
    s_bAct = 1;
    s_phase = PHASE_EXPAND;
    s_dmg_id = dmg_id_;

    s_apHitChar[0] = 0;
    s_apHitChar[1] = 0;
    s_apHitChar[2] = 0;
}

void SfxDomanString_Init(void)
{
    s_max_time = 0.0f;
    s_curr_time = 0.0f;
    s_bAct = 0;
}

static int IsPlayer(const struct _mdlmng *pChar) /* derived name */
{
    return pChar->lpMdlData->MdlType == 0 && pChar->TeamNo == 0;
}

/* from the middle of the circle */
static float GetDistToChar(struct _mdlmng *pChar) /* derived name */
{
    return Math_GetDist(s_pos, pChar->Pos);
}

void SfxDomanString_Act(float dt_)
{
    int i;
    struct _mdlmng *pChar;
    int bHit;
    DAMAGE_PARAM dmg_prm;
    float dist; /* derived name */

    if (!s_bAct) {
        return;
    }

    switch (s_phase) {
    case PHASE_EXPAND:
        if (s_max_time <= s_curr_time) {
            s_max_time = 1.0f;
            s_curr_time = 0.0f;
            s_phase++;
            return;
        }

        for (pChar = &MdlMng[CHAR_TOP]; pChar != &MdlMng[CHAR_END]; pChar++) {
            bHit = 0;

            if (pChar->TeamNo == 1 || !pChar->bUse) {
                continue;
            }
            if (!(IsPlayer(pChar) ? CheckMyDamage(pChar, 0) : CheckEneDamage(pChar))) {
                continue;
            }

            for (i = 0; i < HIT_CHAR_NUM; i++) {
                if (s_apHitChar[i] == pChar) {
                    bHit = 1;
                    break;
                }
            }
            if (bHit) {
                continue;
            }

            dist = GetDistToChar(pChar);
            if (CIRCLE_SIZE * (s_curr_time / s_max_time) < dist) {
                continue;
            }

            if (s_dmg_id) {
                sceVu0CopyVector(dmg_prm.DmgPos, s_pos);
                dmg_prm.lpTarget = pChar;
                dmg_prm.lpMasterPrm = GetEneParam(s_dmg_id, 1);
                dmg_prm.TeamNo = 1;
                dmg_prm.AttackNo = 0;
                dmg_prm.PauseTime = 0;
                dmg_prm.bFinish = 0;
                dmg_prm.PowerScl = 1.0f;

                if (IsPlayer(pChar)) {
                    if (!CheckP030Counter(&dmg_prm, 0)) {
                        SetMyDamageProc(&dmg_prm);
                    }
                } else {
                    SetEneDamageProc(&dmg_prm);
                }
            }

            SFX_Create_OnAng(458, pChar->Pos, pChar->Ang);
            for (i = 0; i < HIT_CHAR_NUM; i++) {
                if (!s_apHitChar[i]) {
                    s_apHitChar[i] = pChar;
                    break;
                }
            }
        }
        break;

    case PHASE_FADE:
        if (s_max_time <= s_curr_time) {
            s_bAct = 0;
            return;
        }
        break;
    }

    s_curr_time += dt_;
}

void SfxDomanString_Draw(void)
{
    int i;
    float aW[4];
    sceVu0FMATRIX mPlate;
    sceVu0FMATRIX mLocToScr;
    sceVu0FVECTOR st;
    sceVu0FMATRIX mPlate2PC;
    sceVu0FMATRIX mInvPC;
    sceVu0FMATRIX mPC;
    sceVu0FMATRIX mScl;
    float ratio;
    u_long128 sb;
    TEX_MNG *pTex;
    char msg[32];

    if (!s_bAct) {
        return;
    }

    {
        static float test;
        static float test1 = 0.5f;
        static float size = 0.15f;

        sceVu0CopyMatrix(mPlate, MRX1);
        sceVu0CopyVector(mPlate[3], (float *)CENTER);

        _SetPlateVert(s_stage_mdl);

        /* The plate on the screen. */
        SFX_MUL_MATRIX(mLocToScr, lpDrawMng->wsMat, mPlate);

        for (i = 0; i < 4; i++) {
            sceVu0ApplyMatrix(s_stage_mdl[i].pos, mLocToScr, s_stage_mdl[i].pos);
            aW[i] = s_stage_mdl[i].pos[3];
            sceVu0ScaleVector(s_stage_mdl[i].pos, s_stage_mdl[i].pos, 1.0f / s_stage_mdl[i].pos[3]);
        }

        /* The circle's place on the plate gives the texture coordinates. */
        sceVu0RotMatrixY(mPC, MRX1, NORMALIZE_ANGLE(s_azim));
        sceVu0CopyVector(mPC[3], s_pos);
        SFX_SCALE_MATRIX(mScl, size);
        SFX_MUL_MATRIX(mPC, mPC, mScl);
        sceVu0InversMatrix(mInvPC, mPC);
        SFX_MUL_MATRIX(mPlate2PC, mInvPC, mPlate);

        sceVu0ApplyMatrix(st, mPlate2PC,
                          (float[4]){-(PLATE_SIZE + test), 0.0f, PLATE_SIZE + test, 1.0f});
        s_stage_mdl[0].stq[0] = st[0] + test1;
        s_stage_mdl[0].stq[1] = st[2] + test1;
        sceVu0ApplyMatrix(st, mPlate2PC,
                          (float[4]){PLATE_SIZE + test, 0.0f, PLATE_SIZE + test, 1.0f});
        s_stage_mdl[1].stq[0] = st[0] + test1;
        s_stage_mdl[1].stq[1] = st[2] + test1;
        sceVu0ApplyMatrix(st, mPlate2PC,
                          (float[4]){-(PLATE_SIZE + test), 0.0f, -(PLATE_SIZE + test), 1.0f});
        s_stage_mdl[2].stq[0] = st[0] + test1;
        s_stage_mdl[2].stq[1] = st[2] + test1;
        sceVu0ApplyMatrix(st, mPlate2PC,
                          (float[4]){PLATE_SIZE + test, 0.0f, -(PLATE_SIZE + test), 1.0f});
        s_stage_mdl[3].stq[0] = st[0] + test1;
        s_stage_mdl[3].stq[1] = st[2] + test1;
    }

    for (i = 0; i < 4; i++) {
        s_stage_mdl[i].stq[0] /= aW[i];
        s_stage_mdl[i].stq[1] /= aW[i];
        s_stage_mdl[i].stq[2] = 1.0f / aW[i];
    }

    for (i = 0; i < 4; i++) {
        switch (s_phase) {
        case PHASE_EXPAND:
            s_stage_mdl[i].rgba = 0x80808080;
            break;

        case PHASE_FADE:
            if (s_max_time <= s_curr_time) {
                s_stage_mdl[i].rgba = 0x80808000;
            } else {
                s_stage_mdl[i].rgba =
                    0x80808000 + (unsigned int)(128.0f - 128.0f * (s_curr_time / s_max_time));
            }
            break;
        }
    }

    pTex = GetTexMngByName(0, TEX_FILE);
    if (!pTex) {
        sprintf(msg, "%s not found", TEX_FILE);
        SFXDBG_SET_MSG(0, msg, 350);
        return;
    }

    switch (s_phase) {
    case PHASE_EXPAND:
        ratio = s_curr_time / s_max_time;
        break;

    case PHASE_FADE:
        ratio = 1.0f;
        break;
    }

    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_SetPrimitiveType(4);
    SfxDraw_SetBlendType(1);
    SfxDraw_SetTexWrapMode(1);
    SfxDraw_UseST(1);

    lpMdlPacketMem = MakeCircleTexture(lpMdlPacketMem, (unsigned char *)TEX_FILE, ratio);
    SfxDraw_SetTexture_NoLoad(pTex);
    SfxDraw_DrawIndexedPrimitive3(s_fvf, s_stage_mdl, s_aIdx, 4);

    SfxDraw_SetRenderStateBlock(sb);
}

static void _SetPlateVert(struct VERT_ST_ *aVert_)
{
    SFX_SET_VECTOR(aVert_[0].pos, -PLATE_SIZE, 0.0f, PLATE_SIZE, 1.0f);
    SFX_SET_VECTOR(aVert_[1].pos, PLATE_SIZE, 0.0f, PLATE_SIZE, 1.0f);
    SFX_SET_VECTOR(aVert_[2].pos, -PLATE_SIZE, 0.0f, -PLATE_SIZE, 1.0f);
    SFX_SET_VECTOR(aVert_[3].pos, PLATE_SIZE, 0.0f, -PLATE_SIZE, 1.0f);

    aVert_[0].rgba = 0x80808080;
    aVert_[1].rgba = 0x80808080;
    aVert_[2].rgba = 0x80808080;
    aVert_[3].rgba = 0x80808080;

    SET_ST(aVert_[0], 0.0f, 0.0f);
    SET_ST(aVert_[1], 1.0f, 0.0f);
    SET_ST(aVert_[2], 0.0f, 1.0f);
    SET_ST(aVert_[3], 1.0f, 1.0f);
}
