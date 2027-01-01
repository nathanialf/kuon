#include "SfxPostEffect.h"
#include "SfxDraw.h"
#include "sce/libvu0.h"
#include "sce/math.h"

#define FLICKER_VERT_H 11 /* derived name */
#define FLICKER_VERT_V 21 /* derived name */

struct SETTING_ST_ {
    struct SFXPOSTEFFECT_FLICKER_ST_ flicker; /* 0 */

    union {
        unsigned char data; /* 0 */

        struct {
            unsigned char flicker : 1;
            unsigned char dmy : 7;
        };
    } fEnable; /* 12 */
};

static struct SETTING_ST_ s_setting;
static float s_timer;

static void _DrawFlicker(void);





























void SfxPostEffect_SetFlickerParam(struct SFXPOSTEFFECT_FLICKER_ST_ *pSetting_)
{ s_setting.flicker = *pSetting_; }

void SfxPostEffect_SetEnable(unsigned short effect_, int bEnable_)
{ s_setting.fEnable.data = (bEnable_ << effect_) | (~(1 << effect_) & s_setting.fEnable.data); }






int SfxPostEffect_Initialize(void)
{
    s_timer = 0.0f;

    s_setting.flicker.amplitude = 1.0f;
    s_setting.flicker.speed = 1.0f;
    s_setting.flicker.transparency = 0.5f;

    s_setting.fEnable.flicker = 0;

    return 1;
}







int SfxPostEffect_Action(float sec_)
{
    s_timer += sec_;

    return 1;
}






int SfxPostEffect_Draw(void)
{
    if (!s_setting.fEnable.flicker) { return 1; }
    if (s_setting.flicker.amplitude == 0.0f) { return 1; }
    if (s_setting.flicker.transparency == 0.0f) { return 1; }

    _DrawFlicker();

    return 1;
}




/* The frame drawn over itself on a grid whose columns waver. */
static void _DrawFlicker(void)
{
    int i;
    int j;
    sceVu0FVECTOR aVert[FLICKER_VERT_V][FLICKER_VERT_H];
    sceVu0FVECTOR aST[FLICKER_VERT_V][FLICKER_VERT_H];
    unsigned short aIndex[(FLICKER_VERT_V - 1) * FLICKER_VERT_H * 2];





    unsigned short count = 0;
    unsigned int color;
    u_long128 sb;

    for (i = 0; i < FLICKER_VERT_V; i++) {

        for (j = 0; j < FLICKER_VERT_H; j++) {

            aVert[i][j][0] = 51.2f * j;
            aVert[i][j][1] = 22.4f * i;
            aVert[i][j][2] = 0.0f;
            aVert[i][j][3] = 1.0f;

            aST[i][j][0] = 0.1f * j;
            aST[i][j][1] = 0.05f * i;
            aST[i][j][2] = 1.0f;
            aST[i][j][3] = 0.0f;
        }
    }

    for (i = 0; i < FLICKER_VERT_V - 1; i++) {

        for (j = 0; j < FLICKER_VERT_H; j++) {

            aIndex[count++] = i * FLICKER_VERT_H + j;
            aIndex[count++] = (i + 1) * FLICKER_VERT_H + j;
        }
        /* The top bit of an index restarts the strip. */ aIndex[i * FLICKER_VERT_H * 2] += IDX_INHIBIT;
        aIndex[i * FLICKER_VERT_H * 2 + 1] += IDX_INHIBIT;
    }


    count = 200.0f * s_timer * s_setting.flicker.speed;
    for (i = 1; i < FLICKER_VERT_V - 1; i++) {

        for (j = 1; j < FLICKER_VERT_H - 1; j++) {

            aST[i][j][0] += s_setting.flicker.amplitude * (0.01f * sinf(0.01745f * count));
            count += 10;
        }
    }



    color = 0x80808000 + (unsigned int)(128.0f * s_setting.flicker.transparency);





    sb = SfxDraw_GetRenderStateBlock();




    SfxDraw_SetPrimitiveType(4);
    SfxDraw_UseTexture(1);

    SfxDraw_SetColor(color);
    SfxDraw_EnableZTest(0);
    SfxDraw_UseST(1);
    SfxDraw_SetTexture_FrameBuff(9, 9, 0);
    SfxDraw_DrawIndexedPrimitive(aVert[0], aST[0], aIndex, (FLICKER_VERT_V - 1) * FLICKER_VERT_H * 2);
    SfxDraw_SetRenderStateBlock(sb);

}
