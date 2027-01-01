#include "Vmd.h"
#include "Packet.h"
#include "Remap.h"
#include "Shadow.h"
#include "Tex.h"
#include "Vu1.h"
#include "sce/stddef.h"
#include "sce/string.h"

static unsigned int *MakePresetObjPacket(unsigned int *, MDL_DATA *, VMDOBJ *, unsigned short);
static unsigned int *MakePresetPrimListPacket(unsigned int *, VMDHEAD *, struct _vmdprimhead *,
                                              VMDMATERIAL *, unsigned short, VMDOBJPARAM *);
static unsigned int *MakePresetMaterialPacket(unsigned int *, VMDMATERIAL *, struct _vmdprimhead *,
                                              void *);
static unsigned int *MakePresetMorphObjPacket(unsigned int *, MDL_DATA *, VMDOBJ *, VMDOBJ **);
static unsigned int *MakePresetMorphPrimListPacket(unsigned int *, VMDHEAD *, struct _vmdprimhead *,
                                                   struct _vmdprimhead **, VMDMATERIAL *);
static unsigned int *MakePresetSpecularPacket(unsigned int *lpCurDMA, VMDMATERIAL *lpMaterial);








































void RemapVmdData(VMDHEAD *lpVmdHead)
{
    VMDOBJ *lpVmdObj;
    struct _vmdprimhead *lpVmdPrimHead;
    VMDMATERIAL *lpMaterial;
    VMDVERTEX *lpVertex;
    VMDTEXTURE *lpTexture;
    VMDLIGHTOBJ *lpLightObj;
    unsigned int i, j, k;


    REMAP(lpVmdHead, lpVmdHead->lpAp2FileName);
    REMAP(lpVmdHead, lpVmdHead->lpMaterial);
    REMAP(lpVmdHead, lpVmdHead->lpMatrix);
    REMAP(lpVmdHead, lpVmdHead->lpObject);
    REMAP(lpVmdHead, lpVmdHead->lpLightObject);
    REMAP(lpVmdHead, lpVmdHead->lpBoundBox);
    REMAP(lpVmdHead, lpVmdHead->lpHeadParam);
    REMAP(lpVmdHead, lpVmdHead->lpTexture);
    REMAP(lpVmdHead, lpVmdHead->lpHeadReserve);






    REMAP(lpVmdHead, lpVmdHead->lpPMObject);



    if (lpVmdHead->lpLightObject) {
        lpLightObj = lpVmdHead->lpLightObject;
        for (i = 0; i < lpVmdHead->LightObjectNum; i++, lpLightObj++) {
            REMAP(lpVmdHead, lpLightObj->lpLightObjParam);
        }
    }


    if (lpVmdHead->lpTexture) {
        lpTexture = lpVmdHead->lpTexture;
        for (i = 0; i < lpVmdHead->TextureNum; i++, lpTexture++) {
            REMAP(lpVmdHead, lpTexture->lpTexFileName);
            REMAP(lpVmdHead, lpTexture->lpTex0);
            REMAP(lpVmdHead, lpTexture->lpTex1);



        }
    }


    lpVmdObj = lpVmdHead->lpObject;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        REMAP(lpVmdHead, lpVmdObj->lpMatrixId);
        REMAP(lpVmdHead, lpVmdObj->lpPrimHead);
        REMAP(lpVmdHead, lpVmdObj->lpBoundBox);
        REMAP(lpVmdHead, lpVmdObj->lpObjectName);
        REMAP(lpVmdHead, lpVmdObj->lpObjParam);
        REMAP(lpVmdHead, lpVmdObj->lpTree);
        REMAP(lpVmdHead, lpVmdObj->lpObjReserve);


        lpVmdPrimHead = lpVmdObj->lpPrimHead;
        for (j = 0; j < lpVmdObj->PrimListNum; j++) {
            REMAP(lpVmdHead, lpVmdPrimHead->lpBoundBox);
            REMAP(lpVmdHead, lpVmdPrimHead->lpNext);
            REMAP(lpVmdHead, lpVmdPrimHead->lpVertex);
            REMAP(lpVmdHead, lpVmdPrimHead->lpNormal);
            REMAP(lpVmdHead, lpVmdPrimHead->lpTexCoord);
            REMAP(lpVmdHead, lpVmdPrimHead->lpColor);
            REMAP(lpVmdHead, lpVmdPrimHead->lpLightVec);
            REMAP(lpVmdHead, lpVmdPrimHead->lpSpecVec);
            REMAP(lpVmdHead, lpVmdPrimHead->lpLodVertex);
            REMAP(lpVmdHead, lpVmdPrimHead->lpNextTree);
            REMAP(lpVmdHead, lpVmdPrimHead->lpMaterial);
            REMAP(lpVmdHead, lpVmdPrimHead->lpPrimHeadReserve);
            lpVertex = lpVmdPrimHead->lpVertex;
            for (k = 0; k < lpVmdPrimHead->PrimNum; k++, lpVertex++) {
                lpVertex->MatrixId = (lpVertex->MatrixId << 2) + lpVertex->Cull;
                lpVertex->Cull = !lpVertex->Dir;
            }


            if (lpVmdObj->MatrixNum > 17) {

                lpVmdObj->MatrixNum = 17;
            }







            lpVmdPrimHead = lpVmdPrimHead->lpNext;
        }


        RemapVmdTree(lpVmdObj->lpTree, (unsigned int)lpVmdHead);
    }


    lpMaterial = lpVmdHead->lpMaterial;
    for (i = 0; i < lpVmdHead->MaterialNum; i++, lpMaterial++) {
        REMAP(lpVmdHead, lpMaterial->lpDiffuseTexture);
        REMAP(lpVmdHead, lpMaterial->lpReflectionTexture);
        REMAP(lpVmdHead, lpMaterial->lpMaterialParam);
        REMAP(lpVmdHead, lpMaterial->lpMaterialReserve);
    }





































































}






void RemapVmdTree(struct _vmdtree *lpTree, unsigned int TopAddr)
{
    if (lpTree) {
        REMAP(TopAddr, lpTree->lpBoundBox);
        REMAP(TopAddr, lpTree->lpFirstTreeNode);
        REMAP(TopAddr, lpTree->lpChild);
        REMAP(TopAddr, lpTree->lpSibling);
        REMAP(TopAddr, lpTree->lpTreeReserve);

        if (lpTree->lpChild)
            RemapVmdTree(lpTree->lpChild, TopAddr);
        if (lpTree->lpSibling) {
            RemapVmdTree(lpTree->lpSibling, TopAddr); } }
}






void SetVmdData(MDL_DATA *lpMdlData)
{
    unsigned int i;
    unsigned int *lpCurDMA;
    VMDHEAD *lpVmdHead = lpMdlData->lpVmdHead;

    sceVu0FVECTOR GeomScale = {0.0f};
    VMDOBJ *lpVmdObj, *lpLastVmdObj;
    int ObjectNum;
    unsigned char SortPrio;


    lpCurDMA = lpMdlData->lpCurrent;
























    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 29);

    GeomScale[0] = 1.0f / lpVmdHead->GeomScale;
    GeomScale[1] = 1.0f / 127.0f;
    GeomScale[3] = 255.0f;
    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)GeomScale;


    *lpCurDMA++ = DMA_RET(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;


    lpVmdObj = lpVmdHead->lpObject;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        lpVmdObj->lpObjReserve->lpObjSort = NULL;

        if (!strcmp(lpVmdObj->lpObjectName, "lip"))
            lpVmdObj->lpObjParam->MorphID = 10;
        else if (!strcmp(lpVmdObj->lpObjectName, "lip-t0"))
            lpVmdObj->lpObjParam->MorphID = 11;
        else if (!strcmp(lpVmdObj->lpObjectName, "lip-t1"))
            lpVmdObj->lpObjParam->MorphID = 12;
        else if (!strcmp(lpVmdObj->lpObjectName, "lip-t2"))
            lpVmdObj->lpObjParam->MorphID = 13;

    }

    lpLastVmdObj = lpVmdHead->lpObject;
    ObjectNum = lpVmdHead->ObjectNum - 1;

    SortPrio = 0;
    while (ObjectNum) {
        lpVmdObj = lpVmdHead->lpObject + 1;
        for (i = 1; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {

            /* A morph target is not drawn itself. */
            if (lpVmdObj->lpObjParam->MorphID % 10) {
                ObjectNum--;
                continue;
            }

            if (lpVmdObj->lpObjParam->SortPrio == SortPrio) {
                lpLastVmdObj->lpObjReserve->lpObjSort = (unsigned int *)lpVmdObj;







                lpLastVmdObj = lpVmdObj;
                ObjectNum--;
            }
        }
        SortPrio++;
    }
































    lpVmdObj = lpVmdHead->lpObject;
    lpVmdHead->lpHeadParam->Specular = 0;
    lpVmdHead->lpHeadParam->Mirror = 0;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        lpVmdObj->lpObjReserve->lpModelPacket = lpCurDMA;

        lpVmdHead->lpHeadParam->Specular |= lpVmdObj->lpObjParam->Specular;
        lpVmdHead->lpHeadParam->Mirror |= lpVmdObj->lpObjParam->Mirror;
        lpVmdObj->lpObjParam->Scissor = 0;













        lpCurDMA = MakePresetObjPacket(lpCurDMA, lpMdlData, lpVmdObj, lpMdlData->MdlType);















        if (lpVmdObj->lpObjParam->Scissor) {
            lpVmdObj->lpObjReserve->MicroCodeAddr = GetMicroCodeMPG(Vu1ProgMCScissor);
        }
        else if (lpVmdHead->lpHeadParam->PointLight) {
            if (lpVmdHead->lpHeadParam->PointLight == 1)
                lpVmdObj->lpObjReserve->MicroCodeAddr = GetMicroCodeMPG(Vu1ProgMCClipAmbi);
            else
                lpVmdObj->lpObjReserve->MicroCodeAddr = GetMicroCodeMPG(Vu1ProgMCClipJointAmbi);
        }
        else if (!lpVmdHead->lpHeadParam->ParallelLight) {
            lpVmdObj->lpObjReserve->MicroCodeAddr = GetMicroCodeMPG(Vu1ProgMCClipAmbi);
        }


        else {
            lpVmdObj->lpObjReserve->MicroCodeAddr = GetMicroCodeMPG(Vu1ProgMCClipJointLight);
        }



        switch (lpMdlData->MdlType) {
        case MDLTYPE_MAP:
        case MDLTYPE_OBJ:
            lpCurDMA = MakePresetShadowObjPacket(lpCurDMA, lpVmdObj);
            if (lpVmdObj->lpObjReserve->lpShadowPacket)
                lpMdlData->DropShadow = 1;
            break;
        }



        if (lpVmdObj->lpObjParam->MorphID != 0 && lpVmdObj->lpObjParam->MorphID % 10 == 0) {

            VMDOBJ *lpMorphObj = lpVmdHead->lpObject;
            VMDOBJ *apMorphTargetObj[3];
            int m, ID;

            memset(apMorphTargetObj, 0, sizeof(apMorphTargetObj));
            for (m = 0; m < lpVmdHead->ObjectNum; m++, lpMorphObj++) {
                if (lpMorphObj->lpObjParam->MorphID != 0) {

                    ID = lpMorphObj->lpObjParam->MorphID - lpVmdObj->lpObjParam->MorphID;
                    if (ID > 0 && ID < 4)
                        apMorphTargetObj[ID - 1] = lpMorphObj; }
            }

            lpCurDMA = MakePresetMorphObjPacket(lpCurDMA, lpMdlData, lpVmdObj, apMorphTargetObj);
        }

    }


    lpMdlData->lpCurrent = lpCurDMA;
}






static unsigned int *MakePresetObjPacket(unsigned int *lpCurDMA, MDL_DATA *lpMdlData,
                                         VMDOBJ *lpVmdObj, unsigned short MdlType)
{
    struct _vmdprimhead *lpPrimHead = lpVmdObj->lpPrimHead;

    while (lpPrimHead) {
        lpPrimHead->KickMaterial = 0;


        if (lpPrimHead->lpMaterial && lpPrimHead->lpMaterial->DummyPolyId == 255) {
            if (lpPrimHead->lpMaterial) {


                if (lpPrimHead->lpMaterial->lpReflectionTexture && !lpVmdObj->lpObjParam->Scissor)
                    lpPrimHead->KickMaterial = 1;

                lpCurDMA = MakePresetMaterialPacket(lpCurDMA, lpPrimHead->lpMaterial, lpPrimHead,
                                                    lpMdlData->lpTexList);


                if (lpPrimHead->KickMaterial && lpVmdObj->lpObjParam) {
                    if (lpVmdObj->lpObjParam->TexScroll != 0 &&
                        lpVmdObj->lpObjParam->TexScroll < 200)
                        lpVmdObj->lpObjParam->TexScroll += 200;
                }















                if (lpVmdObj->lpObjParam->Specular) {
                    lpCurDMA = MakePresetSpecularPacket(lpCurDMA, lpPrimHead->lpMaterial);
                }
            }


            lpCurDMA = MakePresetPrimListPacket(lpCurDMA, lpMdlData->lpVmdHead, lpPrimHead,
                                                lpPrimHead->lpMaterial, MdlType, lpVmdObj->lpObjParam);
        }
        lpPrimHead = lpPrimHead->lpNext;
    }


    *lpCurDMA++ = DMA_RET(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    return lpCurDMA;
}




static unsigned int *MakePresetPrimListPacket(unsigned int *lpCurDMA, VMDHEAD *lpVmdHead,
                                              struct _vmdprimhead *lpPrimHead,
                                              VMDMATERIAL *lpMaterial, unsigned short MdlType,
                                              VMDOBJPARAM *lpObjParam)
{
    unsigned int PrimReg;
    unsigned int PrimQWC;
    unsigned int Scissor = lpObjParam->Scissor != 0;




    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 14);


    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpPrimHead;




    *lpCurDMA++ = DMA_CNT(Scissor + 1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, Scissor + 1, VIF_TOP | 15);






    PrimReg = 12;
    if (lpVmdHead->lpHeadParam->Fog) { PrimReg |= 32; }

    switch (MdlType) {
    case MDLTYPE_MAP:
        if (lpMaterial && lpMaterial->AlphaBlend.Abe) PrimReg |= 64;
        break;
    default:

        PrimReg |= 64;
        break;
    }

    if (lpMaterial && lpMaterial->lpDiffuseTexture) { PrimReg |= 16; }


    *lpCurDMA++ = GIF_EOP(lpPrimHead->PrimNum);
    *lpCurDMA++ = GIF_PRIM(3, PrimReg);
    *lpCurDMA++ = 0x412;
    *lpCurDMA++ = 0;

    if (lpObjParam->Scissor) {


        *lpCurDMA++ = GIF_EOP(lpPrimHead->PrimNum);
        *lpCurDMA++ = GIF_PRIM(3, PrimReg | 5);
        *lpCurDMA++ = 0x412;
        *lpCurDMA++ = 0;
    }


    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_STCYCL(1, 4);




    PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDVERTEX));
    *lpCurDMA++ = DMA_REF(PrimQWC);
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpVertex;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_16, lpPrimHead->PrimNum, VIF_TOP | (Scissor + 16));



    if (lpVmdHead->PrimNodeFormat == 0x97A5) {
        PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDNORMAL));


        *lpCurDMA++ = DMA_REF(PrimQWC);
        *lpCurDMA++ = (unsigned int)lpPrimHead->lpNormal;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V3_8, lpPrimHead->PrimNum, VIF_TOP | (Scissor + 17));
    }



    PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDTEXCOORD));
    /* The selector and the case are derived: a switch emptied of its work leaves no bytes. */ switch (lpVmdHead->PrimNodeFormat) { case 0x97A5:
        break; }
    *lpCurDMA++ = DMA_REF(PrimQWC);
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpTexCoord;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V2_16, lpPrimHead->PrimNum, VIF_TOP | (Scissor + 18));





    PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDCOLOR));
    *lpCurDMA++ = DMA_REF(PrimQWC);
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpColor;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_8, lpPrimHead->PrimNum, VIF_TOP | VIF_USN | (Scissor + 19));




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







static unsigned int *MakePresetMaterialPacket(unsigned int *lpCurDMA, VMDMATERIAL *lpMaterial,
                                              struct _vmdprimhead *lpPrimHead, void *lpTexList)
{
    TEX_MNG *lpTexMng;
    TM2_PICTURE *lpTm2;
    sceGsTex0 dummytex0;
    sceGsTex1 dummytex1;
    if (!lpMaterial->AlphaBlend.Abe) {
        lpMaterial->AlphaBlend.Alpha.A = 0;
        lpMaterial->AlphaBlend.Alpha.B = 1;
        lpMaterial->AlphaBlend.Alpha.C = 0;
        lpMaterial->AlphaBlend.Alpha.D = 1;
    }


    if (lpMaterial->lpDiffuseTexture) {
        if (lpMaterial->lpDiffuseTexture->lpTexFileName) {

            lpTexMng = GetTexMngByName(lpTexList, lpMaterial->lpDiffuseTexture->lpTexFileName);

            if (lpTexMng) {
                lpTm2 = lpTexMng->lpTm2;



                *lpCurDMA++ = DMA_CNT(5);
                *lpCurDMA++ = 0;

                *lpCurDMA++ = 0;
                *lpCurDMA++ = VIF_UNPACK(V4_32, 5, VIF_TOP | VIF_USN);



                *lpCurDMA++ = GIF_EOP(4);
                *lpCurDMA++ = 0x10000000;
                *lpCurDMA++ = 14;
                *lpCurDMA++ = 0;


                lpTm2->tex0.CLD = 1;

                *((unsigned long *)lpCurDMA)++ = 0;
                *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
                *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpTm2->tex1;
                *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
                *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpTm2->tex0;
                *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
                *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpMaterial->AlphaBlend.Alpha;
                *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;


                if (lpPrimHead->KickMaterial) {
                    lpTexMng =
                        GetTexMngByName(lpTexList, lpMaterial->lpReflectionTexture->lpTexFileName);
                    if (lpTexMng) {
                        lpTm2 = lpTexMng->lpTm2;



                        *lpCurDMA++ = DMA_CNT(3);
                        *lpCurDMA++ = 0;

                        *lpCurDMA++ = 0;
                        *lpCurDMA++ = VIF_UNPACK(V4_32, 3, VIF_TOP | VIF_USN | 6);



                        *lpCurDMA++ = GIF_EOP(2);
                        *lpCurDMA++ = 0x10000000;
                        *lpCurDMA++ = 14;
                        *lpCurDMA++ = 0;




                        *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpTm2->tex0;
                        *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;

                        if (lpMaterial->lpMaterialParam && lpMaterial->lpMaterialParam->UseCompTex) {
                            *((unsigned long *)lpCurDMA)++ = GS_ALPHA(1, 2, 0, 2, 128);
                            *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
                        }

                        else {
                            *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 2, 2, 1, 128);
                            *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
                        }
                    }
                    else {
                        lpPrimHead->KickMaterial = 0;
                    }
                }

                return lpCurDMA;
            }
        }
    }







    lpPrimHead->KickMaterial = 0;

    memset(&dummytex0, 0, sizeof(dummytex0));
    memset(&dummytex1, 0, sizeof(dummytex1));


    *lpCurDMA++ = DMA_CNT(5);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 5, VIF_TOP | VIF_USN);



    *lpCurDMA++ = GIF_EOP(4);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&dummytex1;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&dummytex0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpMaterial->AlphaBlend.Alpha;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;


    return lpCurDMA;
}




/* The specular colour and power of a material. */
static unsigned int *MakePresetSpecularPacket(unsigned int *lpCurDMA,
                                              VMDMATERIAL *lpMaterial) /* derived name */
{
    sceVu0FVECTOR SpecParam;
    sceVu0FVECTOR SpecColor;

    SpecParam[0] = lpMaterial->SpecularLevel;
    SpecParam[1] = 1.0f - lpMaterial->SpecularExp / 2.0f;
    SpecParam[2] = lpMaterial->SpecularExp / 2.0f;
    SpecColor[0] = lpMaterial->SpecularColor[0];
    SpecColor[1] = lpMaterial->SpecularColor[1];
    SpecColor[2] = lpMaterial->SpecularColor[2];

    *lpCurDMA++ = DMA_CNT(2);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 2, VIF_TOP | 12);
    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)SpecParam;
    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)SpecColor;

    return lpCurDMA;
}
















static unsigned int *MakePresetMorphObjPacket(unsigned int *lpCurDMA, MDL_DATA *lpMdlData,
                                              VMDOBJ *lpVmdObj, VMDOBJ **apMorphTargetObj)
{
    struct _vmdprimhead *lpPrimHead = lpVmdObj->lpPrimHead;
    struct _vmdprimhead *apMorphTargetPrim[3];
    int i;


    lpVmdObj->lpObjReserve->lpMorphPacket = lpCurDMA;

    for (i = 0; i < 3; i++) {
        if (apMorphTargetObj[i])
            apMorphTargetPrim[i] = apMorphTargetObj[i]->lpPrimHead;
        else
            apMorphTargetPrim[i] = NULL;
    }

    while (lpPrimHead) {
        lpPrimHead->KickMaterial = 0;


        if (lpPrimHead->lpMaterial && lpPrimHead->lpMaterial->DummyPolyId == 255) {
            if (lpPrimHead->lpMaterial) {


                if (lpPrimHead->lpMaterial->lpReflectionTexture && !lpVmdObj->lpObjParam->Scissor)
                    lpPrimHead->KickMaterial = 1;

                lpCurDMA = MakePresetMaterialPacket(lpCurDMA, lpPrimHead->lpMaterial, lpPrimHead,
                                                    lpMdlData->lpTexList);


                if (lpPrimHead->KickMaterial && lpVmdObj->lpObjParam) {
                    if (lpVmdObj->lpObjParam->TexScroll != 0 &&
                        lpVmdObj->lpObjParam->TexScroll < 200)
                        lpVmdObj->lpObjParam->TexScroll += 200;
                }







                if (lpVmdObj->lpObjParam->Specular) {
                    lpCurDMA = MakePresetSpecularPacket(lpCurDMA, lpPrimHead->lpMaterial);
                }
            }


            lpCurDMA = MakePresetMorphPrimListPacket(lpCurDMA, lpMdlData->lpVmdHead, lpPrimHead,
                                                     apMorphTargetPrim, lpPrimHead->lpMaterial);
        }
        lpPrimHead = lpPrimHead->lpNext;
        for (i = 0; i < 3; i++) {
            if (apMorphTargetPrim[i]) apMorphTargetPrim[i] = apMorphTargetPrim[i]->lpNext;
        }
    }


    *lpCurDMA++ = DMA_RET(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    return lpCurDMA;
}
/* Turns the vertices of a morph target into differences from the base's, once. */ static void SetMorphVertex(VMDVERTEX *lpTarget, VMDVERTEX *lpBase, unsigned char VertexNum) /* derived name */
{
    while (VertexNum--) {
        if (!lpTarget->Morph) {
            lpTarget->Vertex[0] -= lpBase->Vertex[0];
            lpTarget->Vertex[1] -= lpBase->Vertex[1];
            lpTarget->Vertex[2] -= lpBase->Vertex[2];
            lpTarget->Morph = 1;
        }
        lpTarget++;
        lpBase++;
    }
}
static unsigned int *MakePresetMorphPrimListPacket(unsigned int *lpCurDMA, VMDHEAD *lpVmdHead, struct _vmdprimhead *lpPrimHead, struct _vmdprimhead **apMorphTargetPrim, VMDMATERIAL *lpMaterial) {
    unsigned int PrimReg;
    unsigned int PrimQWC;
    int i;
    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 14);


    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpPrimHead;




    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 15);


    PrimReg = 12;
    if (lpVmdHead->lpHeadParam->Fog) { PrimReg |= 32; }
    PrimReg |= 64;

    if (lpMaterial && lpMaterial->lpDiffuseTexture) { PrimReg |= 16; }


    *lpCurDMA++ = GIF_EOP(lpPrimHead->PrimNum);
    *lpCurDMA++ = GIF_PRIM(3, PrimReg);
    *lpCurDMA++ = 0x412;
    *lpCurDMA++ = 0;


    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_STCYCL(1, 7);




    PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDVERTEX));
    *lpCurDMA++ = DMA_REF(PrimQWC);
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpVertex;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_16, lpPrimHead->PrimNum, VIF_TOP | 16);

    for (i = 0; i < 3; i++) {
        if (apMorphTargetPrim[i]) {


            SetMorphVertex(apMorphTargetPrim[i]->lpVertex, lpPrimHead->lpVertex,
                           lpPrimHead->PrimNum);
            *lpCurDMA++ = DMA_REF(PrimQWC);
            *lpCurDMA++ = (unsigned int)apMorphTargetPrim[i]->lpVertex;

            *lpCurDMA++ = 0;
            *lpCurDMA++ = VIF_UNPACK(V4_16, lpPrimHead->PrimNum, VIF_TOP | (i + 17));
        }
    }


    if (lpVmdHead->PrimNodeFormat == 0x97A5) {
        PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDNORMAL));


        *lpCurDMA++ = DMA_REF(PrimQWC);
        *lpCurDMA++ = (unsigned int)lpPrimHead->lpNormal;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V3_8, lpPrimHead->PrimNum, VIF_TOP | 20);
    }












    PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDTEXCOORD));
    /* The selector and the case are derived: a switch emptied of its work leaves no bytes. */ switch (lpVmdHead->PrimNodeFormat) { case 0x97A5:
        break; }
    *lpCurDMA++ = DMA_REF(PrimQWC);
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpTexCoord;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V2_16, lpPrimHead->PrimNum, VIF_TOP | 21);














    PrimQWC = QWC(lpPrimHead->PrimNum * sizeof(VMDCOLOR));
    *lpCurDMA++ = DMA_REF(PrimQWC);
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpColor;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_8, lpPrimHead->PrimNum, VIF_TOP | VIF_USN | 22);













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
