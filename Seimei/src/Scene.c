#include "Scene.h"
#include "Binder.h"
#include "Camera.h"
#include "Fade.h"
#include "File.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "Main.h"
#include "Map.h"
#include "Memory.h"
#include "My.h"
#include "Param.h"
#include "Script.h"
#include "Sound/Sec.h"
#include "String.h"
#include "Tex.h"
#include "sfx/Sfx.h"
#include "sce/stdio.h"
#include "sce/string.h"




static SCENE_LOAD SceneLoad;
SCENE_LOAD *lpSceneLoad = &SceneLoad;
unsigned char *lpSceneFile = NULL;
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

    if (!GameSt.LoadStart) {

        if (LoadCamReserve != 0xFFFF) {
            lpSceneLoad->cam_id = LoadCamReserve;
            LoadCamReserve = 0xFFFF;
        }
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







    GameSt.GameMode = GAME_MODE_GAME;


#ifndef VERSION_JPN
    InitSaveEvent();
#endif

    memset(fname, 0, sizeof(fname));
#ifdef VERSION_PAL
    if (scene_id == 1 || scene_id == 10 || scene_id == 71 || scene_id == 84)
    {
        switch (GameSt.TextLanguage)
        {
        case TEXT_FRENCH:
            sprintf((char *)fname, "map\\s%04d_F.bnd", scene_id);
            break;
        case TEXT_GERMAN:
            sprintf((char *)fname, "map\\s%04d_G.bnd", scene_id);
            break;
        default:
            sprintf((char *)fname, "map\\s%04d.bnd", scene_id);
            break;
        }
    }
    else
    {
        sprintf((char *)fname, "map\\s%04d.bnd", scene_id);
    }
#else
    sprintf((char *)fname, "map\\s%04d.bnd", scene_id);
#endif
    FileRead((char *)fname, -1, &lpSceneFile, 0, -1, FILETYPE_SCENE, 0);

    memset(fname, 0, sizeof(fname));
    sprintf((char *)fname, "script\\s%04d_%d.scb", scene_id, player_id);
    InitScript(fname);







    SetAllMyEquip();


    FreeAllMyEquipSound();

    SND_SecLoadMap(scene_id);

    ReadAllMyEquipSound();




    if (scene_id == 9 && !CheckEventFlag(1119)) {
        ReadDramaData(9, 0, 0);
    }
    else if (scene_id == 23 && !CheckEventFlag(216)) {
        ReadDramaData(23, 3, 0);
    }
    else if (GameSt.PlayerId == 0 && scene_id == 33 && !CheckEventFlag(1088)) {
        ReadDramaData(33, 0, 0);
    }
    else if (scene_id == 36 && !CheckEventFlag(1007)) {
        ReadDramaData(36, 0, 0);
    }
    else if (scene_id == 37) {
        ReadDramaData(37, 7, 0);
    }
    else if (scene_id == 71 && CheckEventFlag(272)) {
        ReadDramaData(71, 1, 0);
    }
    else if (scene_id == 78 && !CheckEventFlag(324)) {
        ReadDramaData(78, 0, 0);
    }
    else if (scene_id == 82 && !CheckEventFlag(323)) {
        ReadDramaData(82, 0, 0);
    }
    else if (GameSt.PlayerId == 2 && scene_id == 87 && !CheckEventFlag(484)) {
        ReadDramaData(87, 2, 0);
    }
    else if (scene_id == 90) {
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

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists MdlMng, which nothing left here uses, behind GameSt, so both were used here,
 * and has one more char[128] than there are variables of that type.
 * Each of these has the one use that lists it; the form of the uses and the name are derived, and
 * what the function did is not known.
 */
GAME_ST *ReadSceneMdl(void) /* derived name */
{
    char fname[128] = {0};

    MdlMng[0].bUse = 0;
    return &GameSt;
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
        *lpMapTexListBuf = (unsigned char *)GetBindOffsetByIndex((BINDHEAD *)lpSceneFile, i + 2);
        if (*lpMapTexListBuf)

            if (i < 3)
                AfterFileReadFunc(*lpMapTexListBuf, i, FILETYPE_MAP_TEX, 0);
            else
                AfterFileReadFunc(*lpMapTexListBuf, i, FILETYPE_TEX_LIST, 0);
    }






    *lpMapFileBuf = (unsigned char *)GetBindOffsetByIndex((BINDHEAD *)lpSceneFile, 1);
    RemapMapFile(*lpMapFileBuf);
    SetMapMdlFile(*lpMapFileBuf);






    lpCamInfo->lpCamData = (unsigned char *)GetBindOffsetByIndex((BINDHEAD *)lpSceneFile, 0);
    AfterFileReadFunc(lpCamInfo->lpCamData, 0, FILETYPE_CAMERA, 0);

}






static void SetMapMdlFile(void *lpMapFileBuf)
{
    MAP_HEAD *lpMapHead = lpMapFileBuf;
    MAP_MDL_INFO *lpMdlInfo;
    MDL_DATA *lpMdlData;
    int i;
    char BndFile[128];
    char *lpStr;



    lpMdlInfo = GetMdlInfoStart(PARTS_MAP);
    for (i = 0; i < lpMapHead->MapMdlNum; i++, lpMdlInfo++) {




        memset(BndFile, 0, sizeof(BndFile));

        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);

        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + MDLDATA_MAP];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName((BINDHEAD *)lpSceneFile, BndFile);

        AfterFileReadFunc(lpMdlData->lpBndFile, i + MDLDATA_MAP, FILETYPE_MDL_BND, 0);
    }




    lpMdlInfo = GetMdlInfoStart(PARTS_OBJ);
    for (i = 0; i < lpMapHead->ObjMdlNum; i++, lpMdlInfo++) {




        memset(BndFile, 0, sizeof(BndFile));

        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);

        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + MDLDATA_OBJ];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName((BINDHEAD *)lpSceneFile, BndFile);

        AfterFileReadFunc(lpMdlData->lpBndFile, i + MDLDATA_OBJ, FILETYPE_MDL_BND, 0);
    }




    lpMdlInfo = GetMdlInfoStart(PARTS_ENE);
    for (i = 0; i < lpMapHead->EneMdlNum; i++, lpMdlInfo++) {




        memset(BndFile, 0, sizeof(BndFile));

        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);

        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + MDLDATA_ENE];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName((BINDHEAD *)lpSceneFile, BndFile);

        AfterFileReadFunc(lpMdlData->lpBndFile, i + MDLDATA_ENE, FILETYPE_MDL_BND, 0);
    }




    lpMdlInfo = GetMdlInfoStart(PARTS_ITEM);
    for (i = 0; i < lpMapHead->ItemMdlNum; i++, lpMdlInfo++) {




        memset(BndFile, 0, sizeof(BndFile));

        StringCorrectPath4Disc(lpMdlInfo->FileName, 0);

        lpStr = SearchFileName(lpMdlInfo->FileName);
        ChangeExtension(BndFile, lpStr, ".bnd");
        lpMdlData = &MdlData[i + MDLDATA_ITEM];
        lpMdlData->lpBndFile = (void *)GetBindOffsetByName((BINDHEAD *)lpSceneFile, BndFile);

        AfterFileReadFunc(lpMdlData->lpBndFile, i + MDLDATA_ITEM, FILETYPE_MDL_BND, 0);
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
