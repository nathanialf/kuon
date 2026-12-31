/*
 * Tex.h (header name derived: the image names only Tex.c)
 *
 * The texture manager.
 */
#pragma once

#include "Model.h"
#include "sce/eestruct.h"

typedef struct {
    unsigned int size;
    unsigned int wnum;
    unsigned char dummy[5];
    unsigned char compare;
    unsigned short tex_id;
    sceGsTex0 tex0;
    sceGsTex1 tex1;
} TM2_PICTURE; /* derived name */

typedef struct {
    unsigned char bUse;
    unsigned char unused0;
    unsigned short id;
    TM2_PICTURE *lpTm2;
    void *lpTexList;
    int unused1[1];
    unsigned char texName[32];
    unsigned char texNameBase[32];
    int texW;
    int texH;
    int texTBW;
    int texPSM;
} TEX_MNG; /* derived name */

void InitTexMng(void);
TEX_MNG *GetTexMngByID(unsigned short id);
TEX_MNG *GetTexMngByName(void *lpTexList, char *texname);
TEX_MNG *GetTexMngByBaseName(void *lpTexList, char *texname);
void SetTm2Data(void *lpTexList, TM2_PICTURE *lpTm2, char *filename);
void ReadTexList(char *filename, void **lplpBuf, int filetype, int index);
void SetTexList(void *lpTexList, unsigned int ResetFlag);
void FreeTexList(void *lpTexList);
void SetMdlTexListPacket(MDL_DATA *lpMdlData);
unsigned int *MakeTexListPacket(unsigned int *lpCurDMA, void *lpTexList);
unsigned int *MakeTexPacket(unsigned int *lpCurDMA, TEX_MNG *lpTexMng);
unsigned int *LoadImage(int DstBP, int DstBW, int DstPSM, int x, int y, int w, int h, void *lpImage,
                        int ImageSize, unsigned int *lpCurDMA);
void SetMapTexListFile(int index);
unsigned int *TransMapTexPacket(struct _mdlmng *lpMdlMng, unsigned int *lpCurDMA, int index);
void FreeMapTex(int bDataFree);
unsigned char **GetMapTexListBuf(int index);
void SetMdlShiftTexPacket(struct _mdlmng *lpMdlMng, void *lpTexList, char *TexName);
