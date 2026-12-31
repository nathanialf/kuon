/*
 * Light.h (header name derived: the image names only Light.c)
 *
 * The light animation: a Mi2 file per light, stepped with the drama.
 */
#pragma once

typedef struct {
    unsigned char *lpLightData;
    float frame;
} LIGHT_ANIM; /* derived name */

extern LIGHT_ANIM LightAnim[32];

void RemapLightData(void *lpBuf);
LIGHT_ANIM *GetLightData(int LightNo);
void FreeLightData(void);
void UpdateLightAnim(int LightNo);
void SetLightOff(void);
