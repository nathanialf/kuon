/*
 * Map.h (header name derived: the image names only Map.c)
 *
 * The map: its parts, objects, and the records that place characters and items on it.
 */
#pragma once

#include "Model.h"

typedef struct {
    float Pos[4];
    float Ang[4];
    float Scl[4];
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
int CheckLookAtEvent(struct _mdlmng *lpMdlMng, float Dist, float AngY, float (*lpTargetPos)[4]);
int CheckItemUseEvent(unsigned short ItemId);
int CheckHeartBeatEvent(struct _mdlmng *lpMdlMng);
void CheckSaveEvent(void);
void InitSaveEvent(void);
void SetSaveBoat(void);
int SetSaveDrama(void);
void GetMapAmbient(float (*lpAmbCol)[4]);
unsigned char GetMapGlareID(void);
