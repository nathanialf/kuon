/*
 * DrawMng.h
 *
 * The drawing state: the double buffer, the camera and its matrices. The image does not name its
 * headers: this one's name is derived from its contents (the variable is Draw.c's).
 */
#ifndef SEIMEI_DRAWMNG_H
#define SEIMEI_DRAWMNG_H

#include "sce/eestruct.h"
#include "sce/libvu0.h"

typedef struct {
    unsigned int EN1 : 1;
    unsigned int EN2 : 1;
    unsigned int CRTMD : 3;
    unsigned int MMOD : 1;
    unsigned int AMOD : 1;
    unsigned int SLBG : 1;
    unsigned int ALP : 8;
    unsigned int p0 : 16;
    unsigned int p1;
} tGS_PMODE;

typedef struct {
    unsigned int INT : 1;
    unsigned int FFMD : 1;
    unsigned int DPMS : 2;
    unsigned int p0 : 28;
    unsigned int p1;
} tGS_SMODE2;

typedef struct {
    unsigned int FBP : 9;
    unsigned int FBW : 6;
    unsigned int PSM : 5;
    unsigned int p0 : 12;
    unsigned int DBX : 11;
    unsigned int DBY : 11;
    unsigned int p1 : 10;
} tGS_DISPFB2;

typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int p0 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int p1 : 9;
} tGS_DISPLAY2;

typedef struct {
    unsigned int R : 8;
    unsigned int G : 8;
    unsigned int B : 8;
    unsigned int p0 : 8;
    unsigned int p1;
} tGS_BGCOLOR;

typedef struct {
    tGS_PMODE pmode;
    tGS_SMODE2 smode2;
    tGS_DISPFB2 dispfb;
    tGS_DISPLAY2 display;
    tGS_BGCOLOR bgcolor;
} DRAWDISPENV; /* derived name */

typedef struct {
    sceGsFrame frame1;
    unsigned long frame1addr;
    sceGsZbuf zbuf1;
    long zbuf1addr;
    sceGsXyoffset xyoffset1;
    long xyoffset1addr;
    sceGsScissor scissor1;
    long scissor1addr;
    sceGsPrmodecont prmodecont;
    long prmodecontaddr;
    sceGsColclamp colclamp;
    long colclampaddr;
    sceGsDthe dthe;
    long dtheaddr;
    sceGsTest test1;
    long test1addr;
} DRAWENV; /* derived name */

typedef struct {
    sceGsTest testa;
    long testaaddr;
    sceGsPrim prim;
    long primaddr;
    sceGsRgbaq rgbaq;
    long rgbaqaddr;
    sceGsXyz xyz2a;
    long xyz2aaddr;
    sceGsXyz xyz2b;
    long xyz2baddr;
    sceGsTest testb;
    long testbaddr;
} DRAWCLEAR; /* derived name */

typedef struct {
    DRAWDISPENV disp[2];
    sceGifTag giftag0;
    DRAWENV draw0;
    DRAWCLEAR clear0;
    sceGifTag giftag1;
    DRAWENV draw1;
    DRAWCLEAR clear1;
} DRAWDBUFF; /* derived name */

typedef struct {
    DRAWDBUFF dbBuf;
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

extern DRAWMNG *lpDrawMng;

#endif /* SEIMEI_DRAWMNG_H */
