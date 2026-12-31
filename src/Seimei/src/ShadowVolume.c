#include "ShadowVolume.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Main.h"
#include "MdlLink.h"
#include "Packet.h"
#include "Shadow.h"
#include "Vmd.h"
#include "Vu1.h"
#include "sce/libvu0.h"

/* The link removed this one: name and type are the debug information's (docs/FINISHING.md, F19). */
static unsigned int ShadowTextureBuffer[229376];

static unsigned int *MakePresetPrimListPacket(unsigned int *, struct _vmdprimhead *);
static unsigned int *DrawShadowVolumeModel(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng);

void SetSdlData(int Index, void *lpMdlLink)
{
    MDL_DATA *lpMdlData = &MdlData[Index];

    if (lpMdlLink) {
        lpMdlData->lpSmdHead = ((struct _mdllink *)lpMdlLink)->lpFile;

        RemapVmdData(lpMdlData->lpSmdHead);
        SetSmdData(lpMdlData);
    }
}

void SetSmdData(MDL_DATA *lpMdlData)
{
    unsigned int i;
    unsigned int *lpCurDMA;
    VMDHEAD *lpSmdHead = lpMdlData->lpSmdHead;
    VMDOBJ *lpSmdObj;
    struct _vmdprimhead *lpPrimHead;

    lpCurDMA = lpMdlData->lpCurrent;

    lpSmdObj = lpSmdHead->lpObject;
    for (i = 0; i < lpSmdHead->ObjectNum; i++, lpSmdObj++) {
        lpSmdObj->lpObjParam = (void *)lpCurDMA;

        lpPrimHead = lpSmdObj->lpPrimHead;
        while (lpPrimHead) {
            lpCurDMA = MakePresetPrimListPacket(lpCurDMA, lpPrimHead);
            lpPrimHead = lpPrimHead->lpNext;
        }

        *lpCurDMA++ = DMA_RET(0);
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }

    lpMdlData->lpCurrent = lpCurDMA;
}

static unsigned int *MakePresetPrimListPacket(unsigned int *lpCurDMA,
                                              struct _vmdprimhead *lpPrimHead)
{
    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 14);

    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpPrimHead;

    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 15);

    *lpCurDMA++ = 0x8000 | lpPrimHead->PrimNum;
    *lpCurDMA++ = 0x10224000;
    *lpCurDMA++ = 4;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_STCYCL(1, 4);

    *lpCurDMA++ = DMA_REF(QWC(lpPrimHead->PrimNum * sizeof(VMDVERTEX)));
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpVertex;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_16, lpPrimHead->PrimNum, VIF_TOP | 16);

    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_STCYCL(4, 4);

    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCNT;

    return lpCurDMA;
}

/*
 * Derived. The link removed the two functions below, which drew the shadow volumes: nothing refers
 * to them. .debug names lpDrawMng, Vu1ProgMCShadowMake, gShadowDir, lpMdlPacketMem, MdlMng and
 * GameSt, in this order, before the variable of SetSdlData. Nothing left here uses them, and only
 * functions behind the last one give that order. They follow Shadow.c, which draws the same models
 * from the same variables.
 */
void DrawShadowVolume(void) /* derived name */
{
    struct _mdlmng *lpMdlMng;
    unsigned int *lpCurDMA = lpMdlPacketMem;

    if (!GameSt.ShadowTest) {
        return;
    }

    for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[770]; lpMdlMng++) {
        if (lpMdlMng->bUse && lpMdlMng->lpMdlData->lpSmdHead) {
            lpCurDMA = DrawShadowVolumeModel(lpCurDMA, lpMdlMng);
        }
    }

    lpMdlPacketMem = lpCurDMA;
}

static unsigned int *DrawShadowVolumeModel(unsigned int *lpCurDMA,
                                           struct _mdlmng *lpMdlMng) /* derived name */
{
    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 29);

    sceVu0CopyVector(*((sceVu0FVECTOR *)lpCurDMA)++, gShadowDir);

    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCShadowMake));

    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)((VMDHEAD *)lpMdlMng->lpMdlData->lpSmdHead)->lpObject->lpObjParam;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = DMA_CNT(2);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECT(2);

    *lpCurDMA++ = GIF_EOP(1);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawMng->dbBuf.draw0.zbuf1;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    return lpCurDMA;
}
