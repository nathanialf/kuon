#include "Light.h"
#include "sce/libvu0.h"
#include "sce/string.h"
#include "Anim.h"
#include "Drama.h"
#include "Mi2.h"
#include "PointLight.h"

static LIGHT_ANIM LightAnim[32];



















void RemapLightData(void *lpBuf)
{
    RemapMi2(lpBuf);
}






LIGHT_ANIM *GetLightData(int LightNo)
{
    return &LightAnim[LightNo];
}






void FreeLightData(void)
{
    memset(LightAnim, 0, sizeof(LightAnim));
}






void UpdateLightAnim(int LightNo)
{
    LIGHT_ANIM *lpLight = &LightAnim[LightNo];
    MI2_TOD *lpTod0;
    MI2_TOD *lpTod1;
    sceVu0FVECTOR LightPos;




    if (lpLight->lpLightData)
    {


        lpTod0 = ((struct _anim_tbl *)((MI2_HEAD *)lpLight->lpLightData + 1))->lpTodData;
        while (lpTod0->Key + lpTod0->FrameNum < lpLight->frame) lpTod0++;





        lpTod1 = lpTod0 + 1;
        AnimCurve(LightPos, lpTod0->Pos, lpTod1->Pos, lpTod0->PosOuttan, lpTod1->PosIntan,
                  (lpLight->frame - lpTod0->Key) / lpTod0->FrameNum);

        UpdatePointLightPos(1, LightPos);

        if (!lpDramaMng->DramaStopFlag) lpLight->frame += 1.0f; }
}






void SetLightOff(void)
{
    SetPointLightOff(1);
}
