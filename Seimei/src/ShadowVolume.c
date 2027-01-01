#include "ShadowVolume.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Main.h"
#include "MdlLink.h"
#include "Packet.h"
#include "Shadow.h"
#include "Vmd.h"
#include "Vu1.h"

/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
static unsigned int ShadowTextureBuffer[229376];

static unsigned int *MakePresetPrimListPacket(unsigned int *, struct _vmdprimhead *);


























































































void SetSdlData(int Index, void *lpMdlLink)
{
    MDL_DATA *lpMdlData = &MdlData[Index];

    if (lpMdlLink)
    {
        lpMdlData->lpSmdHead = ((struct _mdllink *)lpMdlLink)->lpFile;


        RemapVmdData(lpMdlData->lpSmdHead);


        SetSmdData(lpMdlData); }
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
    for (i = 0; i < lpSmdHead->ObjectNum; i++, lpSmdObj++)
    {
        lpSmdObj->lpObjParam = (void *)lpCurDMA;









        lpPrimHead = lpSmdObj->lpPrimHead;
        while (lpPrimHead)
        {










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










    *lpCurDMA++ = GIF_EOP(lpPrimHead->PrimNum);

    *lpCurDMA++ = GIF_PRIM(1, 0x44);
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
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists lpDrawMng, Vu1ProgMCShadowMake, gShadowDir, lpMdlPacketMem, MdlMng and GameSt
 * as used, in this order, before the variable of SetSdlData, which only a function behind the last
 * one gives, and nothing left here uses them. Each of these has the one use that lists it; the
 * form of the uses and the name are derived, and what the function did is not known.
 */
DRAWMNG *DrawShadowVolume(void) /* derived name */
{
    GameSt.ShadowTest = 0;
    MdlMng[0].bUse = 0;
    lpMdlPacketMem = 0;
    gShadowDir[0] = 0.0f;
    GetMicroCodeMPG(Vu1ProgMCShadowMake);
    return lpDrawMng;
}
