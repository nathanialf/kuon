#include "ShadowVolume.h"
#include "MdlLink.h"
#include "Packet.h"
#include "Vmd.h"

/* The link removed this one: name and type are the debug information's (docs/FINISHING.md, F19). */
static unsigned int ShadowTextureBuffer[229376];

static unsigned int *MakePresetPrimListPacket(unsigned int *, struct _vmdprimhead *);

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
