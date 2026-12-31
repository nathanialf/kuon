#include "Map.h"
#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "Drama.h"
#include "Draw.h"
#include "Ene.h"
#include "Event.h"
#include "Fade.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MathUtil.h"
#include "Memory.h"
#include "MovePath.h"
#include "My.h"
#include "MyAct.h"
#include "Object.h"
#include "Pad.h"
#include "Param.h"
#include "Script.h"
#include "Sound/SndVoice.h"
#include "String.h"
#include "Tex.h"
#include "menu/KuonMenu.h"
#include "sfx/Sfx.h"
#include "sce/stdlib.h"
#include "sce/string.h"

/* The light of the map, behind the header. */
typedef struct {
    unsigned int unused0;
    unsigned char MapAmbR;
    unsigned char MapAmbG;
    unsigned char MapAmbB;
    unsigned char unused1;
    unsigned char glare;
    unsigned char unused3[3];
    unsigned int unused2[5];
} MAP_INFO; /* derived name */

struct _OBJ_DATA_ST {
    int CtrlId;
    int IndexId;
    int EventKind;
    int EventData1;
    int EventData2;
    float EventDist;
    float EventAng;
    int LightId;
    int SeId;
    int AnimId;
    int DrawOn_MP_CtrlId;
    unsigned int obj_shadow : 1;
    unsigned int char_shadow : 1;
    unsigned int use_item : 1;
    unsigned int Flag4_8 : 5;
    unsigned int init_play : 1;
    unsigned int init_rand : 1;
    unsigned int vault : 1;
    unsigned int Flag12_16 : 5;
    unsigned int draw_use : 1;
    unsigned int Flag18_32 : 15;
    int dmy2[4];
};

struct _ENE_DATA_ST {
    int CtrlId;
    int AA_EventFlag;
    int AA_RandRatio;
    int dmy[8];
    unsigned int Flag1_16 : 16;
    unsigned int AutoAppearOn : 1;
    unsigned int Flag18_32 : 15;
    int dmy2[4];
};

struct _PATH_DATA_ST {
    int CtrlId;
    int FollowId;
    int FollowType;
    int ParentPath;
    int ChildPath;
    int dmy[6];
    unsigned int Flag1_32 : 32;
    int dmy2[4];
};

struct _SFX_DATA_ST {
    int CtrlId;
    int FollowId;
    int FollowType;
    int DrawOn_MP_CtrlId;
    int dmy[7];
    unsigned int use_normal : 1;
    unsigned int Flag2_16 : 15;
    unsigned int draw_use : 1;
    unsigned int Flag18_32 : 15;
    int dmy2[4];
};

struct _SE_DATA_ST {
    int CtrlId;
    int FollowType;
    int FollowId;
    int InitWait;
    float MaxDist;
    int MaxVol;
    float MinDist;
    int StopFlag;
    int Pitch;
    int PlayFrm;
    float Reverb;
    unsigned int InitPlayOff : 1;
    unsigned int Flag1_32 : 31;
    unsigned int InitWaitRand;
    unsigned int MaxVolRand;
    unsigned int PitchRand;
    unsigned int PlayFrmRand;
};

/* An effect the map keeps. */
typedef struct {
    unsigned char bUse;
    unsigned char unused0[3];
    int SfxHdl;
    struct _mdlmng *lpMap;
    int unused[1];
} MAP_SFX_ST; /* derived name */

/* A sound the map keeps. */
typedef struct {
    sceVu0FVECTOR Pos;
    unsigned char bUse;
    unsigned char unused0[3];
    int SeId;
    int WaitTimer;
    int PlayTimer;
    struct _SE_DATA_ST *lpSeData;
    int SeHdl;
    int unused1[2];
} MAP_SE_ST; /* derived name */

/* The boat a game is saved at. */
typedef struct {
    int State;
    unsigned short ItemNum;
    unsigned short unused;
    int PathId;
    int BoatId;
    struct _mdlmng *lpBoat;
} SAVE_EVENT; /* derived name */

/* The kinds of parts a map file has. */
enum {
    PARTS_MAP,
    PARTS_OBJ,
    PARTS_ENE,
    PARTS_PATH,
    PARTS_SFX,
    PARTS_EVENT,
    PARTS_SE,
    PARTS_ITEM
}; /* derived names */

/* What stands in the first element of the table of MdlData a kind of model owns. */
#define MDLDATA_ENE 4    /* derived name */
#define MDLDATA_MAP 28   /* derived name */
#define MDLDATA_OBJ 76   /* derived name */
#define MDLDATA_ITEM 288 /* derived name */

static unsigned char *lpMapFile = NULL;
/* The link removed this one: that it had an initialiser is read from .debug, the value is not in the image
   (docs/FINISHING.md, F19). */
static char PartsTypeStr[8][16] = {""};

static MAP_SE_ST MapSeSt[48];
static MAP_SFX_ST MapSfxSt[64];
static SAVE_EVENT SaveEvent;

static MAP_PARTS_INFO *GetMapPartsStart(int Type);
static int GetMapPartsNum(int Type);
static void SetMdlHitMap(struct _mdlmng *lpMdlMng);
static ENEPARAM *GetObjParam(int ObjIndex);
static void SetMapEventData(void);
static void SetMapSfxData(void);
static void SetMapSeData(void);
static void SetMapPathData(void);

unsigned char **GetMapFileBuf(void)
{
    return &lpMapFile;
}

void RemapMapFile(void *lpBuf)
{
    MAP_HEAD *lpMapHead = lpBuf;
    int i, AllNum;
    MAP_PARTS_INFO *lpParts;

    if (lpMapHead->MapMdlInfo)
        lpMapHead->MapMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->MapMdlInfo);
    if (lpMapHead->ObjMdlInfo)
        lpMapHead->ObjMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->ObjMdlInfo);
    if (lpMapHead->EneMdlInfo)
        lpMapHead->EneMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->EneMdlInfo);
    if (lpMapHead->PathMdlInfo)
        lpMapHead->PathMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->PathMdlInfo);
    if (lpMapHead->SfxMdlInfo)
        lpMapHead->SfxMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->SfxMdlInfo);
    if (lpMapHead->EventMdlInfo)
        lpMapHead->EventMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->EventMdlInfo);
    if (lpMapHead->SeMdlInfo)
        lpMapHead->SeMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->SeMdlInfo);
    if (lpMapHead->ItemMdlInfo)
        lpMapHead->ItemMdlInfo = (unsigned int)((char *)lpBuf + lpMapHead->ItemMdlInfo);
    if (lpMapHead->MapData)
        lpMapHead->MapData = (unsigned int)((char *)lpBuf + lpMapHead->MapData);
    if (lpMapHead->ObjData)
        lpMapHead->ObjData = (unsigned int)((char *)lpBuf + lpMapHead->ObjData);
    if (lpMapHead->EneData)
        lpMapHead->EneData = (unsigned int)((char *)lpBuf + lpMapHead->EneData);
    if (lpMapHead->PathData)
        lpMapHead->PathData = (unsigned int)((char *)lpBuf + lpMapHead->PathData);
    if (lpMapHead->SfxData)
        lpMapHead->SfxData = (unsigned int)((char *)lpBuf + lpMapHead->SfxData);
    if (lpMapHead->EventData)
        lpMapHead->EventData = (unsigned int)((char *)lpBuf + lpMapHead->EventData);
    if (lpMapHead->SeData)
        lpMapHead->SeData = (unsigned int)((char *)lpBuf + lpMapHead->SeData);
    if (lpMapHead->ItemData)
        lpMapHead->ItemData = (unsigned int)((char *)lpBuf + lpMapHead->ItemData);

    AllNum = lpMapHead->MapNum + lpMapHead->ObjNum + lpMapHead->EneNum + lpMapHead->PathNum +
             lpMapHead->SfxNum + lpMapHead->EventNum + lpMapHead->SeNum + lpMapHead->ItemNum;

    lpParts = (MAP_PARTS_INFO *)lpMapHead->MapData;
    for (i = 0; i < AllNum; i++, lpParts++) {
        if (lpParts->MapObjData)
            lpParts->MapObjData = (unsigned int)((char *)lpBuf + lpParts->MapObjData);
    }
}

void ReadMapMdlFile(void *lpBuf)
{
    MAP_HEAD *lpMapHead = lpBuf;
    MAP_MDL_INFO *lpMdlInfo;
    int i;
    char BndFile[128];
    char *lpStr;

    lpMdlInfo = GetMdlInfoStart(PARTS_MAP);
    for (i = 0; i < lpMapHead->MapMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        ReadMdlBndFile(BndFile, i + MDLDATA_MAP, NULL);
    }

    lpMdlInfo = GetMdlInfoStart(PARTS_OBJ);
    for (i = 0; i < lpMapHead->ObjMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        ReadMdlBndFile(BndFile, i + MDLDATA_OBJ, NULL);
    }

    lpMdlInfo = GetMdlInfoStart(PARTS_ENE);
    for (i = 0; i < lpMapHead->EneMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        ReadMdlBndFile(BndFile, i + MDLDATA_ENE, NULL);
    }

    lpMdlInfo = GetMdlInfoStart(PARTS_ITEM);
    for (i = 0; i < lpMapHead->ItemMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        ReadMdlBndFile(BndFile, i + MDLDATA_ITEM, NULL);
    }
}

void SetMapModel(void)
{
    unsigned int i;
    MAP_HEAD *lpMapHead = (MAP_HEAD *)lpMapFile;
    MAP_PARTS_INFO *lpParts;
    struct _mdlmng *lpMdlMng;
    struct _OBJ_DATA_ST *lpObjData;
    struct _ENE_DATA_ST *lpEneData;
    int MapMdlMngIndex;
    ENESAVE *lpEneSave;

    /* The map. */
    lpMdlMng = &MdlMng[0];
    lpParts = GetMapPartsStart(PARTS_MAP);
    for (i = 0; i < lpMapHead->MapNum; i++, lpMdlMng++, lpParts++) {
        SetMdlMng(lpMdlMng, &MdlData[lpParts->ModelID + MDLDATA_MAP]);

        lpMdlMng->lpParts = lpParts;
        lpParts->Pos[3] = 1.0f;
        sceVu0CopyVector(lpMdlMng->Pos, lpParts->Pos);
        sceVu0CopyVector(lpMdlMng->PosB, lpMdlMng->Pos);
        lpParts->Ang[0] = DEG2RAD(lpParts->Ang[0]);
        lpParts->Ang[1] = DEG2RAD(lpParts->Ang[1]);
        lpParts->Ang[2] = DEG2RAD(lpParts->Ang[2]);
        sceVu0CopyVector(lpMdlMng->Ang, lpParts->Ang);

        MakePresetMdlMatrix(lpMdlMng);
    }

    /* The objects. */
    lpMdlMng = &MdlMng[MDLMNG_OBJ];
    lpParts = GetMapPartsStart(PARTS_OBJ);
    for (i = 0; i < lpMapHead->ObjNum; i++, lpMdlMng++, lpParts++) {
        lpParts->Pos[3] = 1.0f;
        lpParts->Ang[0] = DEG2RAD(lpParts->Ang[0]);
        lpParts->Ang[1] = DEG2RAD(lpParts->Ang[1]);
        lpParts->Ang[2] = DEG2RAD(lpParts->Ang[2]);

        ObjAppear(lpParts->ModelID, lpMdlMng, lpParts->Pos, lpParts->Ang, lpParts->Scl);

        lpObjData = (struct _OBJ_DATA_ST *)lpParts->MapObjData;
        ChangeAnimParam(lpMdlMng, (unsigned short)lpObjData->AnimId, 0.0f);

        MakePresetMdlMatrix(lpMdlMng);

        if (lpObjData->draw_use) {
            MapMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_MAP, lpObjData->DrawOn_MP_CtrlId);

            lpMdlMng->lpHitMap[0] = &MdlMng[MapMdlMngIndex];
        } else if (!lpObjData->vault) {
            SetMdlHitMap(lpMdlMng);
        }
        if (lpObjData->use_item)
            lpMdlMng->Flags |= 2;

        if (GetClothDataId(lpMdlMng) > 0) {
            ReCalcMi3Matrix(lpMdlMng);
            UpdateWorldMatrixInAnim(lpMdlMng);
            CsMngStabilize((unsigned int)lpMdlMng, 30);
        }
    }

    /* The enemies. */
    lpMdlMng = &MdlMng[MDLMNG_ENE];
    lpParts = GetMapPartsStart(PARTS_ENE);
    for (i = 0; i < lpMapHead->EneNum; i++, lpMdlMng++, lpParts++) {
        lpParts->Pos[3] = 1.0f;
        lpParts->Ang[0] = DEG2RAD(lpParts->Ang[0]);
        lpParts->Ang[1] = DEG2RAD(lpParts->Ang[1]);
        lpParts->Ang[2] = DEG2RAD(lpParts->Ang[2]);

        lpEneData = (struct _ENE_DATA_ST *)lpParts->MapObjData;
        if (!GameSt.EnemyOff) {
            lpEneSave = GetEneSave(GameSt.sceneNo, lpMdlMng);
            if (lpEneSave) {
                EneAppear(lpParts->MdlKindId, lpParts->ModelID, lpMdlMng, lpParts->Pos,
                          lpParts->Ang[1], lpParts->Scl, 1, 0xFFFF, 0, NULL, lpEneSave);
            }

            if (lpEneData->AutoAppearOn)
                if (!lpEneData->AA_EventFlag || !CheckEventFlag(lpEneData->AA_EventFlag))
                    if (!lpEneData->AA_RandRatio || rand() % 100 <= lpEneData->AA_RandRatio) {
                        EneAppear(lpParts->MdlKindId, lpParts->ModelID, lpMdlMng, lpParts->Pos,
                                  lpParts->Ang[1], lpParts->Scl, 1, 0xFFFF, 0, NULL, NULL);
                        ((ENECTRL *)lpMdlMng->lpCtrlSt)->NoSave = 1;
                    }
        }
    }
    SFX_Idle(120);

    /* The items. */
    lpMdlMng = &MdlMng[MDLMNG_ITEM];
    lpParts = GetMapPartsStart(PARTS_ITEM);
    for (i = 0; i < lpMapHead->ItemNum; i++, lpMdlMng++, lpParts++) {
        lpParts->Pos[3] = 1.0f;
        lpParts->Ang[0] = DEG2RAD(lpParts->Ang[0]);
        lpParts->Ang[1] = DEG2RAD(lpParts->Ang[1]);
        lpParts->Ang[2] = DEG2RAD(lpParts->Ang[2]);

        ItemAppear(lpParts->ModelID, lpMdlMng, lpParts->Pos, lpParts->Ang, lpParts->Scl);

        MakePresetMdlMatrix(lpMdlMng);

        SetMdlHitMap(lpMdlMng);

        lpMdlMng->Flags |= 2;
    }

    SetMapEventData();

    SetEventFunc();
    InitEventFunc();

    SetMapSfxData();

    SetMapSeData();

    SetMapPathData();
}

/* The maps, two at most, a model stands in. Derived name: expanded where it is called. */
static void SetMdlHitMap(struct _mdlmng *lpMdlMng)
{
    struct _mdlmng *lpMap;
    int Num = 0;

    for (lpMap = &MdlMng[0]; lpMap != &MdlMng[MDLMNG_OBJ]; lpMap++) {
        if (lpMap->bUse && CheckPointInBoundBox(lpMdlMng->Pos, lpMap)) {
            if (Num == 2)
                break;
            lpMdlMng->lpHitMap[Num] = lpMap;
            Num++;
        }
    }
}

void FreeMapData(int bDataFree)
{
    unsigned int i;
    struct _mdlmng *lpMdlMng;
    MDL_DATA *lpMdlData;
    MAP_HEAD *lpMapHead = (MAP_HEAD *)lpMapFile;
    MAP_SE_ST *lpMapSe;
    MAP_SFX_ST *lpMapSfx;

    lpMdlMng = &MdlMng[0];
    for (i = 0; i < lpMapHead->MapNum; i++, lpMdlMng++) {
        FreeMdlMng(lpMdlMng);
    }
    lpMdlMng = &MdlMng[MDLMNG_OBJ];
    for (i = 0; i < lpMapHead->ObjNum; i++, lpMdlMng++) {
        if (GetClothDataId(lpMdlMng) > 0)
            CsMngFreeRtaData((unsigned int)lpMdlMng);
        FreeMdlMng(lpMdlMng);
    }
    lpMdlMng = &MdlMng[MDLMNG_ENE];
    for (i = 0; i < lpMapHead->EneNum; i++, lpMdlMng++) {
        if (lpMdlMng->bUse)
            SetEneSave(lpMdlMng);
        if (GetClothDataId(lpMdlMng) > 0)
            CsMngFreeRtaData((unsigned int)lpMdlMng);
        FreeMdlMng(lpMdlMng);
    }
    lpMdlMng = &MdlMng[MDLMNG_ITEM];
    for (i = 0; i < lpMapHead->ItemNum; i++, lpMdlMng++) {
        if (GetClothDataId(lpMdlMng) > 0)
            CsMngFreeRtaData((unsigned int)lpMdlMng);
        FreeMdlMng(lpMdlMng);
    }

    for (lpMdlMng = &MdlMng[MDLMNG_ENE]; lpMdlMng != &MdlMng[211]; lpMdlMng++) {
        if (lpMdlMng->bUse)
            FreeMdlMng(lpMdlMng);
    }

    lpMdlData = &MdlData[MDLDATA_MAP];
    for (i = 0; i < lpMapHead->MapMdlNum; i++, lpMdlData++) {
        FreeMdlData(lpMdlData, bDataFree);
    }
    lpMdlData = &MdlData[MDLDATA_OBJ];
    for (i = 0; i < lpMapHead->ObjMdlNum; i++, lpMdlData++) {
        FreeMdlData(lpMdlData, bDataFree);
    }
    lpMdlData = &MdlData[MDLDATA_ENE];
    for (i = 0; i < lpMapHead->EneMdlNum; i++, lpMdlData++) {
        FreeMdlData(lpMdlData, bDataFree);
    }
    lpMdlData = &MdlData[MDLDATA_ITEM];
    for (i = 0; i < lpMapHead->ItemMdlNum; i++, lpMdlData++) {
        FreeMdlData(lpMdlData, bDataFree);
    }

    for (lpMapSfx = &MapSfxSt[0]; lpMapSfx != &MapSfxSt[64]; lpMapSfx++) {
        SFX_Delete(lpMapSfx->SfxHdl, 1);
    }
    memset(MapSfxSt, 0, sizeof(MapSfxSt));

    for (lpMapSe = &MapSeSt[0]; lpMapSe != &MapSeSt[48]; lpMapSe++) {
        SND_Stop(lpMapSe->SeHdl);
    }
    memset(MapSeSt, 0, sizeof(MapSeSt));

    FreeMapTex(bDataFree);

    FreeMovePath();

    if (bDataFree)
        MemFree(lpMapFile);
    lpMapFile = NULL;
}

MAP_PARTS_INFO *GetMapPartsInfo(int Type, int Index)
{
    MAP_PARTS_INFO *lpParts = GetMapPartsStart(Type);

    if (Index >= GetMapPartsNum(Type))
        return NULL;
    return &lpParts[Index];
}

MAP_PARTS_INFO *GetMapPartsInfoByCtrlId(int Type, int CtrlId)
{
    MAP_PARTS_INFO *lpParts = GetMapPartsStart(Type);
    int PartsNum = GetMapPartsNum(Type);
    int i;

    for (i = 0; i < PartsNum; i++, lpParts++) {
        if (((struct _EVT_DATA_ST *)lpParts->MapObjData)->CtrlId == CtrlId)
            return lpParts;
    }

    return NULL;
}

int GetMdlMngIndexByCtrlId(int Type, int CtrlId)
{
    MAP_PARTS_INFO *lpTop = GetMapPartsStart(Type);
    MAP_PARTS_INFO *lpParts = GetMapPartsInfoByCtrlId(Type, CtrlId);

    return lpParts - lpTop;
}

int GetMdlDataIndexFromMapMdlInfo(int Type, int MdlId)
{
    int i;
    MAP_PARTS_INFO *lpParts = GetMapPartsStart(Type);
    int PartsNum = GetMapPartsNum(Type);

    for (i = 0; i < PartsNum; i++, lpParts++) {
        if (lpParts->MdlKindId == MdlId)
            return lpParts->ModelID;
    }

    return -1;
}

/* The first part of a kind. Derived name: expanded where it is called. */
static MAP_PARTS_INFO *GetMapPartsStart(int Type)
{
    MAP_HEAD *lpMapHead = (MAP_HEAD *)lpMapFile;

    switch (Type) {
    case PARTS_MAP:
        return (MAP_PARTS_INFO *)lpMapHead->MapData;
    case PARTS_OBJ:
        return (MAP_PARTS_INFO *)lpMapHead->ObjData;
    case PARTS_ENE:
        return (MAP_PARTS_INFO *)lpMapHead->EneData;
    case PARTS_PATH:
        return (MAP_PARTS_INFO *)lpMapHead->PathData;
    case PARTS_SFX:
        return (MAP_PARTS_INFO *)lpMapHead->SfxData;
    case PARTS_EVENT:
        return (MAP_PARTS_INFO *)lpMapHead->EventData;
    case PARTS_SE:
        return (MAP_PARTS_INFO *)lpMapHead->SeData;
    case PARTS_ITEM:
        return (MAP_PARTS_INFO *)lpMapHead->ItemData;
    }
    return NULL;
}

/* How many parts of a kind there are. Derived name: expanded where it is called. */
static int GetMapPartsNum(int Type)
{
    MAP_HEAD *lpMapHead = (MAP_HEAD *)lpMapFile;

    switch (Type) {
    case PARTS_MAP:
        return lpMapHead->MapNum;
    case PARTS_OBJ:
        return lpMapHead->ObjNum;
    case PARTS_ENE:
        return lpMapHead->EneNum;
    case PARTS_PATH:
        return lpMapHead->PathNum;
    case PARTS_SFX:
        return lpMapHead->SfxNum;
    case PARTS_EVENT:
        return lpMapHead->EventNum;
    case PARTS_SE:
        return lpMapHead->SeNum;
    case PARTS_ITEM:
        return lpMapHead->ItemNum;
    }
    return 0;
}

MAP_MDL_INFO *GetMdlInfoStart(int Type)
{
    MAP_HEAD *lpMapHead = (MAP_HEAD *)lpMapFile;

    switch (Type) {
    case PARTS_MAP:
        return (MAP_MDL_INFO *)lpMapHead->MapMdlInfo;
    case PARTS_OBJ:
        return (MAP_MDL_INFO *)lpMapHead->ObjMdlInfo;
    case PARTS_ENE:
        return (MAP_MDL_INFO *)lpMapHead->EneMdlInfo;
    case PARTS_PATH:
        return (MAP_MDL_INFO *)lpMapHead->PathMdlInfo;
    case PARTS_SFX:
        return (MAP_MDL_INFO *)lpMapHead->SfxMdlInfo;
    case PARTS_EVENT:
        return (MAP_MDL_INFO *)lpMapHead->EventMdlInfo;
    case PARTS_SE:
        return (MAP_MDL_INFO *)lpMapHead->SeMdlInfo;
    case PARTS_ITEM:
        return (MAP_MDL_INFO *)lpMapHead->ItemMdlInfo;
    }
    return NULL;
}

static void SetMapEventData(void)
{
    int EventNum = GetMapPartsNum(PARTS_EVENT);
    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    struct _EVT_DATA_ST *lpEventData;
    int MdlMngIndex, i;
    struct _mdlmng *lpMdlMng;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        switch (lpEventData->FollowType) {
        case PARTS_OBJ:

            if (lpEventData->EventKind == 3) {
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);

                lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];
                lpMdlMng->lpEventData = lpEventData;
            }
            break;
        case PARTS_EVENT:
            lpEventParts->Pos[3] = 1.0f;
            lpEventParts->Ang[0] = DEG2RAD(lpEventParts->Ang[0]);
            lpEventParts->Ang[1] = DEG2RAD(lpEventParts->Ang[1]);
            lpEventParts->Ang[2] = DEG2RAD(lpEventParts->Ang[2]);

            if (lpEventData->EventKind == 3) {
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);

                lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];
                lpMdlMng->lpEventData = lpEventData;
            }

            break;
        }
        switch (lpEventData->EventKind) {
        case 1:
            if (lpEventData->FollowType == PARTS_OBJ) {
                InitFadeObj(lpEventData->FollowId, lpEventData->EventSaveFlag);
            } else if (lpEventData->FollowType == PARTS_ITEM) {
                InitFadeItem(lpEventData->FollowId, lpEventData->EventSaveFlag);
            }
            break;
        case 3:
            if (lpEventData->EventData1) {
                InitFadeObj(lpEventData->EventData2, lpEventData->EventSaveFlag);
            }
            break;
        case 6: {
            int BoatIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->EventData1);

            lpMdlMng = &MdlMng[BoatIndex + MDLMNG_OBJ];
            lpMdlMng->bErase = 1;

            break;
        }
        case 10: {
            int bInit = 0;
            if (lpEventData->EventSaveCtrlFlag) {
                if (CheckEventFlag(lpEventData->EventSaveCtrlFlag))
                    bInit = 1;
            }

            if (!bInit)
                break;
            if (lpEventData->FollowType == PARTS_OBJ) {
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);
                lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];
                ChangeAnimParam(lpMdlMng, 102, 0.0f);
                SetAnimLastFrame(lpMdlMng);
            } else if (lpEventData->FollowType == PARTS_ITEM) {
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpEventData->FollowId);
                lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ITEM];
                ChangeAnimParam(lpMdlMng, 102, 0.0f);
                SetAnimLastFrame(lpMdlMng);
            }
        }
        }
    }
}

/* What the player's button does where he stands. */
void CheckMapEventData(struct _mdlmng *lpMdlMng)
{
    int i;
    int EventNum = GetMapPartsNum(PARTS_EVENT);

    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    struct _EVT_DATA_ST *lpEventData;
    MAP_PARTS_INFO *lpParts;
    sceVu0FVECTOR EventPos, EventAng;
    float Ang, Dist;
    int EventMdlMngIndex;
    struct _mdlmng *lpEventMdlMng;

    if (!lpPadData[GameSt.padport]->edge.bit.Rright)
        return;
    if (!CheckMyEventStart(lpMdlMng))
        return;
    if (!CheckMyControlOff(lpMdlMng))
        return;
    if (CheckNowFade(3))
        return;
    if (CheckNowFade(6))
        return;
    if (CheckNowFade(10))
        return;
    if (CheckNowFade(11))
        return;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        float AngDistObj, AngDistMy; /* derived names */

        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        if (lpEventData->EventSaveCtrlFlag)
            if (CheckEventFlag(lpEventData->EventSaveCtrlFlag))
                continue;
        if (lpEventData->EventSaveCtrlFlag2) {
            if (!CheckEventFlag(lpEventData->EventSaveCtrlFlag2))
                continue;
        }

        switch (lpEventData->FollowType) {
        case PARTS_EVENT:
            sceVu0CopyVector(EventPos, lpEventParts->Pos);
            sceVu0CopyVector(EventAng, lpEventParts->Ang);
            break;
        case PARTS_OBJ:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_OBJ];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ENE:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ITEM:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ITEM];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            if (!lpParts)
                continue;
            sceVu0CopyVector(EventPos, lpParts->Pos);
            sceVu0CopyVector(EventAng, lpParts->Ang);
            break;
        }

        Dist = Math_GetDistXZ(lpMdlMng->Pos, EventPos);
        if (Dist > lpEventData->EventDist)
            continue;

        Ang = Math_VectorToAngle(-(EventPos[0] - lpMdlMng->Pos[0]),
                                 -(EventPos[2] - lpMdlMng->Pos[2]));
        AngDistObj = ABS(Math_GetAngleDist(EventAng[1], NORMALIZE_ANGLE(Ang + PI)));
        AngDistMy = ABS(Math_GetAngleDist(lpMdlMng->Ang[1], Ang));

        if (ABS(AngDistObj) > DEG2RAD(lpEventData->EventAng))
            continue;
        switch (lpEventData->EventKind) {
        case 1:
        case 2:
            if (Dist > 0.2f) {
                if (ABS(AngDistMy) > PI / 4)
                    continue;
            }
            break;
        default:
            if (ABS(AngDistMy) > PI / 4)
                continue;
            break;
        }

        switch (lpEventData->EventKind) {
        case 0: {
            int j;
            KnMsgMng_SendMsg(lpEventData->EventData1);
            if (lpEventData->EventData2 > 0) {
                for (j = 0; j < lpEventData->EventData2; j++) {
                    KnMsgMng_SendMsg(lpEventData->EventData1 + j + 1);
                }
            }
            if (lpEventData->EventSaveFlag)
                SetEventFlag(lpEventData->EventSaveFlag);
            return;
        }
        case 1: {
            int AddNum = lpEventData->EventData2;
            if (AddNum == 0)
                AddNum = 1;
            ItemMng_GetItemProc(lpEventData->EventData1, lpEventData->EventSaveFlag,
                                lpEventData->FollowType, lpEventData->FollowId, AddNum);
            return;
        }
        case 2:
            if (lpEventData->EventData2 == 0) {
                SetScriptDirect(lpEventData->EventData1);
            } else {
                ActiEventFunc(lpEventData->EventData1, lpEventData->EventData2);
            }
            return;
        case 3: {
            int AnimID, DoorObjIndex;
            struct _mdlmng *lpDoor;
            ENEPARAM *lpDoorPrm;

            DoorObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);

            lpDoor = &MdlMng[DoorObjIndex + MDLMNG_OBJ];
            lpDoorPrm = lpDoor->lpMdlData->lpPrm;

            if (lpDoorPrm && lpDoorPrm->no == 20) {
                if (AngDistObj < PI / 2)
                    AnimID = 1;
                else
                    AnimID = 2;
            } else if (lpDoorPrm && lpDoorPrm->no == 19) {
                switch (GameSt.PlayerId) {
                case 0:
                case 2:
                    if (AngDistObj < PI / 2)
                        AnimID = 1;
                    else
                        AnimID = 2;
                    break;
                case 1:
                    if (AngDistObj < PI / 2)
                        AnimID = 10;
                    else
                        AnimID = 11;
                    break;
                }
            } else {
                switch (GameSt.PlayerId) {
                case 0:
                    if (AngDistObj < PI / 2)
                        AnimID = 1;
                    else
                        AnimID = 2;
                    break;
                case 1:
                    if (AngDistObj < PI / 2)
                        AnimID = 10;
                    else
                        AnimID = 11;
                    break;
                case 2:
                    if (AngDistObj < PI / 2)
                        AnimID = 20;
                    else
                        AnimID = 21;
                    break;
                }
            }
            CheckDoorOpen(lpEventData, AnimID);

            return;
        }
        case 4:
            SetMyJump(lpMdlMng, lpEventData->EventData1, EventAng[0], lpEventParts->Scl);
            return;
        case 6:
            if (SaveEvent.State == 0) {
                unsigned short ItemNum = ItemMng_GetItemNum_Direct(14029);
                int BoatIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->EventData1);

                if (ItemNum == 0)
                    KnMsgMng_SendMsg(120033);
                else
                    KnMsgMng_SendMsgEx_SetArg3(120030, 1, KUON_MSG__USER_DATA__SET_ARG_ID3,
                                               ItemNum);
                memset(&SaveEvent, 0, sizeof(SaveEvent));
                SaveEvent.ItemNum = ItemNum;
                SaveEvent.State = 1;
                SaveEvent.lpBoat = &MdlMng[BoatIndex + MDLMNG_OBJ];
                SaveEvent.BoatId = lpEventData->EventData1;
                SaveEvent.PathId = lpEventData->EventData2;
            }
            return;
        }
    }
}

/* What happens by itself where the player walks. */
void CheckAutoEvent(struct _mdlmng *lpMdlMng)
{
    int i;
    int EventNum = GetMapPartsNum(PARTS_EVENT);
    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    struct _EVT_DATA_ST *lpEventData;
    MAP_PARTS_INFO *lpParts;
    sceVu0FVECTOR EventPos, EventAng;
    float Ang, AngDistObj;
    int EventMdlMngIndex;
    struct _mdlmng *lpEventMdlMng;
    MY_CTRL *lpMyCtrl = lpMdlMng->lpCtrlSt;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        switch (lpEventData->EventKind) {
        case 8:
        case 9:
        case 10:
            break;
        default:
            continue;
        }

        if (lpEventData->EventSaveCtrlFlag) {
            if (CheckEventFlag(lpEventData->EventSaveCtrlFlag))
                continue;
        }
        if (lpEventData->EventSaveCtrlFlag2) {
            if (!CheckEventFlag(lpEventData->EventSaveCtrlFlag2))
                continue;
        }

        switch (lpEventData->FollowType) {
        case PARTS_EVENT:
            sceVu0CopyVector(EventPos, lpEventParts->Pos);
            sceVu0CopyVector(EventAng, lpEventParts->Ang);
            break;
        case PARTS_OBJ:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_OBJ];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ENE:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ITEM:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ITEM];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            if (!lpParts)
                continue;
            sceVu0CopyVector(EventPos, lpParts->Pos);
            sceVu0CopyVector(EventAng, lpParts->Ang);
            break;
        }

        if (Math_GetDistXZ(lpMdlMng->Pos, EventPos) > lpEventData->EventDist)
            continue;

        if (lpEventData->EventAng != 0.0f) {
            Ang = Math_VectorToAngle(-(EventPos[0] - lpMdlMng->Pos[0]),
                                     -(EventPos[2] - lpMdlMng->Pos[2]));
            AngDistObj = Math_GetAngleDist(EventAng[1], NORMALIZE_ANGLE(Ang + PI));

            if (ABS(AngDistObj) > DEG2RAD(lpEventData->EventAng))
                continue;
        }

        switch (lpEventData->EventKind) {
        case 8: {
            int bBlast = 1;
            int E044Num = lpEventData->EventData1;

            if (!lpEventData->Flag1 && !lpMyCtrl->bDash)
                bBlast = 0;

            if (bBlast) {
                SetBlast(0.03f, 120.0f, EventPos, lpMdlMng->Pos, 40);
                if (lpEventData->EventSaveFlag)
                    SetEventFlag(lpEventData->EventSaveFlag);
                if (lpEventData->EventSaveFlag2)
                    ResetEventFlag(lpEventData->EventSaveFlag2);

                if (lpEventData->EventData1) {
                    if (lpEventData->Flag1 && !lpMyCtrl->bDash)
                        E044Num /= 2;
                    SetE044RandomAppear(lpMdlMng->Pos, E044Num, lpEventData->EventData2, 2.0f);
                }
            }
            break;
        }
        case 9:
            if (lpEventData->EventSaveFlag && CheckEventFlag(lpEventData->EventSaveFlag))
                break;

            if (lpEventData->EventData1 == -1) {
                if (lpEventData->EventSaveFlag)
                    SetEventFlag(lpEventData->EventSaveFlag);
                if (lpEventData->EventSaveFlag2)
                    ResetEventFlag(lpEventData->EventSaveFlag2);
            } else {
                int MapMdlIndex = GetMdlMngIndexByCtrlId(PARTS_MAP, lpEventData->EventData1);
                if (CheckDrawMapByCamParam(MapMdlIndex)) {
                    if (lpEventData->EventSaveFlag)
                        SetEventFlag(lpEventData->EventSaveFlag);
                    if (lpEventData->EventSaveFlag2)
                        ResetEventFlag(lpEventData->EventSaveFlag2);
                }
            }
            break;
        case 10:

            if (lpMyCtrl->bDash) {
                if (lpEventData->EventSaveFlag)
                    SetEventFlag(lpEventData->EventSaveFlag);
                if (lpEventData->EventSaveFlag2)
                    ResetEventFlag(lpEventData->EventSaveFlag2);

                if (ABS(AngDistObj) < PI / 2) {
                    if (lpEventData->EventSaveFlag)
                        SetEventFlag(lpEventData->EventSaveFlag + 1);
                    ChangeAnimParam(lpEventMdlMng, 103, 0.0f);
                } else {
                    if (lpEventData->EventSaveFlag)
                        SetEventFlag(lpEventData->EventSaveFlag + 2);
                    ChangeAnimParam(lpEventMdlMng, 101, 0.0f);
                }

                if (lpEventData->Flag1) {
                    lpEventMdlMng->CtrlMode = 4;
                    lpEventMdlMng->State[8] = lpEventData->EventData1;
                    lpEventMdlMng->State[9] = lpEventData->EventData2;
                } else {
                    if (rand() % 100 < lpEventData->EventData2)
                        SetE044RandomAppear(lpMdlMng->Pos, lpEventData->EventData1, 100, 8.0f);
                }
            }
            break;
        }
    }
}

/* The outline of an event's range, in the colour it is shown in while debugging.  The link removed
   this function (docs/DECISIONS.md, "Rulings by the heuristic", 3): the debug information has two
   arrays, sixteen positions and four integers, that no function left owns, and 69 lines are free
   here.  Name and body are derived, the choice of the position from CheckAutoEvent; the call that
   drew the outline is not in the image. */
void DrawMapEvent(void) /* derived name */
{
    int i;
    int EventNum = GetMapPartsNum(PARTS_EVENT);
    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    struct _EVT_DATA_ST *lpEventData;
    MAP_PARTS_INFO *lpParts;
    sceVu0FVECTOR EventPos, EventAng;
    int EventMdlMngIndex;
    struct _mdlmng *lpEventMdlMng;
    sceVu0FVECTOR Pos[16];
    sceVu0IVECTOR Color;
    int j;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        switch (lpEventData->FollowType) {
        case PARTS_EVENT:
            sceVu0CopyVector(EventPos, lpEventParts->Pos);
            sceVu0CopyVector(EventAng, lpEventParts->Ang);
            break;
        case PARTS_OBJ:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_OBJ];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ENE:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ITEM:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ITEM];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            if (!lpParts)
                continue;
            sceVu0CopyVector(EventPos, lpParts->Pos);
            sceVu0CopyVector(EventAng, lpParts->Ang);
            break;
        }

        for (j = 0; j < 16; j++) {
            Pos[j][0] = EventPos[0] + sinf(2.0f * PI * j / 16.0f) * lpEventData->EventDist;
            Pos[j][1] = EventPos[1];
            Pos[j][2] = EventPos[2] + cosf(2.0f * PI * j / 16.0f) * lpEventData->EventDist;
            Pos[j][3] = 1.0f;
        }
        memset(Color, 0, sizeof(Color));
        Color[0] = 128;
        Color[3] = 128;
    }
}

static void SetMapSfxData(void)
{
    int i;
    int SfxNum = GetMapPartsNum(PARTS_SFX);
    MAP_PARTS_INFO *lpSfxParts = GetMapPartsStart(PARTS_SFX);
    MAP_PARTS_INFO *lpParts;
    struct _SFX_DATA_ST *lpSfxData;
    struct _mdlmng *lpMdlMng;
    int MdlMngIndex;
    MAP_SFX_ST *lpMapSfx;

    for (lpMapSfx = &MapSfxSt[0]; lpMapSfx != &MapSfxSt[64]; lpMapSfx++) {
        memset(lpMapSfx, 0, sizeof(MAP_SFX_ST));

        lpMapSfx->SfxHdl = -1;
    }

    for (i = 0; i < SfxNum; i++, lpSfxParts++) {
        lpSfxData = (struct _SFX_DATA_ST *)lpSfxParts->MapObjData;

        switch (lpSfxData->FollowType) {
        case PARTS_SFX:
            lpSfxParts->Pos[3] = 1.0f;
            lpSfxParts->Ang[0] = DEG2RAD(lpSfxParts->Ang[0]);
            lpSfxParts->Ang[1] = DEG2RAD(lpSfxParts->Ang[1]);
            lpSfxParts->Ang[2] = DEG2RAD(lpSfxParts->Ang[2]);

            lpMapSfx = &MapSfxSt[lpSfxData->CtrlId];
            lpMapSfx->bUse = 1;
            lpMapSfx->SfxHdl =
                SFX_Create_OnAng(lpSfxParts->MdlKindId, lpSfxParts->Pos, lpSfxParts->Ang);

            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpSfxData->FollowType, lpSfxData->FollowId);
            if (!lpParts)
                continue;

            switch (lpSfxData->FollowType) {
            case PARTS_MAP:
                lpMdlMng = &MdlMng[0];
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_MAP, lpSfxData->FollowId);
                break;
            case PARTS_OBJ:
                lpMdlMng = &MdlMng[MDLMNG_OBJ];
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpSfxData->FollowId);
                break;
            case PARTS_ENE:
                lpMdlMng = &MdlMng[MDLMNG_ENE];
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, lpSfxData->FollowId);
                break;
            case PARTS_ITEM:
                lpMdlMng = &MdlMng[MDLMNG_ITEM];
                MdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpSfxData->FollowId);
                break;
            default:
                continue;
            }
            lpMdlMng += MdlMngIndex;

            lpMapSfx = &MapSfxSt[lpSfxData->CtrlId];
            lpMapSfx->bUse = 1;
            lpMapSfx->SfxHdl = SFX_Create_OnAng(lpSfxParts->MdlKindId, lpParts->Pos, lpParts->Ang);

            if (lpMapSfx->SfxHdl != -1) {
                SFX_AttachMdlMng(lpMapSfx->SfxHdl, lpMdlMng, 0);
            }
            break;
        }

        if (lpSfxData->draw_use) {
            int MapMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_MAP, lpSfxData->DrawOn_MP_CtrlId);

            lpMapSfx->lpMap = &MdlMng[MapMdlMngIndex];
        }
    }
}

static void SetMapSeData(void)
{
    int i, Wait;
    int SeNum = GetMapPartsNum(PARTS_SE);
    MAP_PARTS_INFO *lpSeParts = GetMapPartsStart(PARTS_SE);
    MAP_PARTS_INFO *lpParts;
    struct _SE_DATA_ST *lpSeData;
    MAP_SE_ST *lpMapSe;

    for (lpMapSe = &MapSeSt[0]; lpMapSe != &MapSeSt[48]; lpMapSe++) {
        memset(lpMapSe, 0, sizeof(MAP_SE_ST));

        lpMapSe->SeHdl = 81;
    }

    for (i = 0; i < SeNum; i++, lpSeParts++) {
        lpSeData = (struct _SE_DATA_ST *)lpSeParts->MapObjData;

        lpSeParts->Pos[3] = 1.0f;
        lpSeParts->Ang[0] = DEG2RAD(lpSeParts->Ang[0]);
        lpSeParts->Ang[1] = DEG2RAD(lpSeParts->Ang[1]);
        lpSeParts->Ang[2] = DEG2RAD(lpSeParts->Ang[2]);

        if (lpSeData->StopFlag && CheckEventFlag(lpSeData->StopFlag))
            continue;

        if (lpSeData->InitPlayOff)
            continue;

        switch (lpSeData->FollowType) {
        case PARTS_SE:

            lpMapSe = &MapSeSt[lpSeData->CtrlId];
            lpMapSe->bUse = 1;
            sceVu0CopyVector(lpMapSe->Pos, lpSeParts->Pos);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpSeData->FollowType, lpSeData->FollowId);
            if (!lpParts)
                continue;

            lpMapSe = &MapSeSt[lpSeData->CtrlId];
            lpMapSe->bUse = 1;
            sceVu0CopyVector(lpMapSe->Pos, lpParts->Pos);
            break;
        }

        if (lpSeData->InitWaitRand == 0)
            Wait = lpSeData->InitWait;
        else {
            unsigned int rndwait = rand() % lpSeData->InitWaitRand * 2 - lpSeData->InitWaitRand;
            Wait = rndwait + lpSeData->InitWait;
            if (Wait < 0)
                Wait = 0;
        }

        lpMapSe->SeId = lpSeParts->MdlKindId;
        lpMapSe->WaitTimer = Wait;
        lpMapSe->lpSeData = lpSeData;
        if (lpSeData->PlayFrm == 0)
            lpMapSe->PlayTimer = -1;
    }
}

static void SetMapPathData(void)
{
    int i, PathIndex;
    int PathNum = GetMapPartsNum(PARTS_PATH);
    MAP_PARTS_INFO *lpPathParts1, *lpPathParts2;
    struct _PATH_DATA_ST *lpPathData1, *lpPathData2;
    PATH_MNG *lpPathMng;

    lpPathParts1 = GetMapPartsStart(PARTS_PATH);
    for (i = 0; i < PathNum; i++, lpPathParts1++) {
        lpPathParts1->Pos[3] = 1.0f;
        lpPathParts1->Ang[0] = DEG2RAD(lpPathParts1->Ang[0]);
        lpPathParts1->Ang[1] = DEG2RAD(lpPathParts1->Ang[1]);
        lpPathParts1->Ang[2] = DEG2RAD(lpPathParts1->Ang[2]);
    }

    lpPathParts1 = GetMapPartsStart(PARTS_PATH);
    for (i = 0; i < PathNum; i++, lpPathParts1++) {
        lpPathData1 = (struct _PATH_DATA_ST *)lpPathParts1->MapObjData;

        lpPathParts1->Pos[3] = 1.0f;
        lpPathParts1->Ang[0] = DEG2RAD(lpPathParts1->Ang[0]);
        lpPathParts1->Ang[1] = DEG2RAD(lpPathParts1->Ang[1]);
        lpPathParts1->Ang[2] = DEG2RAD(lpPathParts1->Ang[2]);

        /* A way starts with a point that has no parent. */
        if (lpPathData1->ParentPath < 0) {
            lpPathMng = GetFreeMovePath();

            lpPathMng->lpNowPath = &lpPathMng->PathData[0];
            lpPathMng->lpPrePath = NULL;
            lpPathMng->Type = lpPathData1->FollowType;
            lpPathMng->CtrlId = lpPathData1->FollowId;

            PathIndex = 0;
            lpPathParts2 = lpPathParts1;
            while (1) {
                lpPathData2 = (struct _PATH_DATA_ST *)lpPathParts2->MapObjData;
                sceVu0CopyVector(lpPathMng->PathData[PathIndex].Pos, lpPathParts2->Pos);

                if (lpPathData2->ParentPath < 0)
                    lpPathMng->PathData[PathIndex].lpParent = NULL;
                else
                    lpPathMng->PathData[PathIndex].lpParent = &lpPathMng->PathData[PathIndex - 1];
                if (lpPathData2->ChildPath < 0) {
                    lpPathMng->PathData[PathIndex].lpChild = NULL;

                    if (lpPathData2->ChildPath == -2) {
                        lpPathMng->bLoop = 1;
                        lpPathMng->PathData[PathIndex].lpChild = &lpPathMng->PathData[0];
                        lpPathMng->PathData[0].lpParent = &lpPathMng->PathData[PathIndex];
                    }
                    break;
                }
                lpPathMng->PathData[PathIndex].lpChild = &lpPathMng->PathData[PathIndex + 1];

                lpPathParts2 = GetMapPartsInfoByCtrlId(PARTS_PATH, lpPathData2->ChildPath);

                PathIndex++;
            }
        }
    }
}

void UpdateMapSfx(void)
{
    MAP_SFX_ST *lpMapSfx;
    int bDraw;

    for (lpMapSfx = &MapSfxSt[0]; lpMapSfx != &MapSfxSt[64]; lpMapSfx++) {
        if (!lpMapSfx->bUse)
            continue;
        if (!lpMapSfx->lpMap)
            continue;
        bDraw = CheckDrawMapByCamParam(lpMapSfx->lpMap - &MdlMng[0]);
        SFX_EnableDraw(lpMapSfx->SfxHdl, bDraw, 1);
        SFX_EnableAction(lpMapSfx->SfxHdl, bDraw, 1);
    }
}

void UpdateMapSe(void)
{
    MAP_SE_ST *lpMapSe;
    struct _SE_DATA_ST *lpSeData;

    for (lpMapSe = &MapSeSt[0]; lpMapSe != &MapSeSt[48]; lpMapSe++) {
        if (!lpMapSe->bUse)
            continue;

        lpSeData = lpMapSe->lpSeData;

        if (lpSeData->StopFlag && CheckEventFlag(lpSeData->StopFlag)) {
            SND_Stop(lpMapSe->SeHdl);
            lpMapSe->bUse = 0;
        }

        if (lpMapSe->WaitTimer == 0 && lpMapSe->PlayTimer <= 0) {
            int Wait, PlayFrame;
            short Vol, Pitch;

            if (lpSeData->MaxVolRand == 0)
                Vol = lpSeData->MaxVol;
            else {
                unsigned int rndvol = rand() % lpSeData->MaxVolRand * 2 - lpSeData->MaxVolRand;

                Vol = rndvol + lpSeData->MaxVol;
                if (Vol < 0)
                    Vol = 0;
                else if (Vol > 127)
                    Vol = 127;
            }

            if (lpSeData->PitchRand == 0)
                Pitch = lpSeData->Pitch;
            else {
                unsigned int rndpitch = rand() % lpSeData->PitchRand * 2 - lpSeData->PitchRand;

                Pitch = rndpitch + lpSeData->Pitch;
                if (Pitch < -2400)
                    Pitch = -2400;
                else if (Pitch > 2400)
                    Pitch = 2400;
            }

            SND_Stop(lpMapSe->SeHdl);
            lpMapSe->SeHdl =
                SND_Play3D(lpMapSe->SeId, Vol, Pitch, &lpMapSe->Pos, lpSeData->MaxDist);

            if (lpSeData->InitWait) {
                if (lpSeData->InitWaitRand == 0)
                    Wait = lpSeData->InitWait;
                else {
                    unsigned int rndwait =
                        rand() % lpSeData->InitWaitRand * 2 - lpSeData->InitWaitRand;

                    Wait = rndwait + lpSeData->InitWait;
                    if (Wait < 0)
                        Wait = 0;
                }

                lpMapSe->WaitTimer = Wait;
            } else
                lpMapSe->WaitTimer = -1;

            if (lpSeData->PlayFrm) {
                if (lpSeData->PlayFrmRand == 0)
                    PlayFrame = lpSeData->PlayFrm;
                else {
                    unsigned int rndplay =
                        rand() % lpSeData->PlayFrmRand * 2 - lpSeData->PlayFrmRand;

                    PlayFrame = rndplay + lpSeData->PlayFrm;
                    if (PlayFrame < 0)
                        PlayFrame = 0;
                }

                lpMapSe->PlayTimer = PlayFrame;
            } else
                lpMapSe->PlayTimer = -1;
        }

        if (lpMapSe->PlayTimer == 0)
            SND_Stop(lpMapSe->SeHdl);

        if (lpMapSe->PlayTimer > 0)
            lpMapSe->PlayTimer--;
        else if (lpMapSe->WaitTimer > 0)
            lpMapSe->WaitTimer--;
    }
}

int GetMapSfxHdl(int CtrlId)
{
    return MapSfxSt[CtrlId].SfxHdl;
}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. The order of
 * the file's variables in .debug has a use of MapSeSt behind GetMapSfxHdl, and the lines leave room
 * for a function of GetMapSfxHdl's size there. That it returns SeHdl is by analogy with GetMapSfxHdl.
 */
int GetMapSeHdl(int CtrlId) /* derived name */
{
    return MapSeSt[CtrlId].SeHdl;
}

/* Where the player looks: at a thing of the map or at an enemy. */
int CheckLookAtEvent(struct _mdlmng *lpMdlMng, float Dist, float AngY, sceVu0FVECTOR *lpTargetPos)
{
    int i;
    int EventNum = GetMapPartsNum(PARTS_EVENT);
    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    MAP_PARTS_INFO *lpParts;
    struct _EVT_DATA_ST *lpEventData;
    struct _EVT_DATA_ST *lpLookEvent = NULL;
    sceVu0FVECTOR EventPos, LookPos;
    float EventDist, LookDist;
    float Ang;
    struct _mdlmng *lpLookEne = NULL;

    if (!CheckMyHeadUpdate(lpMdlMng))
        return 0;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        struct _mdlmng *lpEventMdlMng;
        int EventMdlMngIndex;
        float AngDist; /* derived name */

        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        if (lpEventData->NeckLevel == 0)
            continue;

        if (lpEventData->EventSaveCtrlFlag) {
            if (CheckEventFlag(lpEventData->EventSaveCtrlFlag))
                continue;
        }
        if (lpEventData->EventSaveCtrlFlag2) {
            if (!CheckEventFlag(lpEventData->EventSaveCtrlFlag2))
                continue;
        }

        switch (lpEventData->FollowType) {
        case PARTS_EVENT:
            sceVu0CopyVector(EventPos, lpEventParts->Pos);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            if (!lpParts)
                continue;
            sceVu0CopyVector(EventPos, lpParts->Pos);
            break;
        }

        lpEventMdlMng = NULL;
        switch (lpEventData->FollowType) {
        case PARTS_MAP:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_MAP, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex];
            break;
        case PARTS_OBJ:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_OBJ];
            break;
        case PARTS_ENE:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
            break;
        case PARTS_ITEM:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ITEM];
            break;
        }
        if (lpEventMdlMng) {
            if (!lpEventMdlMng->bUse)
                continue;
            if (!lpEventMdlMng->bErase)
                continue;
            if (lpEventMdlMng->Alpha <= 0.0f)
                continue;
        }

        EventDist = Math_GetDistXZ(lpMdlMng->Pos, EventPos);
        if (EventDist > Dist)
            continue;

        Ang = Math_VectorToAngle(-(EventPos[0] - lpMdlMng->Pos[0]),
                                 -(EventPos[2] - lpMdlMng->Pos[2]));
        AngDist = ABS(Math_GetAngleDist(lpMdlMng->Ang[1], Ang));

        if (ABS(AngDist) > AngY)
            continue;

        if (lpEventData->MapParts != -1) {
            int MapMdlIndex = GetMdlMngIndexByCtrlId(PARTS_MAP, lpEventData->MapParts);

            if (!CheckDrawMapByCamParam(&MdlMng[MapMdlIndex] - &MdlMng[0]))
                continue;
        }

        if (lpEventData->FollowType == PARTS_OBJ) {
            int MdlIndex = GetMdlMngIndexByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            ENEPARAM *lpPrm = GetObjParam(MdlIndex);
            if (lpPrm) {
                EventPos[1] -= lpPrm->hitH;
            }
        }

        if (!lpLookEvent) {
            lpLookEvent = lpEventData;
            sceVu0CopyVector(LookPos, EventPos);
            LookDist = EventDist;
        } else if (lpEventData->NeckLevel >= lpLookEvent->NeckLevel)
            if (LookDist >= EventDist) {
                lpLookEvent = lpEventData;
                sceVu0CopyVector(LookPos, EventPos);
                LookDist = EventDist;
            }
    }

    if (!lpLookEvent || lpLookEvent->NeckLevel != 4) {
        struct _mdlmng *lpEne;

        for (lpEne = &MdlMng[MDLMNG_ENE]; lpEne != &MdlMng[211]; lpEne++) {
            float AngDist; /* derived name */

            if (!lpEne->bUse || lpEne->Hp <= 0)
                continue;
            if (lpEne->bErase || lpEne->bEraseByMapDraw)
                continue;

            EventDist = Math_GetDistXZ(lpMdlMng->Pos, lpEne->Pos);
            if (EventDist > Dist)
                continue;

            Ang = Math_VectorToAngle(-(lpEne->Pos[0] - lpMdlMng->Pos[0]),
                                     -(lpEne->Pos[2] - lpMdlMng->Pos[2]));
            AngDist = ABS(Math_GetAngleDist(lpMdlMng->Ang[1], Ang));

            if (ABS(AngDist) > AngY)
                continue;

            if (!lpLookEne) {
                lpLookEne = lpEne;
                sceVu0CopyVector(LookPos, lpEne->Pos);
                LookPos[1] -= 0.8f * lpEne->HitSize;
                LookDist = EventDist;
            } else if (LookDist >= EventDist) {
                lpLookEne = lpEne;
                sceVu0CopyVector(LookPos, lpEne->Pos);
                LookPos[1] -= 0.8f * lpEne->HitSize;
                LookDist = EventDist;
            }
        }
    }

    if (!lpLookEvent && !lpLookEne)
        return 0;

    sceVu0CopyVector(*lpTargetPos, LookPos);
    (*lpTargetPos)[3] = 1.0f;
    return 1;
}

/* Uses an item where the player stands; 1 if something took it. */
int CheckItemUseEvent(unsigned short ItemId)
{
    int i;
    int EventNum = GetMapPartsNum(PARTS_EVENT);
    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    MAP_PARTS_INFO *lpParts;
    struct _EVT_DATA_ST *lpEventData;
    sceVu0FVECTOR EventPos, EventAng;
    struct _mdlmng *lpMdlMng = &MdlMng[MDLMNG_MY];
    float Ang, EventDist;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        float AngDistObj, AngDistMy; /* derived names */
        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        if (lpEventData->EventData2 != ItemId)
            continue;

        if (lpEventData->EventSaveCtrlFlag) {
            if (CheckEventFlag(lpEventData->EventSaveCtrlFlag))
                continue;
        }
        if (lpEventData->EventSaveCtrlFlag2) {
            if (!CheckEventFlag(lpEventData->EventSaveCtrlFlag2))
                continue;
        }

        switch (lpEventData->FollowType) {
        case PARTS_EVENT:
            sceVu0CopyVector(EventPos, lpEventParts->Pos);
            sceVu0CopyVector(EventAng, lpEventParts->Ang);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            if (!lpParts)
                continue;
            sceVu0CopyVector(EventPos, lpParts->Pos);
            sceVu0CopyVector(EventAng, lpParts->Ang);
            break;
        }

        EventDist = Math_GetDistXZ(lpMdlMng->Pos, EventPos);
        if (EventDist > lpEventData->EventDist)
            continue;

        Ang = Math_VectorToAngle(-(EventPos[0] - lpMdlMng->Pos[0]),
                                 -(EventPos[2] - lpMdlMng->Pos[2]));
        AngDistObj = ABS(Math_GetAngleDist(EventAng[1], NORMALIZE_ANGLE(Ang + PI)));
        AngDistMy = ABS(Math_GetAngleDist(lpMdlMng->Ang[1], Ang));

        if (ABS(AngDistObj) <= DEG2RAD(lpEventData->EventAng) && ABS(AngDistMy) <= PI / 4) {
            SetScriptDirect(lpEventData->EventData1);
            if (lpEventData->EventSaveFlag)
                SetEventFlag(lpEventData->EventSaveFlag);
            if (lpEventData->EventSaveFlag2)
                ResetEventFlag(lpEventData->EventSaveFlag2);
            return 1;
        }
    }
    return 0;
}

/* Whether the player stands where his heart is to be heard. */
int CheckHeartBeatEvent(struct _mdlmng *lpMdlMng)
{
    int i;
    int EventNum = GetMapPartsNum(PARTS_EVENT);
    MAP_PARTS_INFO *lpEventParts = GetMapPartsStart(PARTS_EVENT);
    MAP_PARTS_INFO *lpParts;
    struct _EVT_DATA_ST *lpEventData;
    sceVu0FVECTOR EventPos, EventAng;
    float Ang;
    int EventMdlMngIndex;
    struct _mdlmng *lpEventMdlMng;

    for (i = 0; i < EventNum; i++, lpEventParts++) {
        float AngDistObj; /* derived name */
        lpEventData = (struct _EVT_DATA_ST *)lpEventParts->MapObjData;

        if (lpEventData->EventKind != 7)
            continue;

        if (lpEventData->EventSaveCtrlFlag)
            if (CheckEventFlag(lpEventData->EventSaveCtrlFlag))
                continue;
        if (lpEventData->EventSaveCtrlFlag2) {
            if (!CheckEventFlag(lpEventData->EventSaveCtrlFlag2))
                continue;
        }

        switch (lpEventData->FollowType) {
        case PARTS_EVENT:
            sceVu0CopyVector(EventPos, lpEventParts->Pos);
            sceVu0CopyVector(EventAng, lpEventParts->Ang);
            break;
        case PARTS_OBJ:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_OBJ];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ENE:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        case PARTS_ITEM:
            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, lpEventData->FollowId);
            lpEventMdlMng = &MdlMng[EventMdlMngIndex + MDLMNG_ITEM];
            if (!lpEventMdlMng->bUse)
                continue;
            sceVu0CopyVector(EventPos, lpEventMdlMng->Pos);
            sceVu0CopyVector(EventAng, lpEventMdlMng->Ang);
            break;
        default:
            lpParts = GetMapPartsInfoByCtrlId(lpEventData->FollowType, lpEventData->FollowId);
            if (!lpParts)
                continue;
            sceVu0CopyVector(EventPos, lpParts->Pos);
            sceVu0CopyVector(EventAng, lpParts->Ang);
            break;
        }

        if (Math_GetDistXZ(lpMdlMng->Pos, EventPos) > lpEventData->EventDist)
            continue;

        Ang = Math_VectorToAngle(-(EventPos[0] - lpMdlMng->Pos[0]),
                                 -(EventPos[2] - lpMdlMng->Pos[2]));
        AngDistObj = ABS(Math_GetAngleDist(EventAng[1], NORMALIZE_ANGLE(Ang + PI)));

        if (ABS(AngDistObj) <= DEG2RAD(lpEventData->EventAng))
            return 1;
    }
    return 0;
}

/* Saving at a boat: the question, the menu, and the way back. */
void CheckSaveEvent(void)
{
    int SelectId;
    struct _mdlmng *lpMy;
    MY_CTRL *lpMyCtrl;

    switch (SaveEvent.State) {
    case 1:
        if (KnMsgMng_CheckMsgNone()) {
            if (SaveEvent.ItemNum) {
                SelectId = KnMsgMng_GetSelectNum();

                if (SelectId == 0) {
                    KnMenuMng_CallSave();
                    SaveEvent.State = 2;
                } else
                    SaveEvent.State = 0;
            } else
                SaveEvent.State = 0;
        }
        break;
    case 2:
        lpMy = &MdlMng[MDLMNG_MY];
        lpMyCtrl = lpMy->lpCtrlSt;

        if (lpMy->IndexAnim == 89) {
            if (CheckAnimEndFrame(lpMy->lpAnimCtrl)) {
                SetMyControlOn();
                SetMyStay(lpMy, lpMyCtrl, 0);
                SaveEvent.State = 0;
            }
        } else
            SaveEvent.State = 0;
        break;
    case 3:
        ReadDramaData(51, 1, 1);
        SaveEvent.State = 0;
        break;
    }
}

void InitSaveEvent(void)
{
    memset(&SaveEvent, 0, sizeof(SaveEvent));
}

/* The boat leaves when the game has been saved. */
void SetSaveBoat(void)
{
    struct _mdlmng *lpMy;
    MAP_PARTS_INFO *lpParts;

    if (((ENEPARAM *)SaveEvent.lpBoat->lpMdlData->lpPrm)->no == 11) {
        lpParts = GetMapPartsInfoByCtrlId(PARTS_OBJ, SaveEvent.BoatId);
        lpMy = &MdlMng[MDLMNG_MY];

        sceVu0CopyVector(SaveEvent.lpBoat->Pos, lpParts->Pos);
        sceVu0CopyVector(SaveEvent.lpBoat->Ang, lpParts->Ang);
        SaveEvent.lpBoat->bErase = 0;
        SaveEvent.lpBoat->GravOff = 1;
        SaveEvent.lpBoat->MapHitOff = 1;
        SaveEvent.lpBoat->Alpha = 1.0f;
        SaveEvent.lpBoat->State[1] = 1;
        SetObjMovePath(SaveEvent.lpBoat, SaveEvent.PathId, 1, 0);

        SetMyControlOff();
        ChangeAnimParam(lpMy, 89, 0.0f);
        SetHokanFrame(lpMy, 0.0f);
    }
}

int SetSaveDrama(void)
{
    if (GameSt.PlayerId != 0 || GameSt.sceneNo != 51)
        return 0;
    if (CheckEventFlag(1151))
        return 0;

    SetEventFlag(1151);
    SaveEvent.State = 3;
    return 1;
}

/* The parameters of an object. Derived name: expanded where it is called. */
static ENEPARAM *GetObjParam(int ObjIndex)
{
    struct _mdlmng *lpMdlMng = &MdlMng[ObjIndex + MDLMNG_OBJ];

    return lpMdlMng->lpMdlData->lpPrm;
}

void GetMapAmbient(sceVu0FVECTOR *lpAmbCol)
{
    sceVu0FVECTOR AmbCol;
    MAP_INFO *lpMapInfo = (MAP_INFO *)(lpMapFile + sizeof(MAP_HEAD));

    AmbCol[0] = lpMapInfo->MapAmbR / 127.0f;
    AmbCol[1] = lpMapInfo->MapAmbG / 127.0f;
    AmbCol[2] = lpMapInfo->MapAmbB / 127.0f;
    AmbCol[3] = 1.0f;

    if (AmbCol[0] > 2.0f)
        AmbCol[0] = 2.0f;
    if (AmbCol[1] > 2.0f)
        AmbCol[1] = 2.0f;
    if (AmbCol[2] > 2.0f)
        AmbCol[2] = 2.0f;

    sceVu0CopyVector(*lpAmbCol, AmbCol);
}

unsigned char GetMapGlareID(void)
{
    return ((MAP_INFO *)(lpMapFile + sizeof(MAP_HEAD)))->glare;
}
