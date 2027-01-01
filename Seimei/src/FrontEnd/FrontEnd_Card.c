#include "FrontEnd_Card.h"
#include "Ene.h"
#include "Font.h"
#include "Game.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "Pad.h"
#include "Param.h"
#include "SfxDraw.h"
#include "Tex.h"
#include "TmpMenu.h"
#include "sce/libvu0.h"
#include "stdarg.h"
#include "sce/stddef.h"
#include "sce/stdio.h"



#define CARD_WINDOW_MAX 4      /* derived name */
#define CARD_NUM 2             /* derived name */
#define CARD_CROSSFADE_TIME 30 /* derived name */
#define CARD_BLOOD_MAX 64      /* derived name */
#define CARD_MSG_NUM 100061    /* derived name */

/* a card's state (derived names) */
enum { CARD_STABLE, CARD_BLOOD, CARD_VANISH, CARD_RELOAD, CARD_CROSSFADE, CARD_STATE_MAX };

/* the animated textures (derived names) */
#define ANIM_BLOOD 0
#define ANIM_VANISH 1
#define ANIM_RELOAD 2
#define ANIM_MAX 3

/* the fades: the game's state, the pulse, the caller's (derived names) */
enum { FADE_GAME, FADE_PULSE, FADE_USER, FADE_MAX };

/* what a fade does (derived names) */
enum { FADE_STATE_OFF, FADE_STATE_OUT, FADE_STATE_IN, FADE_STATE_ON };

#define FADE_ALPHA                                                                                 \
    (s_aFade[FADE_GAME].alpha * s_aFade[FADE_PULSE].alpha * s_aFade[FADE_USER].alpha) /* derived */

struct CARD_FUNCS_ST_ {
    void (*pActFunc)(struct CARD_WINDOW_ST_ *);
    void (*pDrawFunc)(struct CARD_WINDOW_ST_ *);
};

static void _Action(struct CARD_WINDOW_ST_ *pWnd_, float dt_);
static void _Draw(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Act_Stable(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Act_Blood(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Act_Vanish(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Act_Reload(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Act_CrossFade(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Draw_Stable(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Draw_Blood(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Draw_Vanish(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Draw_Reload(struct CARD_WINDOW_ST_ *pWnd_);
static void _CardFuncs_Draw_CrossFade(struct CARD_WINDOW_ST_ *pWnd_);
static void _DrawFont(float x_, float y_, unsigned int color_, char *szFormat, ...);
static unsigned short _GetEquipButton(unsigned short btn_);
static int _GetEquipCard(unsigned short btn_);
static TEX_MNG *_GetCardTex(int card_id_);
static TEX_MNG *_GetEquipCardTex(unsigned short btn_);
static unsigned short _GetAnimTime(int anim_);
static int _GetAnimNumH(int anim_);
static int _GetAnimNumV(int anim_);
static float _GetAnimH(int anim_);
static unsigned short _GetTexW(TEX_MNG *pTex_);
static unsigned short _GetTexH(TEX_MNG *pTex_);
static TEX_MNG *_GetButtonTex(unsigned short btn_);
static struct _mdlmng *_GetEne(unsigned short btn_);
static int _GetMaxHp(const struct _mdlmng *p_);

static const unsigned short s_aNumAnimH[ANIM_MAX] = {
#include "FrontEnd_Card/s_aNumAnimH.inc"
};
static const unsigned short s_aNumAnimV[ANIM_MAX] = {
#include "FrontEnd_Card/s_aNumAnimV.inc"
};
static const unsigned short s_aAnimTime[ANIM_MAX] = {
#include "FrontEnd_Card/s_aAnimTime.inc"
};
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static float s_aScale[2] = {0.0f};
static struct CARD_FUNCS_ST_ s_aCardFuncs[CARD_STATE_MAX] = {
    {_CardFuncs_Act_Stable, _CardFuncs_Draw_Stable},
    {_CardFuncs_Act_Blood, _CardFuncs_Draw_Blood},
    {_CardFuncs_Act_Vanish, _CardFuncs_Draw_Vanish},
    {_CardFuncs_Act_Reload, _CardFuncs_Draw_Reload},
    {_CardFuncs_Act_CrossFade, _CardFuncs_Draw_CrossFade},
};
static struct CARD_WINDOW_ST_ s_aCardWnd[CARD_WINDOW_MAX];
static struct FADEMNG_ST_ s_aFade[FADE_MAX];
static TEX_MNG *s_apButtonTex[CARD_WINDOW_MAX];
static TEX_MNG *s_pReloadTex;
static TEX_MNG *s_apBurnTex[2];
static int s_bEnableDraw;
/* how many frames an animation lasts (derived name) */
static unsigned short _GetAnimTime(int anim_)
{
    return s_aAnimTime[anim_] * (_GetAnimNumH(anim_) * _GetAnimNumV(anim_));
}
/* how many pictures an animated texture holds each way, and the height of one (derived names) */
static int _GetAnimNumH(int anim_)
{
    return s_aNumAnimH[anim_];
}
static int _GetAnimNumV(int anim_)
{
    return s_aNumAnimV[anim_];
}
static float _GetAnimH(int anim_)
{
    return 1.0f / s_aNumAnimV[anim_];
}
/* a texture's size (derived names) */
static unsigned short _GetTexW(TEX_MNG *pTex_)
{
    return 1 << pTex_->lpTm2->tex0.TW;
}
static unsigned short _GetTexH(TEX_MNG *pTex_)
{
    return 1 << pTex_->lpTm2->tex0.TH;
}
/* the picture of a button, and the enemy its card is for
   (derived names) */
static TEX_MNG *_GetButtonTex(unsigned short btn_)
{
    return s_apButtonTex[btn_];
}
static struct _mdlmng *_GetEne(unsigned short btn_)
{
    return &MdlMng[MDLMNG_EQUIP + _GetEquipButton(btn_)];
}
static int _GetMaxHp(const struct _mdlmng *p_)
{
    if (p_->bUse)
        return ((ENEPARAM *)p_->lpMdlData->lpPrm)->hp;
    return 0;
}
/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information has the records of PADDATA, which nothing left here has a variable of, and not
 * lpPadData, so a parameter or a local of the function pointed to one. Where it stood is not
 * known; the compiler's numbers leave room for it only before FECard_Initialize. It has the one
 * use that lists them; the form of the uses and the name are derived, and what the function did is
 * not known.
 */
unsigned char FECard_GetPad(PADDATA *lpPad) /* derived name */
{
    return lpPad->apress[0];
}
void FECard_Enable_Draw(int bEnable_)
{
    s_bEnableDraw = bEnable_;
}











int FECard_Initialize(void)
{
    int i;

    {
        char szFilename[16];
        int i;

        for (i = 0; i < CARD_WINDOW_MAX; i++)
        {

            sprintf(szFilename, "fe_%03d.tm2", i);


            s_apButtonTex[i] = GetTexMngByName(GetGameTexList(), szFilename);
        }
    }




    s_apBurnTex[0] = GetTexMngByName(GetGameTexList(), "moe00.tm2");
    s_apBurnTex[1] = GetTexMngByName(GetGameTexList(), "moe02.tm2");

    s_pReloadTex = GetTexMngByName(GetGameTexList(), "pero.tm2");



    {
        unsigned short aBtn[CARD_NUM] = {0, 1};
        for (i = 0; i < CARD_NUM; i++)
        {
            sceVu0CopyVector(s_aCardWnd[i].pos, VW);
            s_aCardWnd[i].frame = 0;
            s_aCardWnd[i].frame_phase = 0;
            s_aCardWnd[i].btn = aBtn[i];
            s_aCardWnd[i].state = CARD_STABLE;
            s_aCardWnd[i].num = 0;
            s_aCardWnd[i].card_id = 0;
            s_aCardWnd[i].next_card_id = 0;
            s_aCardWnd[i].pBaseTex = NULL;
            s_aCardWnd[i].pFrontTex = NULL;
            s_aCardWnd[i].pNextTex = NULL;
        }
    }


    {
        sceVu0FVECTOR pos = {470.0f, 345.0f, 0.0f, 1.0f};
        sceVu0FVECTOR offset = {-40.0f, 10.0f, 0.0f, 0.0f};
        for (i = 0; i < CARD_NUM; i++)
        {
            sceVu0CopyVector(s_aCardWnd[i].pos, pos);
            sceVu0AddVector(pos, offset, pos);
        }
    }




    s_aFade[FADE_GAME].alpha = 1.0f;
    s_aFade[FADE_GAME].alpha_min = 0.0f;
    s_aFade[FADE_GAME].alpha_max = 1.0f;
    s_aFade[FADE_GAME].alpha_spd = 1.0f;
    s_aFade[FADE_GAME].state = FADE_STATE_ON;

    s_aFade[FADE_PULSE].alpha = 1.0f;
    s_aFade[FADE_PULSE].alpha_min = 0.1f;
    s_aFade[FADE_PULSE].alpha_max = 1.0f;
    s_aFade[FADE_PULSE].alpha_spd = 0.9f;
    s_aFade[FADE_PULSE].state = FADE_STATE_ON;

    s_aFade[FADE_USER].alpha = 1.0f;
    s_aFade[FADE_USER].alpha_min = 0.0f;
    s_aFade[FADE_USER].alpha_max = 1.0f;
    s_aFade[FADE_USER].alpha_spd = 1.0f;
    s_aFade[FADE_USER].state = FADE_STATE_ON;



    s_bEnableDraw = 1;

    return 1;
}






void FECard_Action(float dt_)
{
    int i;




    FECard_SetFade(FADE_GAME, GameSt.DizzyTest == 0 && GameSt.GameMode == GAME_MODE_GAME);



    for (i = 0; i < CARD_NUM; i++)
    {
        _Action(&s_aCardWnd[i], dt_);
    }


    for (i = 0; i < FADE_MAX; i++)
    {

        if (s_aFade[i].state == FADE_STATE_IN)
        {
            s_aFade[i].alpha += dt_ * s_aFade[i].alpha_spd;
            if (s_aFade[i].alpha_max <= s_aFade[i].alpha)
            {
                s_aFade[i].alpha = s_aFade[i].alpha_max;
                s_aFade[i].state = FADE_STATE_ON;
            }
        }

        else if (s_aFade[i].state == FADE_STATE_OUT)
        {
            s_aFade[i].alpha -= dt_ * s_aFade[i].alpha_spd;

            if (s_aFade[i].alpha <= s_aFade[i].alpha_min)
            {
                s_aFade[i].alpha = s_aFade[i].alpha_min;
                s_aFade[i].state = FADE_STATE_OFF;
            }
        }
    }
}





void FECard_Draw(void)
{
    int i;
    if (!TmpMenuMng_CheckDraw(&g_TmpMenuMng))
    {



        if (s_bEnableDraw)
        {


            for (i = 0; i < CARD_NUM; i++)
            {
                _Draw(&s_aCardWnd[i]);
            } }
    }


}







static void _Action(struct CARD_WINDOW_ST_ *pWnd_, float dt_)
{
    unsigned short item_id;
    unsigned short item_num;
    MY_EQUIP *pEquip;
    if (pWnd_->state != CARD_STABLE)
    {
        pWnd_->frame += 2;
        pWnd_->frame_phase += 2;
    }


    s_aCardFuncs[pWnd_->state].pActFunc(pWnd_);


    item_id = _GetEquipCard(pWnd_->btn);
    item_num = ItemMng_GetItemNum_Direct(item_id);
    if (0 < item_num)
    {
        if (pWnd_->state == CARD_STABLE)
        {

            pWnd_->card_id = _GetEquipCard(pWnd_->btn);
            pWnd_->pBaseTex = _GetEquipCardTex(pWnd_->btn);
        }

        else
        {
            pWnd_->next_card_id = item_id;
            pWnd_->pNextTex = _GetEquipCardTex(pWnd_->btn);
        }
    }
    else
    {
        pWnd_->next_card_id = 0;
        pWnd_->pNextTex = NULL;
    }





    pEquip = GetMyEquip(&MdlMng[MDLMNG_MY], _GetEquipButton(pWnd_->btn));
    if (pEquip && pEquip->type == 1) pWnd_->num = ItemMng_GetItemNum(ITEM_TYPE_CARD, pEquip->id);
    else pWnd_->num = 0;

}

/* the card a button is equipped with; 0 when it is something else (derived name) */
static int _GetEquipCard(unsigned short btn_)
{
    int item_id = ItemMng_GetPcEquip(_GetEquipButton(btn_));

    if (ITEM_TYPE(item_id) == ITEM_TYPE_CARD)
        return item_id;
    else
        return 0;
}

/* a card's picture (derived name) */
static TEX_MNG *_GetCardTex(int card_id_)
{
    unsigned char szFilename[16];

    if (0 < card_id_)
    {
        sprintf((char *)szFilename, "me_i%05d.tm2", card_id_);
        return GetTexMngByName(GetGameTexList(), (char *)szFilename);
    }
    return NULL;
}

/* the picture of the card a button is equipped with (derived name) */
static TEX_MNG *_GetEquipCardTex(unsigned short btn_)
{
    return _GetCardTex(_GetEquipCard(btn_));
}

/* the button of the game that a card shows (derived name) */
static unsigned short _GetEquipButton(unsigned short btn_)
{
    unsigned short aBtn[3] = {1, 0, 255};

    return aBtn[btn_];
}




















static void _Draw(struct CARD_WINDOW_ST_ *pWnd_)
{

    s_aCardFuncs[pWnd_->state].pDrawFunc(pWnd_);


    if (pWnd_->pBaseTex)
    {

        u_long128 sb = SfxDraw_GetRenderStateBlock();
        SfxDraw_SetBlendType(0);
        SfxDraw_EnableZTest(0);
        SfxDraw_UseST(0);
        {


            sceVu0FVECTOR size = {20.0f, 20.0f, 1.0f, 1.0f};
            sceVu0FVECTOR offset = {-15.0f, -44.8f, 0.0f, 0.0f};
            TEX_MNG *pTex = _GetButtonTex(pWnd_->btn); /* derived name */
#ifdef VERSION_JPN
            sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA}; unsigned int font_col; char tmp[16];
#else
            sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA}; unsigned int font_col; char tmp[256];
#endif
            if (pTex)
            {
                sceVu0AddVector(offset, offset, pWnd_->pos);
                SfxDraw_SetTexture(_GetButtonTex(pWnd_->btn));
                color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
                SfxDraw_DrawSprite_Scr(offset, &size, 0.0f, &color, NULL);
            }




            font_col = (unsigned int)(127.0f * FADE_ALPHA) | 0x7f7f7f00;

















#ifdef VERSION_JPN
            sprintf(tmp, "%2d", pWnd_->num);
#else
            FsFontReplaceText(tmp, KnMsgMng_GetMsgStr(CARD_MSG_NUM), (char *)pWnd_->num);
#endif
            _DrawFont(pWnd_->pos[0] - 20.0f, 45.0f + pWnd_->pos[1], font_col, tmp);
        }
























        SfxDraw_SetRenderStateBlock(sb);
    }
}






void FECard_StartVanish(unsigned short btn_)
{ unsigned short item_id; unsigned short item_num;
    if (s_aCardWnd[btn_].pBaseTex)
    {
        s_aCardWnd[btn_].frame = 0;
        s_aCardWnd[btn_].frame_phase = 0;
        s_aCardWnd[btn_].state = CARD_BLOOD;
    }



    item_id = ItemMng_GetPcEquip(_GetEquipButton(btn_));



    item_num = ItemMng_GetItemNum_Direct(item_id);

    if (item_num == 0)
    {
        s_aCardWnd[btn_].next_card_id = 0;
        s_aCardWnd[btn_].pNextTex = NULL;
    }


}







void FECard_SetFade(unsigned char fade_, int bAppear_)
{
    s_aFade[fade_].state = bAppear_ ? FADE_STATE_IN : FADE_STATE_OUT;
}














static void _CardFuncs_Act_Stable(struct CARD_WINDOW_ST_ *pWnd_) {}




static void _CardFuncs_Act_Blood(struct CARD_WINDOW_ST_ *pWnd_)
{

    struct _mdlmng *lpEne = _GetEne(pWnd_->btn);
    int bCharType = 0;










    if (lpEne->bUse)
    {

        bCharType = ((ENEPARAM *)lpEne->lpMdlData->lpPrm)->no != 8;
    }



    if (bCharType)
    {
        pWnd_->frame_phase = CARD_BLOOD_MAX * (1.0f - (float)lpEne->Hp / _GetMaxHp(lpEne));
    }


    if (CARD_BLOOD_MAX <= pWnd_->frame_phase)
    {
        pWnd_->frame_phase = 0;
        pWnd_->state++;
    }
}




static void _CardFuncs_Act_Vanish(struct CARD_WINDOW_ST_ *pWnd_)
{
    if (_GetAnimTime(ANIM_VANISH) <= pWnd_->frame_phase)
    {
        pWnd_->frame_phase = 0;


        pWnd_->card_id = pWnd_->next_card_id;
        pWnd_->pBaseTex = pWnd_->pNextTex;
        pWnd_->next_card_id = 0;
        pWnd_->pNextTex = NULL;


        if (pWnd_->pBaseTex)
        {
            pWnd_->state++;
        }
        else
        {
            pWnd_->frame = 0;
            pWnd_->frame_phase = 0;
            pWnd_->state = CARD_STABLE;
        }
    }
}





static void _CardFuncs_Act_Reload(struct CARD_WINDOW_ST_ *pWnd_)
{
    if (_GetAnimTime(ANIM_RELOAD) <= pWnd_->frame_phase)
    {
        pWnd_->frame_phase = 0;
        pWnd_->state++;
    }
}




static void _CardFuncs_Act_CrossFade(struct CARD_WINDOW_ST_ *pWnd_)
{
    if (CARD_CROSSFADE_TIME <= pWnd_->frame_phase)
    {
        pWnd_->frame = 0;
        pWnd_->frame_phase = 0;
        pWnd_->state = CARD_STABLE;
    }
}






static void _CardFuncs_Draw_Stable(struct CARD_WINDOW_ST_ *pWnd_)
{
    u_long128 sb = SfxDraw_GetRenderStateBlock();


    if (pWnd_->pBaseTex)
    {




        SfxDraw_SetBlendType(0);
        SfxDraw_EnableZTest(0);
        SfxDraw_UseST(0);
        SfxDraw_SetTexture(pWnd_->pBaseTex);
        {


            sceVu0FVECTOR size = {80.0f, 40.0f, 1.0f, 1.0f};
            sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};
            color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
            SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, PI / 2.0f, &color, NULL);
        }


        SfxDraw_SetRenderStateBlock(sb); }
}




static void _CardFuncs_Draw_Blood(struct CARD_WINDOW_ST_ *pWnd_)
{
    u_long128 sb = SfxDraw_GetRenderStateBlock();


    _CardFuncs_Draw_Stable(pWnd_);


    SfxDraw_EnableZTest(0);
    SfxDraw_SetBlendType(2);
    SfxDraw_UseST(1);
    SfxDraw_SetTexture(s_apBurnTex[0]);
    {


        float aAnimSizeH[2] = {1.0f / s_aNumAnimH[ANIM_BLOOD], 1.0f / s_aNumAnimH[ANIM_VANISH]};
        float aAnimSizeV[2] = {1.0f / s_aNumAnimV[ANIM_BLOOD], 1.0f / s_aNumAnimV[ANIM_VANISH]};
        sceVu0FVECTOR size = {42.0f, 82.0f, 1.0f, 1.0f};
        int anim_no = pWnd_->frame_phase / s_aAnimTime[ANIM_BLOOD] % (_GetAnimNumH(ANIM_BLOOD) * _GetAnimNumV(ANIM_BLOOD));
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};
        sceVu0FVECTOR st;

        st[0] = 1.0f / s_aNumAnimH[ANIM_BLOOD] * (anim_no % _GetAnimNumH(ANIM_BLOOD));
        st[1] = _GetAnimH(ANIM_BLOOD) * (anim_no / _GetAnimNumH(ANIM_BLOOD));
        st[2] = st[0] + 1.0f / s_aNumAnimH[ANIM_BLOOD];
        st[3] = st[1] + _GetAnimH(ANIM_BLOOD);

        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, 0.0f, &color, &st);
    }


    SfxDraw_SetRenderStateBlock(sb);
}




static void _CardFuncs_Draw_Vanish(struct CARD_WINDOW_ST_ *pWnd_)
{

    u_long128 sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_SetBlendType(0);
    SfxDraw_EnableZTest(0);
    SfxDraw_UseST(0);
    SfxDraw_SetTexture(pWnd_->pBaseTex);
    {


        sceVu0FVECTOR size = {80.0f, 40.0f, 1.0f, 1.0f};
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, 1.0f}; float alpha;
        alpha = 1.0f - 2.0f * pWnd_->frame_phase / _GetAnimTime(ANIM_VANISH);
        if (alpha < 0.0f) alpha = 0.0f;
        color[3] = alpha * FADE_ALPHA;
        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, PI / 2.0f, &color, NULL);
    }


    SfxDraw_SetBlendType(2);
    SfxDraw_UseST(1);
    SfxDraw_SetTexture(s_apBurnTex[0]);
    {


        float aAnimSizeH[2] = {1.0f / s_aNumAnimH[ANIM_BLOOD], 1.0f / s_aNumAnimH[ANIM_VANISH]};
        float aAnimSizeV[2] = {1.0f / s_aNumAnimV[ANIM_BLOOD], 1.0f / s_aNumAnimV[ANIM_VANISH]};
        sceVu0FVECTOR size = {42.0f, 82.0f, 1.0f, 1.0f};
        int anim_no = (_GetAnimNumH(ANIM_BLOOD) * _GetAnimNumV(ANIM_VANISH)) - 1;
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};
        sceVu0FVECTOR st;
        float alpha;


        alpha = 1.0f - 2.0f * pWnd_->frame_phase / _GetAnimTime(ANIM_VANISH);
        if (alpha < 0.0f) alpha = 0.0f;
        color[3] *= alpha;




        st[0] = 1.0f / s_aNumAnimH[ANIM_BLOOD] * (anim_no % _GetAnimNumH(ANIM_BLOOD));
        st[1] = _GetAnimH(ANIM_BLOOD) * (anim_no / _GetAnimNumH(ANIM_BLOOD));
        st[2] = st[0] + 1.0f / s_aNumAnimH[ANIM_BLOOD];
        st[3] = st[1] + _GetAnimH(ANIM_BLOOD);



        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, 0.0f, &color, &st);
    }


    SfxDraw_SetBlendType(0);
    SfxDraw_SetTexture(s_apBurnTex[1]);
    SfxDraw_UseST(0);
    {


        float aAnimSizeH[2] = {1.0f / s_aNumAnimH[ANIM_BLOOD], 1.0f / s_aNumAnimH[ANIM_VANISH]};
        float aAnimSizeV[2] = {1.0f / s_aNumAnimV[ANIM_BLOOD], 1.0f / s_aNumAnimV[ANIM_VANISH]};
        sceVu0FVECTOR size = {80.0f, 160.0f, 1.0f, 1.0f};
        int anim_no = pWnd_->frame_phase / s_aAnimTime[ANIM_VANISH] % (s_aNumAnimH[ANIM_VANISH] * s_aNumAnimV[ANIM_VANISH]);
        sceVu0FVECTOR st = {aAnimSizeH[1] * (anim_no % s_aNumAnimH[ANIM_VANISH]),
                            aAnimSizeV[1] * (anim_no / s_aNumAnimH[ANIM_VANISH]),
                            aAnimSizeH[1] + aAnimSizeH[1] * (anim_no % s_aNumAnimH[ANIM_VANISH]),
                            aAnimSizeV[0] + aAnimSizeV[1] * (anim_no / s_aNumAnimH[ANIM_VANISH])};
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};
        st[0] *= _GetTexW(s_apBurnTex[1]);
        st[2] *= _GetTexW(s_apBurnTex[1]);
        st[1] *= _GetTexH(s_apBurnTex[1]);
        st[3] *= _GetTexH(s_apBurnTex[1]);

        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, 0.0f, &color, &st);
    }


    SfxDraw_SetRenderStateBlock(sb);
}




static void _CardFuncs_Draw_Reload(struct CARD_WINDOW_ST_ *pWnd_)
{

    u_long128 sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_SetBlendType(0);
    SfxDraw_EnableZTest(0);
    SfxDraw_UseST(0);
    SfxDraw_SetTexture(pWnd_->pBaseTex);
    {





        sceVu0FVECTOR size = {40.0f, 80.0f, 1.0f, 1.0f};
        int anim_no = pWnd_->frame_phase / s_aAnimTime[ANIM_RELOAD] % (s_aNumAnimH[ANIM_RELOAD] * s_aNumAnimV[ANIM_RELOAD]);
        unsigned short w = _GetTexW(s_pReloadTex); /* derived name */
        unsigned short h = _GetTexH(s_pReloadTex); /* derived name */
        sceVu0FVECTOR st = {w * (anim_no % s_aNumAnimH[ANIM_RELOAD]) / s_aNumAnimH[ANIM_RELOAD], h * (anim_no / s_aNumAnimH[ANIM_RELOAD]) / s_aNumAnimV[ANIM_RELOAD], w / s_aNumAnimH[ANIM_RELOAD] + w * (anim_no % s_aNumAnimH[ANIM_RELOAD]) / s_aNumAnimH[ANIM_RELOAD],
            h / s_aNumAnimV[ANIM_RELOAD] +
            h * (anim_no / s_aNumAnimH[ANIM_RELOAD]) /
            s_aNumAnimV[ANIM_RELOAD]};
        u_long128 sb2 = SfxDraw_GetRenderStateBlock();
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};

        SfxDraw_SetBlendType(0);

        SfxDraw_UseST(0);
        SfxDraw_SetTexture(s_pReloadTex);
        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, 0.0f, &color, &st);

        SfxDraw_SetRenderStateBlock(sb2);
    }



    SfxDraw_SetRenderStateBlock(sb);
}




static void _CardFuncs_Draw_CrossFade(struct CARD_WINDOW_ST_ *pWnd_)
{
    u_long128 sb = SfxDraw_GetRenderStateBlock();


    SfxDraw_SetBlendType(0);
    SfxDraw_EnableZTest(0);
    SfxDraw_UseST(0);
    SfxDraw_SetTexture(pWnd_->pBaseTex);
    {


        sceVu0FVECTOR size = {80.0f, 40.0f, 1.0f, 1.0f};
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};
        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, PI / 2.0f, &color, NULL);
    }


    SfxDraw_SetBlendType(0);
    SfxDraw_UseST(0);
    SfxDraw_SetTexture(s_pReloadTex);
    {


        sceVu0FVECTOR size = {40.0f, 80.0f, 1.0f, 1.0f};
        int anim_no = 15;
        unsigned short w = _GetTexW(s_pReloadTex); /* derived name */
        unsigned short h = _GetTexH(s_pReloadTex); /* derived name */
        sceVu0FVECTOR st = {w * (anim_no % s_aNumAnimH[ANIM_RELOAD]) / s_aNumAnimH[ANIM_RELOAD], h * (anim_no / s_aNumAnimH[ANIM_RELOAD]) / s_aNumAnimV[ANIM_RELOAD], w / s_aNumAnimH[ANIM_RELOAD] + w * (anim_no % s_aNumAnimH[ANIM_RELOAD]) / s_aNumAnimH[ANIM_RELOAD],
            h / s_aNumAnimV[ANIM_RELOAD] +
            h * (anim_no / s_aNumAnimH[ANIM_RELOAD]) /
            s_aNumAnimV[ANIM_RELOAD]};
        sceVu0FVECTOR color = {1.0f, 1.0f, 1.0f, FADE_ALPHA};
        float alpha;
        alpha = s_aFade[FADE_GAME].alpha * (CARD_CROSSFADE_TIME - pWnd_->frame_phase) / CARD_CROSSFADE_TIME;
        if (alpha < 0.0f) alpha = 0.0f;
        color[3] *= alpha;



        color[0] = color[1] = color[2] = 1.0f + GameSt.Brightness / 128.0f;
        SfxDraw_DrawSprite_Scr(pWnd_->pos, &size, 0.0f, &color, &st);
    }


    SfxDraw_SetRenderStateBlock(sb);
}






void FECard_CancelVanish(unsigned short btn_)
{
    s_aCardWnd[btn_].frame = 0;
    s_aCardWnd[btn_].frame_phase = 0;
    s_aCardWnd[btn_].btn = btn_;
    s_aCardWnd[btn_].state = CARD_STABLE;
    s_aCardWnd[btn_].num = 0;
    s_aCardWnd[btn_].card_id = 0;
    s_aCardWnd[btn_].next_card_id = 0;
    s_aCardWnd[btn_].pBaseTex = NULL;
    s_aCardWnd[btn_].pFrontTex = NULL;
    s_aCardWnd[btn_].pNextTex = NULL;
}

void FECard_CancelVannishAll(void)
{
    int i;




    for (i = 0; i < CARD_WINDOW_MAX; i++)
    {
        FECard_CancelVanish(i);
    }
}









static void _DrawFont(float x_, float y_, unsigned int color_, char *szFormat, ...)
{
    char tmp[512];
    va_list vlist;


    va_start(vlist, szFormat);
    if (szFormat)
    {

#ifdef VERSION_JPN
        vsnprintf(tmp, sizeof(tmp), szFormat, vlist);
#else
        FsFontReplaceText(tmp, szFormat, vlist);
#endif
        tmp[sizeof(tmp) - 1] = 0;



#ifndef VERSION_JPN
        tmp[sizeof(tmp) - 2] = 0;
#endif
    }
    else
    {
        tmp[0] = 0;
    }




    SetFontColorRGBA(color_);
    FontDrawBegin(0);
    FontPrintXY(x_, y_, tmp);
    FontDrawEnd();
    SetLastFontColor();

}
