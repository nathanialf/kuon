/*
 * Debug.h (header name derived: the image names only Debug.c)
 *
 * The parameters tuned with the debug menu, read from debug/DbgPrm.dpr.
 */
#ifndef SEIMEI_DEBUG_H
#define SEIMEI_DEBUG_H

#include "sce/libvu0.h"

typedef struct {
    unsigned char Num;
    unsigned char Length;
    unsigned char unused[2];
    float Speed;
    float RangeDiff;
    float RangeMin;
    float RangeMax;
    float SizeDiff;
    float SizeMin;
    float SizeMax;
    unsigned char ColorRMax;
    unsigned char ColorRMin;
    unsigned char ColorGMax;
    unsigned char ColorGMin;
    unsigned char ColorBMax;
    unsigned char ColorBMin;
    unsigned char ColorAMax;
    unsigned char ColorAMin;
} DIZZY_EFFECT; /* derived name */

typedef struct {
    unsigned char Type[2];
    unsigned char Wave[2];
    float Speed[2];
    float Amplitude[2];
    float SinSpeed[2];
    float SinAmplitude[2];
    float SinWavelength[2];
} TEX_SCROLL; /* derived name */

typedef struct {
    unsigned char Threshold[3];
    unsigned char Rate;
} GLARE_INFO; /* derived name */

typedef struct {
    unsigned int FileVersion;
    unsigned int FileSize;
    DIZZY_EFFECT DizzyEffect;
    TEX_SCROLL TexScroll[32];
    sceVu0FVECTOR AmbientColor[32];
    GLARE_INFO GlareInfo[32];
} DEBUG_PARAM; /* derived name */

extern DEBUG_PARAM *lpDebugParam;

void ResetDebug(void);
void LoadDebugParam(void);

#endif /* SEIMEI_DEBUG_H */
