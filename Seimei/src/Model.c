#include "Model.h"
#include "AniFile.h"
#include "Anim.h"
#include "Binder.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "DrawMng.h"
#include "Dss.h"
#include "File.h"
#include "Hmd.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "MdlLink.h"
#include "Memory.h"
#include "Mirror.h"
#include "Packet.h"
#include "Param.h"
#include "ShadowVolume.h"
#include "Tex.h"
#include "Vmd.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/string.h"

struct _mdlmng MdlMng[MDLMNG_MAX];
MDL_DATA MdlData[MDLDATA_MAX];
static unsigned int MdlPacketMem[524288] __attribute__((aligned(16)));
static unsigned int TmpMdlBuf[98304] __attribute__((aligned(16)));
static unsigned int TmpTexBuf[8192] __attribute__((aligned(16)));
static unsigned int FrdFixTexPacketBuf[2][220] __attribute__((aligned(16)));
static unsigned int FrdFixMdlPacketBuf[2][11812] __attribute__((aligned(16)));
unsigned int *lpMdlPacketMem = NULL;
static unsigned int MdlPacketMemID = 0;

static void SetMdlType(MDL_DATA *lpMdlData);
static void RemakeTexPacket(MDL_DATA *lpMdlData);
static void RemakeMdlPacket(MDL_DATA *lpMdlData);

void InitMdlMng(void)
{
    struct _mdlmng *lpMdlMng;


























































    for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[MDLMNG_MAX]; lpMdlMng++) {
        lpMdlMng->bUse = 0;
    }
}






void ReadMdlBndFile(char *filename, int Index, void *lpFixBuf)
{
    MDL_DATA *lpMdlData = &MdlData[Index];

    if (lpFixBuf == NULL) {
        ReadBinderFile(filename, &lpMdlData->lpBndFile, Index, FILETYPE_MDL_BND);
    }
    else {
        lpMdlData->lpBndFile = lpFixBuf;
        ReadBinderFile(filename, &lpMdlData->lpBndFile, Index, FILETYPE_MDL_BND | FILETYPE_FIXBUF);
    }
}






void SetMdlBndFile(int Index)
{
    MDL_DATA *lpMdlData = &MdlData[Index];





    lpMdlData->lpTexList = (void *)GetBindOffsetByIndex(lpMdlData->lpBndFile, 1);
    RemapMdlLink(lpMdlData->lpTexList);
    SetTexList(lpMdlData->lpTexList, 1);












    lpMdlData->lpMdlFile = (void *)GetBindOffsetByIndex(lpMdlData->lpBndFile, 0);











    RemapMdlLink(lpMdlData->lpMdlFile);
    SetMdlData(Index, lpMdlData->lpMdlFile);
    if (lpMdlData->lpMdlFile) {


        lpMdlData->lpAniFile = (void *)GetBindOffsetByIndex(lpMdlData->lpBndFile, 2);
        RemapMdlLink(lpMdlData->lpAniFile);
        SetAniData(Index, lpMdlData->lpAniFile);


        lpMdlData->lpHdlFile = (void *)GetBindOffsetByIndex(lpMdlData->lpBndFile, 3);
        RemapMdlLink(lpMdlData->lpHdlFile);
        SetHdlData(Index, lpMdlData->lpHdlFile);







        lpMdlData->lpSdlFile = ((struct _mdllink *)lpMdlData->lpMdlFile)->lpNextNode;
        SetSdlData(Index, lpMdlData->lpSdlFile);


        lpMdlData->lpDss = (void *)GetBindOffsetByIndex(lpMdlData->lpBndFile, 4);


        lpMdlData->lpPrm = (void *)GetBindOffsetByIndex(lpMdlData->lpBndFile, 5);


        RemakeTexPacket(lpMdlData);


        RemakeMdlPacket(lpMdlData); }
}
























void SetMdlData(int Index, void *lpMdlLink)
{
    MDL_DATA *lpMdlData = &MdlData[Index];

    if (lpMdlLink == NULL) return;
    if (lpMdlData->lpVmdHead)
        return;





    SetMdlType(lpMdlData);

    lpMdlData->lpVmdHead = ((struct _mdllink *)lpMdlLink)->lpFile;


    RemapVmdData(lpMdlData->lpVmdHead);





    lpMdlData->MdlPacketSize = sizeof(TmpMdlBuf);

    lpMdlData->TexPacketSize = sizeof(TmpTexBuf);








    lpMdlData->lpPacket = TmpMdlBuf;
    lpMdlData->lpCurrent = lpMdlData->lpPacket;
    lpMdlData->lpTexPacket = TmpTexBuf;
    lpMdlData->lpTexCurrent = lpMdlData->lpTexPacket;



    SetMdlTexListPacket(lpMdlData);


    SetVmdData(lpMdlData);


    SetDummyPolyData(lpMdlData);


    switch (lpMdlData->MdlType) {
    case MDLTYPE_MY:
    case MDLTYPE_DRAMA:
    case MDLTYPE_SFX:
    case MDLTYPE_WEP:
        SetObjectParamMirror(lpMdlData);
        break;
    }
}






static void SetMdlType(MDL_DATA *lpMdlData)
{
    int MdlNo = lpMdlData - MdlData;

    if (MdlNo < MDLDATA_ENE) {
        lpMdlData->MdlType = MDLTYPE_MY;
        lpMdlData->MdlNo = MdlNo;
    }
    else if (MdlNo < MDLDATA_EQUIP) {
        lpMdlData->MdlType = MDLTYPE_ENE;
        lpMdlData->MdlNo = MdlNo - MDLDATA_ENE;
    }
    else if (MdlNo < MDLDATA_MAP) {
        lpMdlData->MdlType = MDLTYPE_EQUIP;
        lpMdlData->MdlNo = MdlNo - MDLDATA_EQUIP;
    }
    else if (MdlNo < MDLDATA_OBJ) {
        lpMdlData->MdlType = MDLTYPE_MAP;
        lpMdlData->MdlNo = MdlNo - MDLDATA_MAP;
    }
    else if (MdlNo < MDLDATA_DRAMA) {
        lpMdlData->MdlType = MDLTYPE_OBJ;
        lpMdlData->MdlNo = MdlNo - MDLDATA_OBJ;
    }
    else if (MdlNo < MDLDATA_SFX) {
        lpMdlData->MdlType = MDLTYPE_DRAMA;
        lpMdlData->MdlNo = MdlNo - MDLDATA_DRAMA;
    }
    else if (MdlNo < MDLDATA_WEP) {
        lpMdlData->MdlType = MDLTYPE_SFX;
        lpMdlData->MdlNo = MdlNo - MDLDATA_SFX;
    }
    else if (MdlNo < MDLDATA_271) {
        lpMdlData->MdlType = MDLTYPE_WEP;
        lpMdlData->MdlNo = MdlNo - MDLDATA_WEP;
    }
    else if (MdlNo < MDLDATA_MENU) {
        lpMdlData->MdlType = MDLTYPE_8;
        lpMdlData->MdlNo = MdlNo - MDLDATA_271;
    }
    else if (MdlNo < MDLDATA_ITEM) {
        lpMdlData->MdlType = MDLTYPE_MENU;
        lpMdlData->MdlNo = MdlNo - MDLDATA_MENU;
    }
    else {
        lpMdlData->MdlType = MDLTYPE_ITEM;
        lpMdlData->MdlNo = MdlNo - MDLDATA_ITEM;
    }
}
























unsigned int SetMdlMng(struct _mdlmng *lpMdlMng, MDL_DATA *lpMdlData)
{
    VMDHEAD *lpVmdHead;
    unsigned short animId;
    if (lpMdlMng == NULL || lpMdlData == NULL) return 0;
    if (lpMdlMng->bUse) {

        return 0;
    }

    memset(lpMdlMng, 0, sizeof(struct _mdlmng));


    lpMdlMng->lpMdlData = lpMdlData;

    lpVmdHead = lpMdlData->lpVmdHead;
    if (lpVmdHead == NULL) return 0;








    lpMdlMng->bUse = 1;










    lpMdlMng->lpObjMat = MemAllocAlign(lpVmdHead->ObjectNum * sizeof(sceVu0FMATRIX), 64);

    if (lpMdlMng->lpMdlData->lpSmdHead)









        lpMdlMng->lpShadowMat = MemAllocAlign(lpVmdHead->ObjectNum * sizeof(sceVu0FMATRIX), 64);




    lpMdlMng->Alpha = 1.0f;


    lpMdlMng->HitSize = 0.5f;
    lpMdlMng->HitHigh = 1.6f;
    lpMdlMng->ShadowSize = 1.0f;
    lpMdlMng->ShadowHigh = 0.0f;


    lpMdlMng->AnimSpeed = 1.0f;
    if (lpMdlData->lpAniHead) {
        animId = 0;
        InitAnimCtrl(lpMdlMng);
        while (!ChangeAnimParam(lpMdlMng, animId, 0.0f)) animId++;

        SetAnimInitData(lpMdlMng);








    }









    else {
        lpMdlMng->lpLocalMat = MemAllocAlign(lpVmdHead->ObjectNum * sizeof(sceVu0FMATRIX), 64);

        PlayNoAnim(lpMdlMng);
    }


    lpMdlMng->Pos[0] = 0.0f;
    lpMdlMng->Pos[1] = 0.0f;
    lpMdlMng->Pos[2] = 0.0f;
    lpMdlMng->Pos[3] = 1.0f;
    lpMdlMng->Ang[0] = 0.0f;
    lpMdlMng->Ang[1] = 0.0f;
    lpMdlMng->Ang[2] = 0.0f;
    lpMdlMng->Ang[3] = 1.0f;
    lpMdlMng->Scl[0] = 1.0f;
    lpMdlMng->Scl[1] = 1.0f;
    lpMdlMng->Scl[2] = 1.0f;
    lpMdlMng->Scl[3] = 1.0f;

    sceVu0CopyVector(lpMdlMng->PosB, lpMdlMng->Pos);
    sceVu0CopyVector(lpMdlMng->AngB, lpMdlMng->Ang);

    FlushCache(0);







    if (lpMdlMng->lpMdlData->lpDss) SetDss(lpMdlMng);

    lpMdlMng->Priority = lpVmdHead->lpHeadParam->AlphaSort;




























    lpMdlMng->DrawRegs.TEST = 0x5100D;
    lpMdlMng->DrawRegs.ZMSK = 0;


    if (GetClothDataId(lpMdlMng) > 0) {

        CsMngMakeRtaData((unsigned int)lpMdlMng);

        SetClothJointFlag(lpMdlMng);
    }

    return 1;
}






void FreeMdlData(MDL_DATA *lpMdlData, int bDataFree)
{
    if (lpMdlData == NULL)
        return;

    if (lpMdlData->MdlType != MDLTYPE_EQUIP || GameSt.GameMode == GAME_MODE_MINIGAME) {
        MemFree(lpMdlData->lpPacket);
        MemFree(lpMdlData->lpTexPacket);
    }


    FreeTexList(lpMdlData->lpTexList);
    if (bDataFree) MemFree(lpMdlData->lpBndFile);

    memset(lpMdlData, 0, sizeof(MDL_DATA));
}






void FreeMdlMng(struct _mdlmng *lpMdlMng)
{
    if (!lpMdlMng->bUse)
        return;







    MemFree(lpMdlMng->lpObjMat);
    lpMdlMng->lpObjMat = NULL;
    if (lpMdlMng->lpShadowMat) {
        MemFree(lpMdlMng->lpShadowMat);
        lpMdlMng->lpShadowMat = NULL;
    }
    if (lpMdlMng->lpLocalMat) {
        MemFree(lpMdlMng->lpLocalMat);
        lpMdlMng->lpLocalMat = NULL;
    }
    if (lpMdlMng->lpShiftTexPacket) {
        MemFree(lpMdlMng->lpShiftTexPacket);
        lpMdlMng->lpShiftTexPacket = NULL;
    }
    MemFree(lpMdlMng->lpAnimCtrl);
    lpMdlMng->lpAnimCtrl = NULL;

    if (lpMdlMng->lpMdlData->lpDss) FreeDss(lpMdlMng);


    if (GetClothDataId(lpMdlMng) > 0) {
        CsMngFreeRtaData((unsigned int)lpMdlMng);
    }

    lpMdlMng->bUse = 0;
}






void FreeAllMdlMng(void)
{
    struct _mdlmng *lpMdlMng;

    for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[MDLMNG_MAX]; lpMdlMng++)
        if (lpMdlMng->bUse) {
            FreeMdlMng(lpMdlMng);
        }
}

/* The packet memory is two halves, one being built while the other is sent.  Derived name. */
#define MDL_PACKET_HALF(id) (&MdlPacketMem[(id) * sizeof(MdlPacketMem) / sizeof(unsigned int) / 2])



void ResetMdlPacketMem(void)
{
    MdlPacketMemID = 0;
    lpMdlPacketMem = MDL_PACKET_HALF(MdlPacketMemID);
}






void KickMdlPacket(void)
{ unsigned int *lpDMA; unsigned int *lpPacket;
    if (lpMdlPacketMem) {

        lpDMA = MDL_PACKET_HALF(MdlPacketMemID);

        lpPacket = lpMdlPacketMem;
        lpPacket[0] = DMA_END(0);
        lpPacket[1] = 0;
        lpPacket[2] = 0;
        lpPacket[3] = 0;








        FlushCache(0);
        while (*D1_CHCR & 0x100)
            ;


        *D1_QWC = 0;
        *D1_MADR = 0;
        *D1_TADR = (int)lpDMA;
        *D1_CHCR = 0x145;
    }

    MdlPacketMemID = 1 - MdlPacketMemID;
    lpMdlPacketMem = MDL_PACKET_HALF(MdlPacketMemID);
}

/* The link removed this function.  The debug information's order of the file's variables has a use of
   lpDrawMng here.  Name, member and the form of the statement are derived; the rest of its text is not
   known. */
void AddMdlPolyNum(void) /* derived name */
{
    lpDrawMng->TotalPolyNum++;
}

static void RemakeTexPacket(MDL_DATA *lpMdlData)
{
    lpMdlData->TexPacketSize =
        (lpMdlData->lpTexCurrent - lpMdlData->lpTexPacket) * sizeof(unsigned int);
    lpMdlData->lpTexPacket = NULL;
    if (lpMdlData->MdlType == MDLTYPE_EQUIP && GameSt.GameMode != GAME_MODE_MINIGAME) {
        memset(FrdFixTexPacketBuf[lpMdlData->MdlNo], 0, sizeof(FrdFixTexPacketBuf[0]));
        lpMdlData->lpTexPacket = FrdFixTexPacketBuf[lpMdlData->MdlNo];
    }
    else {
        lpMdlData->lpTexPacket = MemAlloc(lpMdlData->TexPacketSize);
    }
    lpMdlData->lpTexCurrent = lpMdlData->lpTexPacket;
    SetMdlTexListPacket(lpMdlData);
}

static void RemakeMdlPacket(MDL_DATA *lpMdlData)
{
    lpMdlData->MdlPacketSize = (lpMdlData->lpCurrent - lpMdlData->lpPacket) * sizeof(unsigned int);
    lpMdlData->lpPacket = NULL;
    if (lpMdlData->MdlType == MDLTYPE_EQUIP && GameSt.GameMode != GAME_MODE_MINIGAME) {
        memset(FrdFixMdlPacketBuf[lpMdlData->MdlNo], 0, sizeof(FrdFixMdlPacketBuf[0]));
        lpMdlData->lpPacket = FrdFixMdlPacketBuf[lpMdlData->MdlNo];
    } else {
        lpMdlData->lpPacket = MemAlloc(lpMdlData->MdlPacketSize);
    }
    lpMdlData->lpCurrent = lpMdlData->lpPacket;
    SetVmdData(lpMdlData);
    if (lpMdlData->lpSdlFile)
        SetSmdData(lpMdlData);
}















































































































































void SetMdlFade(struct _mdlmng *lpMdlMng, unsigned char Type, float FadeStep)
{
    lpMdlMng->FadeType = Type;
    lpMdlMng->FadeStep = FadeStep;
}






void MdlFadeProc(struct _mdlmng *lpMdlMng)
{
    switch (lpMdlMng->FadeType) {
    case 0:
        break;
    case 1:
        lpMdlMng->Alpha += lpMdlMng->FadeStep;
        if (lpMdlMng->Alpha >= 1.0f) {
            lpMdlMng->Alpha = 1.0f;
            lpMdlMng->FadeType = 0;
        }
        break;
    case 2:
        lpMdlMng->Alpha -= lpMdlMng->FadeStep;
        if (lpMdlMng->Alpha <= 0.0f) {
            lpMdlMng->Alpha = 0.0f;
            lpMdlMng->FadeType = 0;
        }
        break;
    }
}








int GetClothDataId(struct _mdlmng *lpMdlMng)
{
    return lpMdlMng->bUse ? ((VMDHEAD *)lpMdlMng->lpMdlData->lpVmdHead)->lpHeadParam->ClothDataID
                          : -1;


}


































































void SetModelEraseByMapDraw(struct _mdlmng *lpMdlMng)
{
    unsigned char EraseFlag = 0;
    int Map0Index = lpMdlMng->lpHitMap[0] - MdlMng;
    int Map1Index = lpMdlMng->lpHitMap[1] - MdlMng;

    lpMdlMng->bEraseByMapDraw = 0;

    if (lpMdlMng->lpHitMap[0] && lpMdlMng->lpHitMap[1]) {
        if (!CheckDrawMapByCamParam(Map0Index) && !CheckDrawMapByCamParam(Map1Index))
            EraseFlag = 1; }
    else if (lpMdlMng->lpHitMap[0]) {
        if (!CheckDrawMapByCamParam(Map0Index))
            EraseFlag = 1; }
    else if (lpMdlMng->lpHitMap[1]) {
        if (!CheckDrawMapByCamParam(Map1Index)) EraseFlag = 1;
    }
    lpMdlMng->bEraseByMapDraw = EraseFlag;
}






void SetModelTargetToPos(struct _mdlmng *lpMdlMng, float *Pos)
{
    float xx, zz;
    float angY, dist;
    lpMdlMng->Target.lpMdl = NULL;

    xx = Pos[0] - lpMdlMng->Pos[0];
    zz = Pos[2] - lpMdlMng->Pos[2];

    angY = Math_VectorToAngle(-xx, -zz);
    dist = sqrtf(xx * xx + zz * zz);

    lpMdlMng->Target.angY = angY;
    lpMdlMng->Target.distXZ = dist;
}






void SetModelTargetToModel(struct _mdlmng *lpMdlMng, struct _mdlmng *lpTarget)
{
    float xx, zz;
    float angY, dist;
    lpMdlMng->Target.lpMdl = lpTarget;

    xx = lpTarget->Pos[0] - lpMdlMng->Pos[0];
    zz = lpTarget->Pos[2] - lpMdlMng->Pos[2];

    angY = Math_VectorToAngle(-xx, -zz);
    dist = sqrtf(xx * xx + zz * zz);

    lpMdlMng->Target.angY = angY;
    lpMdlMng->Target.distXZ = dist;
}






void SetModelWorldMatrix(struct _mdlmng *lpMdlMng, sceVu0FMATRIX w_mat)
{
    lpMdlMng->bUseWorldMat = 1;
    sceVu0CopyMatrix(lpMdlMng->WorldMat, w_mat);
}

/* A packed component and its scale.  Derived name: the image has no copy of this function. */
static float FixToFloat(short Value, float Scl)
{
    return Value * Scl;
}
void SetDummyPolyData(MDL_DATA *lpMdlData)
{ int i, j, k, l;
    int dmyNum;
    VMDHEAD *lpVmdHead = lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj;
    struct _vmdprimhead *lpPrimHead;
    VMDVERTEX *lpVertex;
    VMDNORMAL *lpNormal;
    VMDCOLOR *lpColor;
    DMY_POLY *lpDmyPoly;
    float VerScl = 1.0f / lpVmdHead->GeomScale;
    sceVu0FVECTOR Pos;


    lpMdlData->DmyPolyNum = 0;

    lpVmdObj = lpVmdHead->lpObject;
    for (i = 0; i < lpVmdHead->ObjectNum; i++) {
        lpPrimHead = lpVmdObj->lpPrimHead;
        for (j = 0; j < lpVmdObj->PrimListNum; j++) {
            if (lpPrimHead->lpMaterial && lpPrimHead->lpMaterial->DummyPolyId != 255) {

                dmyNum = lpPrimHead->PrimNum / 3;

                for (k = 0; k < dmyNum; k++) {



                    lpDmyPoly = &lpMdlData->DmyPoly[lpMdlData->DmyPolyNum];

                    lpDmyPoly->ObjectId = lpVmdObj->ObjectId;


                    lpVertex = &lpPrimHead->lpVertex[k * 3];
                    lpNormal = &lpPrimHead->lpNormal[k * 3];
                    lpColor = &lpPrimHead->lpColor[k * 3];



                    if (lpColor->Color[0] == 255) { lpDmyPoly->Type = 0; } else {
                        if (lpColor->Color[0] == 0) lpDmyPoly->Type = 1;



                    }

                    lpDmyPoly->Id = lpColor->Color[2];


                    VECTOR_SET(Pos, 0.0f, 0.0f, 0.0f, 1.0f);
                    for (l = 0; l < 3; l++, lpVertex++) {
                        Pos[0] += FixToFloat(lpVertex->Vertex[0], VerScl);
                        Pos[1] += FixToFloat(lpVertex->Vertex[1], VerScl);
                        Pos[2] += FixToFloat(lpVertex->Vertex[2], VerScl);
                    }
                    Pos[0] /= 3.0f;
                    Pos[1] /= 3.0f;
                    Pos[2] /= 3.0f;
                    lpDmyPoly->Pos[0] = Pos[0];
                    lpDmyPoly->Pos[1] = Pos[1];
                    lpDmyPoly->Pos[2] = Pos[2];
                    lpDmyPoly->Pos[3] = 1.0f;


                    lpDmyPoly->Nrm[0] = FixToFloat(lpNormal->Normal[0], 1.0f / 127.0f);
                    lpDmyPoly->Nrm[1] = FixToFloat(lpNormal->Normal[1], 1.0f / 127.0f);
                    lpDmyPoly->Nrm[2] = FixToFloat(lpNormal->Normal[2], 1.0f / 127.0f);
                    lpDmyPoly->Nrm[3] = 1.0f;

                    lpMdlData->DmyPolyNum++;
                }
            }

            lpPrimHead = lpPrimHead->lpNext;
        }
        lpVmdObj++; }
}

DMY_POLY *GetDummyPolyData(MDL_DATA *lpMdlData, unsigned char type, unsigned char id)
{
    int i;







    for (i = 0; i < lpMdlData->DmyPolyNum; i++) {
        if (type == 255 || lpMdlData->DmyPoly[i].Type == type)
            if (lpMdlData->DmyPoly[i].Id == id)
                return &lpMdlData->DmyPoly[i];
    }






    return NULL;
}


















int GetMdlCtrlId(struct _mdlmng *lpMdlMng)
{
    MAP_PARTS_INFO *lpParts = lpMdlMng->lpParts;
    if (lpParts)
        return ((struct _EVT_DATA_ST *)lpParts->MapObjData)->CtrlId;
    return -1;
}
