/*
 * SfxTracer.h
 *
 * The trails an effect leaves behind a moving point. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxTracer.c).
 */
#ifndef SEIMEI_SFXTRACER_H
#define SEIMEI_SFXTRACER_H

#include "Tex.h"

#define SFXTRACER_NONE 0xFFFF /* derived name: no tracer */

struct SFXTRACER_CREATE_PARAMS_ST_ {
    unsigned short type; /* 0 */
    TEX_MNG *pTex;       /* 4 */
    float size;          /* 8 */
    float length;        /* 12 */
    float life;          /* 16 */
    float split;         /* 20 */
    unsigned short divH; /* 24 */
    unsigned short divV; /* 26 */
    float cut;           /* 28 */
    float alpha;         /* 32 */
};

int SfxTracer_Initialize(void);
int SfxTracer_Action(unsigned short hTracer_, float sec_);
int SfxTracer_ActionAll(float sec_);
int SfxTracer_Draw(unsigned short hTracer_);
int SfxTracer_DrawAll(void);
unsigned short SfxTracer_Create(struct SFXTRACER_CREATE_PARAMS_ST_ *pParams_);
int SfxTracer_Kill(unsigned short hTracer_);
int SfxTracer_AddLog(unsigned short hObj_, float *pos_, float *qtn_);

#endif /* SEIMEI_SFXTRACER_H */
