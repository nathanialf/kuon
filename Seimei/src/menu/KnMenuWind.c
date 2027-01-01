#include "KnMenuWind.h"
#include "../Main.h"
#include "../Pad.h"
#include "KuonMenu.h"
#include "sce/stdlib.h"
#ifdef VERSION_JPN
#include "sce/math.h"
#endif

struct _KMW_DATA_ST {
    int draw_on; /* 0 */
    int dmy[3];  /* 4 */
};

struct _KN_MENU_WIND_MNG_ST {
    struct _MNG_STATE_ST mng_state; /* 0 */
    struct _KMW_DATA_ST wind_data;  /* 32 */
};

static struct _KN_MENU_WIND_MNG_ST s_KnMenuWindMng;
static struct _KN_MENU_WIND_MNG_ST *pKnMenuWindMng = &s_KnMenuWindMng;

static sceVu0FVECTOR win_pos = {0.0f, 0.0f, 30.0f, 1.0f};
static float radius = 15.0f;
static float power;
/* The link removed power_time and top_rata_add: their names, their types and that they had initialisers
   are .debug's, the values are in no image (docs/FINISHING.md, F19). */
static float power_time = 0.0f;
static float pos_time = 0.0f;
static float rate = 0.1f;
static float pos_y = 0.0f;
static float pos_z = 30.0f;
static float top_rate = 0.0f;
static float top_rata_add = 0.0f;
















int KnMenuWindMng_Init(void)
{

    if (pKnMenuWindMng == 0) { return 0; }




    MngState_Init(&pKnMenuWindMng->mng_state);


    if (pKnMenuWindMng == 0)
    {
        if (pKnMenuWindMng != 0) { pKnMenuWindMng->mng_state.state = 0; }

        return 0;
    }



    pKnMenuWindMng->mng_state.state = 2;

    return 1;

}

































































void KnMenuWindMng_SetTopWindRate(void)
{ top_rate = 1.0f; }
int KnMenuWindMng_Update(void)
{


    if (pKnMenuWindMng == 0) { return 0; }

    if (MngState_UpdateExeCheck(&pKnMenuWindMng->mng_state) != 1) { return 0; }



    pos_time = pos_time - 0.025f - 0.00012f * (rand() % 2);
    top_rate -= 0.05f;
    if (top_rate < 0.0f) { top_rate = 0.0f; }
    if (pos_time < -3.1415927f)
    {
        pos_time = 3.1415927f;
        pos_y = 0.1f * (rand() % 10);
        pos_z = 12.5f + (rand() % 10 - 5);
        pos_z = pos_z * 2.0f;
    }

    return 1;

}





































int KnMenuWindMng_Delete(void)
{


    if (pKnMenuWindMng == 0) { return 0; }
















    pKnMenuWindMng->mng_state.state = 0;
    return 1;

}








#ifdef VERSION_JPN
static float GetDist_(const float *v1, const float *v2)
{
    float dx, dy, dz, dd;

    dx = v2[0] - v1[0];
    dy = v2[1] - v1[1];
    dz = v2[2] - v1[2];
    dd = sqrtf(dx * dx + dy * dy + dz * dz);
    return dd;
}

#endif
int KnMenuWindMng_GetWindVec(float *wind_vec, float *pos, int id)
{ sceVu0FVECTOR tmpvec;
    float tmpf;
    sceVu0FVECTOR pl_pos;
    fsvu0_CopyVectorF(wind_vec, g_ZeroVec);


    power = rate;

    win_pos[0] = 10.0f * ((lpPadData[GameSt.padport]->r3h - 127.0f) / 255.0f);
    win_pos[0] = 5.0f * pos_time;
    win_pos[1] = pos_y;
    win_pos[2] = pos_z;
    tmpf = GetDist_(pos, win_pos);
    if (tmpf >= radius) { fsvu0_CopyVectorF(wind_vec, g_ZeroVec); return 1; }
    tmpf = tmpf / radius;
    fsvu0_SubVector(tmpvec, pos, win_pos);
    fsvu0_Normalize(tmpvec, tmpvec);
    fsvu0_ScaleVector(tmpvec, tmpvec, (1.0f - tmpf) * power);
    fsvu0_CopyVectorF(wind_vec, tmpvec);

    if (KnMenuMng_CheckCtrlPlay(KUON_MENU__MAIN_MENU, 0))
    {

        fsvu0_ScaleVector(wind_vec, wind_vec, 0.5f);
        fsvu0_CopyVectorF(pl_pos, PointLightMng[0].Pos);
        pl_pos[1] = -3.0f;

        fsvu0_SubVector(tmpvec, pos, pl_pos);
        tmpf = GetDist_(tmpvec, g_ZeroVec);
        if (tmpf < 4.0f + 5.0f * (1.0f - top_rate))
        {
            tmpf = tmpf / (5.0f + 5.0f * (1.0f - top_rate));
            fsvu0_Normalize(tmpvec, tmpvec);
            fsvu0_ScaleVector(tmpvec, tmpvec, tmpf * (0.2f * top_rate));
            fsvu0_AddVector(wind_vec, wind_vec, tmpvec);
        }
    }

    if (id != 19 && id != 7)
    { fsvu0_ScaleVector(wind_vec, wind_vec, 0.3f); }

    return 1;
}
