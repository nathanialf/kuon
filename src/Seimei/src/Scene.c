#include "Scene.h"
#include "Camera.h"
#include "File.h"
#include "Main.h"
#include "Map.h"
#include "Memory.h"
#include "My.h"
#include "Param.h"
#include "Script.h"
#include "String.h"
#include "Tex.h"
#include "sce/stdio.h"
#include "sce/string.h"

/* Defined in other sources. */
void ReadDramaData(int sceneID, int dramaID, int bSetUp);
unsigned int GetBindOffsetByName(void *lpBindHead, char *fname);
void RemapBinderFile(void *lpBuf);
void FECard_CancelVannishAll(void);
void SFX_DeleteAll(int bImmediately_);
int SND_SecLoadMap(int id);
int SND_SecRemoveMap(void);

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

typedef struct {
    unsigned char bLoad;
    unsigned char movie_id;
    unsigned char unused[2];
    unsigned short scene_id;
    unsigned short cam_id;
} SCENE_LOAD; /* derived name */

static SCENE_LOAD SceneLoad;
static SCENE_LOAD *lpSceneLoad = &SceneLoad;
static unsigned char *lpSceneFile;
static unsigned short LoadCamReserve = 0xFFFF;

static void SetMapMdlFile(void *lpMapFileBuf);

void InitSceneLoad(void)
{
    memset(lpSceneLoad, 0, sizeof(SCENE_LOAD));
    lpSceneLoad->scene_id = 0xFFFF;
}

void InitSceneLoadFlag(void)
{
    lpSceneLoad->bLoad = 0;
}

void SetSceneLoad(unsigned short scene_id, unsigned short cam_id)
{
    lpSceneLoad->bLoad = 1;
    lpSceneLoad->scene_id = scene_id;
    lpSceneLoad->cam_id = cam_id;

    if (!GameSt.LoadStart && LoadCamReserve != 0xFFFF) {
        lpSceneLoad->cam_id = LoadCamReserve;
        LoadCamReserve = 0xFFFF;
    }
}

unsigned int CheckSceneLoad(void)
{
    return lpSceneLoad->bLoad != 0;
}

unsigned short GetCamIdAfterLoad(void)
{
    return lpSceneLoad->cam_id;
}

void LoadSceneData(int scene_id, int player_id)
{
    unsigned char fname[128];

    GameSt.GameMode = 0;

    InitSaveEvent();

    memset(fname, 0, sizeof(fname));
    sprintf((char *)fname, "map\\s%04d.bnd", scene_id);
    FileRead((char *)fname, -1, &lpSceneFile, 0, -1, 25, 0);

    memset(fname, 0, sizeof(fname));
    sprintf((char *)fname, "script\\s%04d_%d.scb", scene_id, player_id);
    InitScript(fname);

    SetAllMyEquip();

    FreeAllMyEquipSound();
    SND_SecLoadMap(scene_id);
    ReadAllMyEquipSound();

    if (scene_id == 9 && !CheckEventFlag(1119)) {
        ReadDramaData(9, 0, 0);
    } else if (scene_id == 23 && !CheckEventFlag(216)) {
        ReadDramaData(23, 3, 0);
    } else if (GameSt.PlayerId == 0 && scene_id == 33 && !CheckEventFlag(1088)) {
        ReadDramaData(33, 0, 0);
    } else if (scene_id == 36 && !CheckEventFlag(1007)) {
        ReadDramaData(36, 0, 0);
    } else if (scene_id == 37) {
        ReadDramaData(37, 7, 0);
    } else if (scene_id == 71 && CheckEventFlag(272)) {
        ReadDramaData(71, 1, 0);
    } else if (scene_id == 78 && !CheckEventFlag(324)) {
        ReadDramaData(78, 0, 0);
    } else if (scene_id == 82 && !CheckEventFlag(323)) {
        ReadDramaData(82, 0, 0);
    } else if (GameSt.PlayerId == 2 && scene_id == 87 && !CheckEventFlag(484)) {
        ReadDramaData(87, 2, 0);
    } else if (scene_id == 90) {
        ReadDramaData(90, 0, 0);
    }
}

void FreeSceneData(void)
{
    FreeMapData(0);
    FreeGameCamData(0);
    MemFree(lpSceneFile);

    FreeScript();

    FreeAllMyEquip();

    SFX_DeleteAll(1);

    FECard_CancelVannishAll();

    FreeAllMyEquipSound();

    SND_SecRemoveMap();

    GameSt.sceneNo = lpSceneLoad->scene_id;
}

void SetSceneBndFile(void)
{
    unsigned char **lpMapTexListBuf;
    unsigned char **lpMapFileBuf = GetMapFileBuf();
    CAM_INFO *lpCamInfo = GetGameCamInfo();
    int i;

    RemapBinderFile(lpSceneFile);

    for (i = 0; i < 4; i++) {
        lpMapTexListBuf = GetMapTexListBuf(i);
        *lpMapTexListBuf = (unsigned char *)GetBindOffsetByIndex(lpSceneFile, i + 2);
        if (*lpMapTexListBuf) {
            if (i < 3) {
                AfterFileReadFunc(*lpMapTexListBuf, i, 8, 0);
            } else {
                AfterFileReadFunc(*lpMapTexListBuf, i, 6, 0);
            }
        }
    }

    *lpMapFileBuf = (unsigned char *)GetBindOffsetByIndex(lpSceneFile, 1);
    RemapMapFile(*lpMapFileBuf);
    SetMapMdlFile(*lpMapFileBuf);

    lpCamInfo->lpCamData = (unsigned char *)GetBindOffsetByIndex(lpSceneFile, 0);
    AfterFileReadFunc(lpCamInfo->lpCamData, 0, 1, 0);
}

static void SetMapMdlFile(void *lpMapFileBuf)
{
    MAP_HEAD *lpMapHead = lpMapFileBuf;
    MAP_MDL_INFO *lpMdlInfo;
    MDL_DATA *lpMdlData;
    int i;
    char BndFile[128];
    char *lpStr;

    lpMdlInfo = GetMdlInfoStart(0);
    for (i = 0; i < lpMapHead->MapMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + 28];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName(lpSceneFile, BndFile);
        AfterFileReadFunc(lpMdlData->lpBndFile, i + 28, 0, 0);
    }

    lpMdlInfo = GetMdlInfoStart(1);
    for (i = 0; i < lpMapHead->ObjMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + 76];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName(lpSceneFile, BndFile);
        AfterFileReadFunc(lpMdlData->lpBndFile, i + 76, 0, 0);
    }

    lpMdlInfo = GetMdlInfoStart(2);
    for (i = 0; i < lpMapHead->EneMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + 4];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName(lpSceneFile, BndFile);
        AfterFileReadFunc(lpMdlData->lpBndFile, i + 4, 0, 0);
    }

    lpMdlInfo = GetMdlInfoStart(7);
    for (i = 0; i < lpMapHead->ItemMdlNum; i++, lpMdlInfo++) {
        memset(BndFile, 0, sizeof(BndFile));
        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);
        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + 288];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName(lpSceneFile, BndFile);
        AfterFileReadFunc(lpMdlData->lpBndFile, i + 288, 0, 0);
    }
}

void SetLoadCamReserve(unsigned short CamId)
{
    LoadCamReserve = CamId;
}

void SetLoadMovieId(unsigned char MovieId)
{
    lpSceneLoad->movie_id = MovieId + 1;
}

unsigned char GetLoadMovieId(void)
{
    return lpSceneLoad->movie_id;
}

void ClearLoadMovieId(void)
{
    lpSceneLoad->movie_id = 0;
}
