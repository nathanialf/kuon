/*
 * DrawMng.h
 *
 * The drawing state: the double buffer, the camera and its matrices. The image does not name its
 * headers: this one's name is derived from its contents (the variable is Draw.c's).
 */
#ifndef SEIMEI_DRAWMNG_H
#define SEIMEI_DRAWMNG_H

#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/libvu0.h"

typedef struct {
    sceGsDBuff dbBuf;
    sceVu0FVECTOR camPos;
    sceVu0FVECTOR camAng;
    sceVu0FVECTOR camPosB;
    sceVu0FVECTOR camAngB;
    sceVu0FMATRIX vsMat;
    sceVu0FMATRIX wsMat;
    sceVu0FMATRIX wvMat;
    sceVu0FMATRIX lcMat;
    sceVu0FMATRIX wcMat;
    sceVu0FMATRIX csMat;
    float scrDepth;
    unsigned int *sprBuf[2];
    int sprBufID;
    unsigned int DMATag;
    int ctxt;
    int dbBufID;
    int oddeven;
    unsigned int calcTime;
    unsigned int drawTime;
    unsigned int frameTime;
    float fov;
    int TotalPolyNum;
    int TotalPrimNum;
    float WaterLevel;
    unsigned char DrawFlag;
    unsigned char DrawHitModel;
    unsigned char BlurMode;
    unsigned char BlurRate;
    unsigned char ProjectionType;
    unsigned char unused[15];
    float PlaneParam[4];
    sceVu0FVECTOR FogParam;
    sceVu0FVECTOR FogParam16;
} DRAWMNG; /* derived name */

/* DRAWMNG.DrawFlag */
#define DRAWFLAG_MIRROR 1 /* derived name: the picture in the water */
#define DRAWFLAG_16 2     /* derived name: drawn into the 16-bit buffer */

extern DRAWMNG *lpDrawMng;

#endif /* SEIMEI_DRAWMNG_H */
