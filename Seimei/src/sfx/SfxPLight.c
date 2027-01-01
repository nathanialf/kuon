#include "SfxPLight.h"
#include "Main.h"
#include "MathUtil.h"
#include "PointLight.h"
#include "SfxCommon.h"
#include "StaticList.h"
#include "sce/libvu0.h"
#include "sce/string.h"

#define SFXPLIGHT_NUM 8       /* derived name */
#define SFXPLIGHT_NONE 0xFFFF /* derived name */

struct BLINK_ST_ {
    float freq;       /* 0 */
    float range;      /* 4 */
    float progress;   /* 8 */
    float prev_ratio; /* 12 */
    float next_ratio; /* 16 */
    char dmy[12];     /* 20 */
};

struct WIND_ST_ {
    float val_target;       /* 0 */
    float val_curr;         /* 4 */
    float recover;          /* 8 */
    float response;         /* 12 */
    sceVu0FVECTOR last_pos; /* 16 */
};

struct PLIGHT_ST_ {
    sceVu0FVECTOR pos;  /* 0 */
    sceVu0FVECTOR rgba; /* 16 */
    float curr_fade;    /* 32 */
    float init_fade;    /* 36 */
    float range;        /* 40 */
    float dimmer;       /* 44 */
    int plight_id;      /* 48 */

    struct {
        char bEnableBlink : 1;
        char bEnableWind : 1;
        char bDeleting : 1;
        char bDisable : 1;
        char bDisableShadow : 1;
    } flag; /* 52 */

    char dmy[11];           /* 53 */
    struct BLINK_ST_ blink; /* 64 */
    struct WIND_ST_ wind;   /* 96 */
};

/* Blast.c */
void *GetFirstBlastDir(void);

static char s_data_buff[SFXPLIGHT_NUM * sizeof(struct PLIGHT_ST_)];
static void *s_pObjList = 0;

static float RandRange(float min, float max) /* derived name */
{
    return min + (max - min) * (1.0f / 65535.0f * (SfxCalc_RandU32() & 0xFFFF));
}







































void SfxPLight_Initialize(void)
{

    s_pObjList = SList_Init(s_data_buff, sizeof(s_data_buff), sizeof(struct PLIGHT_ST_));

}









unsigned short SfxPLight_Create(float fade_time_)
{ int free_id; unsigned short hElem; struct PLIGHT_ST_ *pObj;
    free_id = GetFreePointLightIndex();
    if (free_id == -1) { return SFXPLIGHT_NONE; }


    hElem = SList_PushFront(s_pObjList, 0);
    if (hElem == SFXPLIGHT_NONE) { return SFXPLIGHT_NONE; }



    pObj = SList_GetElemPtr(s_pObjList, hElem);
    SFX_SET_VECTOR(pObj->pos, 0.0f, 0.0f, 0.0f, 1.0f);
    SFX_SET_VECTOR(pObj->rgba, 0.0f, 0.0f, 0.0f, 1.0f);
    pObj->curr_fade = fade_time_;
    pObj->init_fade = fade_time_;
    pObj->range = 1.0f;
    pObj->dimmer = 1.0f;
    pObj->plight_id = free_id;

    memset(&pObj->blink, 0, sizeof(struct BLINK_ST_));


    pObj->wind.val_target = 1.0f;
    pObj->wind.val_curr = 1.0f;
    pObj->wind.recover = 1.0f;
    pObj->wind.response = 1.0f;
    sceVu0CopyVector(pObj->wind.last_pos, V0);

    SetPointLightOn(free_id, pObj->pos, pObj->range);


    return hElem;

}









int SfxPLight_Delete(unsigned short hSfxPLight_, float fade_time_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    if (0.0f < fade_time_)
    {
        pObj->curr_fade = fade_time_;
        pObj->init_fade = fade_time_;
        pObj->flag.bDeleting = 1;
        return 1;
    }


    SetPointLightOff(pObj->plight_id);
    memset(pObj, 0, sizeof(struct PLIGHT_ST_));
    return SList_Delete(s_pObjList, hSfxPLight_);


}







void SfxPLight_DeleteAll(void)
{
    unsigned short hElem = SList_GetFrontElem(s_pObjList); struct PLIGHT_ST_ *pObj; unsigned short hNextElem;
    while (hElem != SFXPLIGHT_NONE)
    {
        pObj = SList_GetElemPtr(s_pObjList, hElem);
        hNextElem = SList_GetNextElem(s_pObjList, hElem);

        SetPointLightOff(pObj->plight_id);
        memset(pObj, 0, sizeof(struct PLIGHT_ST_));
        SList_Delete(s_pObjList, hElem);

        hElem = hNextElem;
    }
}

static void _ApplyBlink(struct PLIGHT_ST_ *pPLight_, float dt_, float *pColor_) /* derived name */
{
    float ratio;
    float value;

    if (pPLight_->blink.freq <= pPLight_->blink.progress)
    {
        pPLight_->blink.progress = 0.0f;
        pPLight_->blink.prev_ratio = pPLight_->blink.next_ratio;
        pPLight_->blink.next_ratio = RandRange(1.0f - pPLight_->blink.range, 1.0f);
    }
    else
    {
        pPLight_->blink.progress += dt_;
    }

    ratio = pPLight_->blink.progress / pPLight_->blink.freq;
    if (1.0f < ratio)
    {
        ratio = 1.0f;
    }

    value = pPLight_->blink.next_ratio * ratio + pPLight_->blink.prev_ratio * (1.0f - ratio);
    pColor_[0] *= value;
    pColor_[1] *= value;
    pColor_[2] *= value;
    pColor_[3] = 1.0f;
}



















/* A light that moves fast is blown down, and one near a blast is blown out. */
static void _ApplyWind(struct PLIGHT_ST_ *pPLight_, float dt_, sceVu0FVECTOR *pColor_)
{
    sceVu0FVECTOR move; /* derived name; .debug has no local here, so not a scalar */
    static float max_len = 3.5f;




    pPLight_->wind.val_target += pPLight_->wind.recover * dt_;

    if (1.0f < pPLight_->wind.val_target) { pPLight_->wind.val_target = 1.0f; }




    move[0] = Math_GetDist(pPLight_->pos, pPLight_->wind.last_pos);
    pPLight_->wind.val_target = 1.0f - move[0] * (1.0f / dt_) / max_len;

    if (pPLight_->wind.val_target < 0.0f) { pPLight_->wind.val_target = 0.0f; }




    if (GetFirstBlastDir() != 0)
    {

        pPLight_->wind.val_target = 0.0f;
        pPLight_->wind.val_curr = 0.0f;
    }


    else
    {
        pPLight_->wind.val_curr +=
            dt_ * (pPLight_->wind.response * (pPLight_->wind.val_target - pPLight_->wind.val_curr));
        if (pPLight_->wind.val_curr < 0.0f) { pPLight_->wind.val_curr = 0.0f; }
        if (1.0f < pPLight_->wind.val_curr) { pPLight_->wind.val_curr = 1.0f; }
    }



    sceVu0CopyVector(pPLight_->wind.last_pos, pPLight_->pos);




    (*pColor_)[0] *= pPLight_->wind.val_curr;
    (*pColor_)[1] *= pPLight_->wind.val_curr;
    (*pColor_)[2] *= pPLight_->wind.val_curr;
    (*pColor_)[3] = 1.0f;




    GameSt.AmbRate = pPLight_->wind.val_curr;

}






void SfxPLight_ActionAll(float dt_)
{
    unsigned short hElem = SList_GetFrontElem(s_pObjList); struct PLIGHT_ST_ *pObj; unsigned short hNextElem; sceVu0FVECTOR rgba; float ratio;
    while (hElem != SFXPLIGHT_NONE)
    {
        pObj = SList_GetElemPtr(s_pObjList, hElem);
        hNextElem = SList_GetNextElem(s_pObjList, hElem);


        if (pObj->flag.bDisable)
        {

            SFX_SET_VECTOR(rgba, 0.0f, 0.0f, 0.0f, 0.0f);
        }

        else
        {
            sceVu0CopyVector(rgba, pObj->rgba);


            if (0.0f < pObj->init_fade)
            {
                pObj->curr_fade -= dt_;
                if (pObj->curr_fade < 0.0f)
                {

                    if (pObj->flag.bDeleting)
                    {
                        SetPointLightOff(pObj->plight_id);
                        memset(pObj, 0, sizeof(struct PLIGHT_ST_));
                        SList_Delete(s_pObjList, hElem);
                    }
                }
                else
                {
                    ratio = pObj->curr_fade / pObj->init_fade;
                    if (pObj->flag.bDeleting) { sceVu0ScaleVector(rgba, rgba, ratio); }
                    else { sceVu0ScaleVector(rgba, rgba, 1.0f - ratio); }
                }
            }


            if (pObj->flag.bEnableBlink)
            {
                _ApplyBlink(pObj, dt_, rgba);
            }


            if (pObj->flag.bEnableWind)
            {
                _ApplyWind(pObj, dt_, &rgba);
            }
        }


        UpdatePointLightColor(pObj->plight_id, rgba);

        hElem = hNextElem;
    }
}









int SfxPLight_SetPos(unsigned short hSfxPLight_, float *vPos_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    sceVu0CopyVector(pObj->pos, vPos_);
    return UpdatePointLightPos(pObj->plight_id, vPos_);

}









int SfxPLight_SetRadius(unsigned short hSfxPLight_, float radius_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->range = radius_;
    return UpdatePointLightRadius(pObj->plight_id, radius_);

}









int SfxPLight_SetColor(unsigned short hSfxPLight_, float *color_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    sceVu0CopyVector(pObj->rgba, color_);
    return UpdatePointLightColor(pObj->plight_id, color_);

}









int SfxPLight_EnableBlink(unsigned short hSfxPLight_, int bEnable_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->flag.bEnableBlink = bEnable_;


    return 1;
}









int SfxPLight_EnableWindEffect(unsigned short hSfxPLight_, int bEnable_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->flag.bEnableWind = bEnable_;

    sceVu0CopyVector(pObj->wind.last_pos, pObj->pos);


    return 1;
}









int SfxPLight_EnableShadow(unsigned short hSfxPLight_, int bEnable_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->flag.bDisableShadow = !bEnable_;
    EnablePointLightShadow(pObj->plight_id, bEnable_);


    return 1;
}










int SfxPLight_SetBlink(unsigned short hSfxPLight_, float freq_, float range_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->blink.freq = freq_;
    pObj->blink.range = range_;


    pObj->blink.progress = 0.0f;
    pObj->blink.next_ratio = RandRange(1.0f - pObj->blink.range, 1.0f);
    pObj->blink.prev_ratio = RandRange(1.0f - pObj->blink.range, 1.0f);

    return 1;

}










int SfxPLight_SetWindParam(unsigned short hSfxPLight_, float recover_, float response_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->wind.recover = recover_;
    pObj->wind.response = response_;


    return 1;
}










int SfxPLight_Enable(unsigned short hSfxPLight_, int bEnable_)
{ struct PLIGHT_ST_ *pObj;
    if (hSfxPLight_ == SFXPLIGHT_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxPLight_);
    pObj->flag.bDisable = !bEnable_;


    return 1;
}
