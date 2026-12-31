/*
 * DrawMng.h
 *
 * The drawing manager Draw.c keeps, and the frame's calls of Draw.c and Filter.c. The image does not
 * name its headers: this one's name is derived from the variable lpDrawMng. It includes nothing of the
 * game's, so sources of every directory can use it.
 */
#ifndef SEIMEI_DRAWMNG_H
#define SEIMEI_DRAWMNG_H

#include "sce/libgraph.h"
#include "sce/libvu0.h"

struct _mdlmng;

typedef struct {
    sceGsDBuff dbBuf;             /* 0 */
    sceVu0FVECTOR camPos;         /* 560 */
    sceVu0FVECTOR camAng;         /* 576 */
    sceVu0FVECTOR camPosB;        /* 592 */
    sceVu0FVECTOR camAngB;        /* 608 */
    sceVu0FMATRIX vsMat;          /* 624 */
    sceVu0FMATRIX wsMat;          /* 688 */
    sceVu0FMATRIX wvMat;          /* 752 */
    sceVu0FMATRIX lcMat;          /* 816 */
    sceVu0FMATRIX wcMat;          /* 880 */
    sceVu0FMATRIX csMat;          /* 944 */
    float scrDepth;               /* 1008 */
    unsigned int *sprBuf[2];      /* 1012 */
    int sprBufID;                 /* 1020 */
    unsigned int DMATag;          /* 1024 */
    int ctxt;                     /* 1028 */
    int dbBufID;                  /* 1032 */
    int oddeven;                  /* 1036 */
    unsigned int calcTime;        /* 1040 */
    unsigned int drawTime;        /* 1044 */
    unsigned int frameTime;       /* 1048 */
    float fov;                    /* 1052 */
    int TotalPolyNum;             /* 1056 */
    int TotalPrimNum;             /* 1060 */
    float WaterLevel;             /* 1064 */
    unsigned char DrawFlag;       /* 1068 */
    unsigned char DrawHitModel;   /* 1069 */
    unsigned char BlurMode;       /* 1070 */
    unsigned char BlurRate;       /* 1071 */
    unsigned char ProjectionType; /* 1072 */
    unsigned char unused[15];     /* 1073 */
    sceVu0FVECTOR PlaneParam;     /* 1088 */
    sceVu0FVECTOR FogParam;       /* 1104 */
    sceVu0FVECTOR FogParam16;     /* 1120 */
} DRAWMNG;                        /* derived name */

extern DRAWMNG *lpDrawMng;

/* Draw.c */
void DrawSynch(void);
void DrawCalcView(void);
void GetAmbientColor(float (*Amb)[4]);
unsigned int CheckDrawModel(struct _mdlmng *lpMdlMng);
void DrawModel(struct _mdlmng *lpMdlMng);

/* Filter.c */
void DrawFrameFilter(void);

/* Shadow.c */
void MGDrawShadow(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_DRAWMNG_H */
