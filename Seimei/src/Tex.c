#include "Tex.h"
#include "MdlLink.h"
#include "Memory.h"
#include "Packet.h"
#include "TexEffect.h"
#include "Vram.h"
#include "sce/string.h"

/* Pixel storage modes of the GS. */
enum {
    PSMCT32 = 0,
    PSMT8 = 19,
    PSMT4 = 20,
    PSMT8H = 27,
    PSMT4HL = 36,
    PSMT4HH = 44
}; /* derived names */

TEX_MNG TexMngSt[512];
unsigned int MapTexPacket[4][32768];
static unsigned char *lpMapTexFile[4];



























void InitTexMng(void)
{
    int i;

    memset(TexMngSt, 0, sizeof(TexMngSt));
    for (i = 0; i < 4; i++) lpMapTexFile[i] = NULL;
}

/* The first record that is not in use. */
static TEX_MNG *GetFreeTexMng(void) /* derived name */
{
    TEX_MNG *lpTexMng;

    for (lpTexMng = TexMngSt; lpTexMng != &TexMngSt[512]; lpTexMng++) {
        if (!lpTexMng->bUse) {
            return lpTexMng;
        }
    }
    return NULL;
}

TEX_MNG *GetTexMngByID(unsigned short id)
{
    TEX_MNG *lpTexMng;











    for (lpTexMng = TexMngSt; lpTexMng != &TexMngSt[512]; lpTexMng++) {
        if (lpTexMng->bUse)
            if (lpTexMng->id == id)
                return lpTexMng;
    }



    return NULL;
}






TEX_MNG *GetTexMngByName(void *lpTexList, char *texname)
{
    TEX_MNG *lpTexMng;



    for (lpTexMng = TexMngSt; lpTexMng != &TexMngSt[512]; lpTexMng++)
        if (lpTexMng->bUse) {
            if (lpTexList == NULL || lpTexMng->lpTexList == lpTexList)
                if (strcmp(texname, (char *)lpTexMng->texName) == 0)
                    return lpTexMng;
        }


    return NULL;
}






TEX_MNG *GetTexMngByBaseName(void *lpTexList, char *texname)
{
    TEX_MNG *lpTexMng;



    for (lpTexMng = TexMngSt; lpTexMng != &TexMngSt[512]; lpTexMng++)
        if (lpTexMng->bUse) {
            if (lpTexList == NULL || lpTexMng->lpTexList == lpTexList)
                if (strcmp(texname, (char *)lpTexMng->texNameBase) == 0)
                    return lpTexMng;
        }


    return NULL;
}












static int SetTm2Ext(char *texname);
static void SetTm2TransMode(TEX_MNG *lpTexMng, TM2_PICTURE *lpTm2, unsigned int Mode);











void SetTm2Data(void *lpTexList, TM2_PICTURE *lpTm2, char *filename)
{
    TEX_MNG *lpTexMng;
    int texSize;
    int clutSize;















    texSize = GetTexSize(1 << lpTm2->tex0.TW, 1 << lpTm2->tex0.TH, lpTm2->tex0.PSM);
    clutSize = GetClutSize(lpTm2->tex0.PSM, lpTm2->tex0.CPSM);


    lpTm2->tex0.TBP0 = GetVramAddr(256);
    SetNextVramAddr(texSize);

    lpTm2->tex0.CBP = GetVramAddr(256);
    SetNextVramAddr(clutSize);


    lpTexMng = GetFreeTexMng();
    lpTexMng->bUse = 1;
    lpTexMng->id = lpTexMng - TexMngSt + 1;
    lpTexMng->lpTm2 = lpTm2;
    lpTexMng->lpTexList = lpTexList;
    strcpy((char *)lpTexMng->texName, filename);
    strcpy((char *)lpTexMng->texNameBase, filename);
    SetTm2TransMode(lpTexMng, lpTm2, SetTm2Ext((char *)lpTexMng->texName));

    if (strcmp(filename, "s0080_016.tm2") == 0)
        SetCrackWall(lpTexList);


    strcpy(filename, (char *)lpTexMng->texName);





}







/* Gives the name the extension tm2; nonzero when it had another. */
static int SetTm2Ext(char *texname) /* derived name */
{
    char *lpExt = strchr(texname, '.');

    if (strcmp(lpExt + 1, "tm2") == 0) {
        return 0;
    }
    strcpy(lpExt + 1, "tm2");
    return 1;
}







static void SetTm2TransMode(TEX_MNG *lpTexMng, TM2_PICTURE *lpTm2, unsigned int Mode)
{
    int w = 1 << lpTm2->tex0.TW;
    int h = 1 << lpTm2->tex0.TH;

    if (!Mode || lpTm2->tex0.PSM == PSMCT32) {
        lpTexMng->texW = w;
        lpTexMng->texH = h;
        lpTexMng->texTBW = lpTm2->tex0.TBW;
        lpTexMng->texPSM = lpTm2->tex0.PSM;
    } else {

        /* An indexed image is sent as a 32-bit one of the same size in memory. */
        lpTexMng->texPSM = PSMCT32;

        if (lpTm2->tex0.PSM & 3) {

            lpTexMng->texW = w / 2;
            lpTexMng->texH = h / 2;
            lpTexMng->texTBW = (lpTexMng->texW + 63) / 64;
        } else {


            if (w < 128 || h < 128) {
                lpTexMng->texW = h / 2;
                lpTexMng->texH = w / 4;
            } else {

                lpTexMng->texW = w / 2;
                lpTexMng->texH = h / 4;
            }
            lpTexMng->texTBW = (lpTexMng->texW + 63) / 64;
        }
    }
}






void ReadTexList(char *filename, void **lplpBuf, int filetype, int index)
{
    ReadMdlLink(filename, lplpBuf, filetype, index);
}






void SetTexList(void *lpTexList, unsigned int ResetFlag)
{
    struct _mdllink *lpMdlLink = lpTexList;

    while (lpMdlLink != NULL) {
        SetTm2Data(lpTexList, lpMdlLink->lpFile, lpMdlLink->lpFileName);
        lpMdlLink = lpMdlLink->lpNextNode;

        if (ResetFlag == 2) ResetVramAddr();
    }


    if (ResetFlag == 1) { ResetVramAddr(); }
}






void FreeTexList(void *lpTexList)
{
    struct _mdllink *lpMdlLink = lpTexList;
    TEX_MNG *lpTexMng;


    if (lpTexList == NULL) { return; }



    while (lpMdlLink != NULL) {
        lpTexMng = GetTexMngByName(lpTexList, lpMdlLink->lpFileName);
        if (lpTexMng != NULL) {
            lpTexMng->bUse = 0;
            memset(lpTexMng, 0, sizeof(TEX_MNG));
        }



        lpMdlLink = lpMdlLink->lpNextNode;
    }
}






void SetMdlTexListPacket(MDL_DATA *lpMdlData)
{

    if (lpMdlData->lpTexList != NULL) {

        lpMdlData->TexInVmd = 1;
        lpMdlData->lpTexCurrent = MakeTexListPacket(lpMdlData->lpTexCurrent, lpMdlData->lpTexList); }
}






unsigned int *MakeTexListPacket(unsigned int *lpCurDMA, void *lpTexList)
{
    struct _mdllink *lpMdlLink = lpTexList;
    TEX_MNG *lpTexMng;

    while (lpMdlLink != NULL) {
        lpTexMng = GetTexMngByName(lpTexList, lpMdlLink->lpFileName);
        if (lpTexMng != NULL) {
            lpCurDMA = MakeTexPacket(lpCurDMA, lpTexMng);
        }
        lpMdlLink = lpMdlLink->lpNextNode;
    }


    *lpCurDMA++ = DMA_RET(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    return lpCurDMA;
}






unsigned int *MakeTexPacket(unsigned int *lpCurDMA, TEX_MNG *lpTexMng)
{
    TM2_PICTURE *lpTm2 = lpTexMng->lpTm2; int texSize;
    int clutSize;
    unsigned char *lpImage;
    unsigned char *lpClut;
    texSize = GetTexSize(1 << lpTm2->tex0.TW, 1 << lpTm2->tex0.TH, lpTm2->tex0.PSM);
    lpImage = (unsigned char *)(lpTm2 + 1);
    lpClut = lpImage + lpTm2->wnum;











    lpCurDMA = LoadImage(lpTm2->tex0.TBP0, lpTexMng->texTBW, lpTexMng->texPSM, 0, 0, lpTexMng->texW,
                         lpTexMng->texH, lpImage, texSize, lpCurDMA);


    switch (lpTm2->tex0.PSM) {
    case PSMT8:
    case PSMT8H:
        clutSize = GetClutSize(lpTm2->tex0.PSM, lpTm2->tex0.CPSM);
        lpCurDMA = LoadImage(lpTm2->tex0.CBP, 1, lpTm2->tex0.CPSM, 0, 0, 16, 16, lpClut, clutSize,
                             lpCurDMA);
        break;
    case PSMT4:
    case PSMT4HL:
    case PSMT4HH:
        clutSize = GetClutSize(lpTm2->tex0.PSM, lpTm2->tex0.CPSM);
        lpCurDMA =
            LoadImage(lpTm2->tex0.CBP, 1, lpTm2->tex0.CPSM, 0, 0, 8, 2, lpClut, clutSize, lpCurDMA);
        break;
    }

    return lpCurDMA;
}






unsigned int *LoadImage(int DstBP, int DstBW, int DstPSM, int x, int y, int w, int h, void *lpImage,
                        int ImageSize, unsigned int *lpCurDMA)
{

    int TransQWC = (ImageSize + 15) / 16;
    int bpl = ImageSize / h;
    int offsetY = 0; int loops = 2;
    int line;
    int trans;
    if (TransQWC == 0 || lpImage == NULL) { return lpCurDMA; }



    do {
        /* A DMA tag carries 0x7fff quadwords at most. */
        if (TransQWC > 0x7fff) {
            line = 0x7fff * 16 / bpl;
            trans = line * bpl / 16;
        } else {

            trans = TransQWC;
            line = TransQWC * 16 / bpl;
        }


        *lpCurDMA++ = DMA_CNT(7);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECTHL(7);


        *lpCurDMA++ = 5;
        *lpCurDMA++ = 0x10000000;
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = 0;
        *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
        *((unsigned long *)lpCurDMA)++ = ((unsigned long)DstBP << 32) | ((unsigned long)DstBW << 48) | ((unsigned long)DstPSM << 56);
        *((unsigned long *)lpCurDMA)++ = GS_BITBLTBUF;
        *((unsigned long *)lpCurDMA)++ = ((unsigned long)x << 32) | ((unsigned long)(y + offsetY) << 48);
        *((unsigned long *)lpCurDMA)++ = GS_TRXPOS;
        *((unsigned long *)lpCurDMA)++ = (unsigned long)w | ((unsigned long)h << 32);
        *((unsigned long *)lpCurDMA)++ = GS_TRXREG;
        *((unsigned long *)lpCurDMA)++ = 0;
        *((unsigned long *)lpCurDMA)++ = GS_TRXDIR;


        *lpCurDMA++ = GIF_EOP(trans);
        *lpCurDMA++ = GIF_IMAGE;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;


        *lpCurDMA++ = DMA_REF(trans);
        *lpCurDMA++ = (unsigned int)lpImage;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECTHL(trans);

        lpImage = (unsigned char *)lpImage + trans * 16;
        offsetY += line;
        TransQWC -= trans;
        loops--;
    } while (TransQWC > 0 && loops > 0);

    return lpCurDMA;
}


















void SetMapTexListFile(int index)
{
    MakeTexListPacket(MapTexPacket[index], lpMapTexFile[index]);
}














unsigned int *TransMapTexPacket(struct _mdlmng *lpMdlMng, unsigned int *lpCurDMA, int index)
{

    if (lpMapTexFile[index] == NULL) { return lpCurDMA; }


    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)MapTexPacket[index];
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    if (CheckBloodStain()) {
        lpCurDMA = MakeBloodStain(lpCurDMA);
    }


    return lpCurDMA;
}






void FreeMapTex(int bDataFree)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (lpMapTexFile[i] != NULL) {

            FreeTexList(lpMapTexFile[i]);
            if (bDataFree) { MemFree(lpMapTexFile[i]); }

            lpMapTexFile[i] = NULL;
        } }
}






unsigned char **GetMapTexListBuf(int index)
{
    return &lpMapTexFile[index];
}
























































void SetMdlShiftTexPacket(struct _mdlmng *lpMdlMng, void *lpTexList, char *TexName)
{
    TEX_MNG *lpTexMng;
    unsigned int *lpCurDMA;


    if (lpMdlMng->lpMdlData->lpTexPacket == NULL) {
        return;
    }
    lpTexMng = GetTexMngByName(lpTexList, TexName);
    if (lpTexMng == NULL) {
        return;
    }
    if (lpMdlMng->lpShiftTexPacket != NULL) {
        return;
    }
    lpMdlMng->lpShiftTexPacket = MemAlloc(lpMdlMng->lpMdlData->TexPacketSize);

    lpCurDMA = lpMdlMng->lpShiftTexPacket;
    lpCurDMA = MakeTexPacket(lpCurDMA, lpTexMng);


    *lpCurDMA++ = DMA_RET(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
}
