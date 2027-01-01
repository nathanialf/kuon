/*
 * Map.h (header name derived: the image names only Map.c)
 *
 * The map: its parts, objects, and the records that place characters and items on it.
 */
#pragma once

#include "Model.h"

/* What a scene's map file starts with. */
typedef struct {
    unsigned short MapMdlNum;
    unsigned short ObjMdlNum;
    unsigned short EneMdlNum;
    unsigned short PathMdlNum;
    unsigned short SfxMdlNum;
    unsigned short EventMdlNum;
    unsigned short SeMdlNum;
    unsigned short ItemMdlNum;
    unsigned short MapNum;
    unsigned short ObjNum;
    unsigned short EneNum;
    unsigned short PathNum;
    unsigned short SfxNum;
    unsigned short EventNum;
    unsigned short SeNum;
    unsigned short ItemNum;
    unsigned int MapMdlInfo;
    unsigned int ObjMdlInfo;
    unsigned int EneMdlInfo;
    unsigned int PathMdlInfo;
    unsigned int SfxMdlInfo;
    unsigned int EventMdlInfo;
    unsigned int SeMdlInfo;
    unsigned int ItemMdlInfo;
    unsigned int MapData;
    unsigned int ObjData;
    unsigned int EneData;
    unsigned int PathData;
    unsigned int SfxData;
    unsigned int EventData;
    unsigned int SeData;
    unsigned int ItemData;
    unsigned int MapObjectData;
    unsigned int ObjObjectData;
    unsigned int EneObjectData;
    unsigned int PathObjectData;
    unsigned int SfxObjectData;
    unsigned int EvtObjectData;
    unsigned int SeObjectData;
    unsigned int ItemObjectData;
} MAP_HEAD; /* derived name */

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

typedef struct {
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR Ang;
    sceVu0FVECTOR Scl;
    int ModelID;
    int MdlKindId;
    unsigned int MapObjData;
    int unused1[1];
    char Name[16];
} MAP_PARTS_INFO; /* derived name */

typedef struct {
    char FileName[32];
} MAP_MDL_INFO; /* derived name */

/* What a map object or place does when it is reached. */
struct _EVT_DATA_ST {
    int CtrlId;
    int FollowId;
    int FollowType;
    int EventKind;
    int EventData1;
    int EventData2;
    float EventDist;
    float EventAng;
    int EventSaveFlag;
    int EventSaveCtrlFlag;
    int NeckLevel;
    unsigned int Flag1 : 1;
    unsigned int Flag2_32 : 31;
    int MapParts;
    int EventSaveFlag2;
    int EventSaveCtrlFlag2;
    int EventData3;
};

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

unsigned char **GetMapFileBuf(void);
void RemapMapFile(void *lpBuf);
void ReadMapMdlFile(void *lpBuf);
void SetMapModel(void);
void FreeMapData(int bDataFree);
MAP_PARTS_INFO *GetMapPartsInfo(int Type, int Index);
MAP_PARTS_INFO *GetMapPartsInfoByCtrlId(int Type, int CtrlId);
int GetMdlMngIndexByCtrlId(int Type, int CtrlId);
int GetMdlDataIndexFromMapMdlInfo(int Type, int MdlId);
MAP_MDL_INFO *GetMdlInfoStart(int Type);
void CheckMapEventData(struct _mdlmng *lpMdlMng);
void CheckAutoEvent(struct _mdlmng *lpMdlMng);
void UpdateMapSfx(void);
void UpdateMapSe(void);
int GetMapSfxHdl(int CtrlId);
int CheckLookAtEvent(struct _mdlmng *lpMdlMng, float Dist, float AngY, sceVu0FVECTOR *lpTargetPos);
int CheckItemUseEvent(unsigned short ItemId);
int CheckHeartBeatEvent(struct _mdlmng *lpMdlMng);
void CheckSaveEvent(void);
void InitSaveEvent(void);
void SetSaveBoat(void);
int SetSaveDrama(void);
void GetMapAmbient(sceVu0FVECTOR *lpAmbCol);
unsigned char GetMapGlareID(void);
