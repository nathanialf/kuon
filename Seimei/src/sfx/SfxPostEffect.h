/*
 * SfxPostEffect.h
 *
 * Effects over the whole frame. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxPostEffect.c).
 */
#ifndef SEIMEI_SFXPOSTEFFECT_H
#define SEIMEI_SFXPOSTEFFECT_H

struct SFXPOSTEFFECT_FLICKER_ST_ {
    float amplitude;    /* 0 */
    float speed;        /* 4 */
    float transparency; /* 8 */
};

void SfxPostEffect_SetFlickerParam(struct SFXPOSTEFFECT_FLICKER_ST_ *pSetting_);
void SfxPostEffect_SetEnable(unsigned short effect_, int bEnable_);
int SfxPostEffect_Initialize(void);
int SfxPostEffect_Action(float sec_);
int SfxPostEffect_Draw(void);

#endif /* SEIMEI_SFXPOSTEFFECT_H */
