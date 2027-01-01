#include "SfxFog.h"
#include "../Main.h"
#include "../Model.h"
#include "SfxCommon.h"
#include "SfxModel.h"
#include "sce/libvu0.h"
#include "sce/string.h"

#define FOG_MODEL_NUM 3     /* derived name */
#define FOG_SETTING_NUM 128 /* derived name */
#define SFXMDL_NONE 0xFFFF  /* derived name */

struct FOGSETTING_ST_ {
    unsigned short scene_id; /* 0 */
    unsigned short drama_id; /* 2 */
    float alpha;             /* 4 */
};

struct FOGPRM_STT_ST_ {
    sceVu0FVECTOR rot_spd; /* 0 */
    unsigned short hModel; /* 16 */
};

struct FOGPRM_DMC_ST_ {
    sceVu0FVECTOR qtn; /* 0 */
};

struct FOGMNG_ST_ {
    struct FOGPRM_STT_ST_ prm_stt[FOG_MODEL_NUM];   /* 0 */
    struct FOGPRM_DMC_ST_ prm_dmc[FOG_MODEL_NUM];   /* 96 */
    struct FOGSETTING_ST_ setting[FOG_SETTING_NUM]; /* 144 */
    unsigned char setting_max_num;                  /* 1168 */
    int bActive;                                    /* 1172 */
};

static struct FOGMNG_ST_ s_mng;

static void MakeMatrixFromQtnPos(sceVu0FMATRIX mrx, float *qtn, float *pos) /* derived name */
{
    SfxCalc_MakeMatrixFromQtn(mrx, qtn);
    sceVu0CopyVector(mrx[3], pos);
}






























int SfxFog_CheckActive(void)
{ return s_mng.bActive; }






void SfxFog_Initialize(void)
{
    int i;


    memset(&s_mng, 0, sizeof(s_mng));



    for (i = 0; i < FOG_MODEL_NUM; i++)
        s_mng.prm_stt[i].hModel = SFXMDL_NONE;

}






void SfxFog_Action(float dt_)
{
    int i;


    for (i = 0; i < FOG_MODEL_NUM; i++)
    {

        if (s_mng.prm_stt[i].hModel != SFXMDL_NONE)
        {



            if (GameSt.GameMode == 1)
            {
                sceVu0FVECTOR qRot;
                sceVu0FMATRIX mrx;


                SfxCalc_QtnMakeFromPYR(qRot, dt_ * s_mng.prm_stt[i].rot_spd[0],
                                       dt_ * s_mng.prm_stt[i].rot_spd[1],
                                       dt_ * s_mng.prm_stt[i].rot_spd[2]);

                SfxCalc_QtnMult(s_mng.prm_dmc[i].qtn, qRot, s_mng.prm_dmc[i].qtn);





                MakeMatrixFromQtnPos(mrx, s_mng.prm_dmc[i].qtn, lpDrawMng->camPos);
                SfxMdl_SetMatrix(s_mng.prm_stt[i].hModel, mrx);

            }




            else
            {
                SfxMdl_EnableDraw(s_mng.prm_stt[i].hModel, 0);
            }
        }
    }
}








void SfxFog_AddDramaSetting(unsigned short scene_id_, unsigned short drama_id_, float alpha_)
{
    int n = s_mng.setting_max_num;
    s_mng.setting[n].scene_id = scene_id_;
    s_mng.setting[n].drama_id = drama_id_;
    s_mng.setting[n].alpha = alpha_;

    s_mng.setting_max_num++;
}







void SfxFog_StartDrama(unsigned short scene_id_, unsigned short drama_id_)
{
    int i;




    for (i = 0; i < s_mng.setting_max_num; i++)
    {
        if (s_mng.setting[i].scene_id == scene_id_ && s_mng.setting[i].drama_id == drama_id_)
        {

            break;
        }
    }

    if (i != s_mng.setting_max_num)
    {
        int n = i;
        int i;








        for (i = 0; i < FOG_MODEL_NUM; i++)
        {

            s_mng.prm_stt[i].hModel = SfxMdl_Alloc(55, 0);
            if (s_mng.prm_stt[i].hModel == SFXMDL_NONE)
            {
                SFXDBG_SET_MSG(0, "SfxFog Create Failed", 202);
            }
            else
            {
                unsigned int test;
                SfxMdl_SetAlpha(s_mng.prm_stt[i].hModel, s_mng.setting[n].alpha);


                if (scene_id_ >= 80 && scene_id_ < 90) { SfxMdl_SetColor(s_mng.prm_stt[i].hModel, 1.0f, 0.5f, 0.5f); }
                else { SfxMdl_SetColor(s_mng.prm_stt[i].hModel, 1.0f, 1.0f, 1.0f); }




                SfxMdl_GetTest(s_mng.prm_stt[i].hModel, &test);
                SfxMdl_SetTest(s_mng.prm_stt[i].hModel, (test & 0x1F) + 0x20000);
                SfxMdl_EnableZWrite(s_mng.prm_stt[i].hModel, 0);


                SfxMdl_SetDrawStage(s_mng.prm_stt[i].hModel, 3);
            }
        }




        SfxCalc_QtnMakeFromPYR(s_mng.prm_dmc[0].qtn, 0.0f, 0.0f, 0.0f);
        SfxCalc_QtnMakeFromPYR(s_mng.prm_dmc[1].qtn, 0.0f, 1.5707964f, 0.0f);
        SfxCalc_QtnMakeFromPYR(s_mng.prm_dmc[2].qtn, 1.5707964f, 0.0f, 0.0f);


        SFX_SET_VECTOR(s_mng.prm_stt[0].rot_spd, 0.0078539816f, 0.015707964f, 0.0f, 0.0f);
        SFX_SET_VECTOR(s_mng.prm_stt[1].rot_spd, 0.023561945f, 0.039269908f, 0.0f, 0.0f);
        SFX_SET_VECTOR(s_mng.prm_stt[2].rot_spd, 0.04712389f, 0.05497787f, 0.0f, 0.0f);



        s_mng.bActive = 1;
    } }





void SfxFog_EndDrama(void)
{
    int i;


    for (i = 0; i < FOG_MODEL_NUM; i++)
    {
        if (s_mng.prm_stt[i].hModel != SFXMDL_NONE)
        {
            SfxMdl_Free(s_mng.prm_stt[i].hModel);
            s_mng.prm_stt[i].hModel = SFXMDL_NONE;
        }
    }

    s_mng.bActive = 0;
}
