/*
 * MGSprite.h
 *
 * The minigame's sprites. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGSprite.c).
 */
#ifndef SEIMEI_MGSPRITE_H
#define SEIMEI_MGSPRITE_H

#include "sce/libvu0.h"

/* Records and entry points of Tex.c and Sprite.c, whose headers are not in the tree yet. */
typedef struct {
    unsigned long TBP0 : 14; /* 0 */
    unsigned long TBW : 6;   /* 0 */
    unsigned long PSM : 6;   /* 0 */
    unsigned long TW : 4;    /* 0 */
    unsigned long TH : 4;    /* 0 */
    unsigned long TCC : 1;   /* 0 */
    unsigned long TFX : 2;   /* 0 */
    unsigned long CBP : 14;  /* 0 */
    unsigned long CPSM : 4;  /* 0 */
    unsigned long CSM : 1;   /* 0 */
    unsigned long CSA : 5;   /* 0 */
    unsigned long CLD : 3;   /* 0 */
} sceGsTex0;

typedef struct {
    unsigned long LCM : 1;    /* 0 */
    unsigned long pad01 : 1;  /* 0 */
    unsigned long MXL : 3;    /* 0 */
    unsigned long MMAG : 1;   /* 0 */
    unsigned long MMIN : 3;   /* 0 */
    unsigned long MTBA : 1;   /* 0 */
    unsigned long pad10 : 9;  /* 0 */
    unsigned long L : 2;      /* 0 */
    unsigned long pad21 : 11; /* 0 */
    unsigned long K : 12;     /* 0 */
    unsigned long pad44 : 20; /* 0 */
} sceGsTex1;

typedef struct {
    unsigned long ATE : 1;    /* 0 */
    unsigned long ATST : 3;   /* 0 */
    unsigned long AREF : 8;   /* 0 */
    unsigned long AFAIL : 2;  /* 0 */
    unsigned long DATE : 1;   /* 0 */
    unsigned long DATM : 1;   /* 0 */
    unsigned long ZTE : 1;    /* 0 */
    unsigned long ZTST : 2;   /* 0 */
    unsigned long pad19 : 45; /* 0 */
} sceGsTest;

typedef struct {
    unsigned int size;      /* 0 */
    unsigned int wnum;      /* 4 */
    unsigned char dummy[5]; /* 8 */
    unsigned char compare;  /* 13 */
    unsigned short tex_id;  /* 14 */
    sceGsTex0 tex0;         /* 16 */
    sceGsTex1 tex1;         /* 24 */
} TM2_PICTURE;              /* derived name */

typedef struct {
    unsigned char bUse;            /* 0 */
    unsigned char unused0;         /* 1 */
    unsigned short id;             /* 2 */
    TM2_PICTURE *lpTm2;            /* 4 */
    void *lpTexList;               /* 8 */
    int unused1[1];                /* 12 */
    unsigned char texName[32];     /* 16 */
    unsigned char texNameBase[32]; /* 48 */
    int texW;                      /* 80 */
    int texH;                      /* 84 */
    int texTBW;                    /* 88 */
    int texPSM;                    /* 92 */
} TEX_MNG;                         /* derived name */

typedef struct {
    unsigned short bUse : 1;    /* 0 */
    unsigned short Fst : 1;     /* 0 */
    unsigned short Alpha : 2;   /* 0 */
    unsigned short LoadOff : 1; /* 0 */
    unsigned short unused : 11; /* 0 */
    unsigned short texID;       /* 2 */
    sceVu0IMATRIX ver;          /* 16 */
    sceVu0IMATRIX col;          /* 80 */

    union {
        sceVu0IMATRIX uv;
        sceVu0FMATRIX st;
    }; /* 144 */

    sceGsTex0 tex0; /* 208 */
    sceGsTex1 tex1; /* 216 */
    sceGsTest test; /* 224 */
} SPRITE;           /* derived name */

TEX_MNG *GetTexMngByID(unsigned short id);                                  /* Tex.c */
unsigned int *MakeTexPacket(unsigned int *lpCurDMA, TEX_MNG *lpTexMng);     /* Tex.c */
unsigned int *MakeSpritePacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket); /* Sprite.c */

void MGSetSprite(SPRITE *lpSp, int PosX, int PosY, int W, int H, int *col, unsigned short texID,
                 unsigned char Fst, int TexPosX, int TexPosY, int TexW, int TexH,
                 unsigned char Alpha);

#endif /* SEIMEI_MGSPRITE_H */
