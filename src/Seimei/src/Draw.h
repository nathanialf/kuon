/*
 * Draw.h (header name derived: the image names only Draw.c)
 *
 * The model file the drawing code walks.
 */
#ifndef SEIMEI_DRAW_H
#define SEIMEI_DRAW_H

typedef struct {
    unsigned int VmdFileVersion; /* 0 */
    char *lpAp2FileName;         /* 4 */
    int VmdFileSize;             /* 8 */
    short MaterialNum;           /* 12 */
    short MatrixNum;             /* 14 */
    short ObjectNum;             /* 16 */
    short GeomObjectNum;         /* 18 */
    void *lpMaterial;            /* 20 */
    void *lpMatrix;              /* 24 */
    void *lpObject;              /* 28 */
    float GeomScale;             /* 32 */
    unsigned int PrimNodeFormat; /* 36 */
    void *lpLightObject;         /* 40 */
    short LightObjectNum;        /* 44 */
    short TextureNum;            /* 46 */
    void *lpBoundBox;            /* 48 */
    int PolyNum : 24;            /* 52 */
    int PrimNodeMax : 8;
    void *lpHeadParam;   /* 56 */
    void *lpTexture;     /* 60 */
    void *lpHeadReserve; /* 64 */
    void *lpPMObject;    /* 68 */
    int Pad0[2];         /* 72 */
} VMDHEAD;               /* derived name */

#endif /* SEIMEI_DRAW_H */
