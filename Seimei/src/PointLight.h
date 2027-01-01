/*
 * PointLight.h
 *
 * The point lights of a scene. The image does not name its headers: this one's name
 * is derived from the source's.
 */
#ifndef SEIMEI_POINTLIGHT_H
#define SEIMEI_POINTLIGHT_H

#include "Model.h"
#include "sce/libvu0.h"

typedef struct {
    unsigned char bUse;
    unsigned char ShadowOff;
    unsigned char unused0[2];
    float Radius;
    unsigned int unused1[2];
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR Col;
} POINTLIGHTMNG; /* derived name */

extern POINTLIGHTMNG PointLightMng[16];

void InitPointLight(void);
int GetFreePointLightIndex(void);
void SetPointLightOn(int PLightNo, float *Col, float Radius);
void SetPointLightOff(int PLightNo);
void UpdatePointLight(void);
unsigned int CheckPointLightValid(struct _mdlmng *lpMdlMng, void *lpObject, int Mode);
POINTLIGHTMNG **GetPointLightMng(void);
int UpdatePointLightPos(int PLightNo, float *Pos);
int EnablePointLightShadow(int PLightNo, int bEnable);
int UpdatePointLightRadius(int PLightNo, float Radius);
int UpdatePointLightColor(int PLightNo, float *Col);
void UpdateObjectPointLight(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_POINTLIGHT_H */
