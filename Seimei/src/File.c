#include "File.h"
#include "AniFile.h"
#include "Camera.h"
#include "Cdvd.h"
#include "Drama.h"
#include "FsFont.h"
#include "Game.h"
#include "Hmd.h"
#include "ItemMng.h"
#include "KuonMenu.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "MdlLink.h"
#include "Memory.h"
#include "Miz.h"
#include "Model.h"
#include "My.h"
#include "Riddle.h"
#include "Rta.h"
#include "Scene.h"
#include "Script.h"
#include "ShadowVolume.h"
#include "Sound/Snd.h"
#include "Sound/SndSq.h"
#include "Sound/SndVoice.h"
#include "Tex.h"
#include "menu/menu_util.h"
#include "sfx/SfxFileIO.h"
#include "sce/libcdvd.h"
#include "sce/sifdev.h"
#include "sce/sifrpc.h"
#include "sce/stdio.h"
#include "sce/string.h"

unsigned int GlobalLoadTimer = 0;
static unsigned char RootPath[128];
static unsigned char ScePath[128];

















void InitFileSystem(void)
{
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    sceFsReset();

    while (!sceCdInit(0))
        ;




    sceCdMmode(2);


}






void ReadRootPath(char *lpArg)
{








    memset(RootPath, 0, sizeof(RootPath));
    memset(ScePath, 0, sizeof(ScePath));
    sprintf((char *)RootPath, "cdrom0:\\");
    sprintf((char *)ScePath, "cdrom0:\\");










































}






unsigned char *GetRootPath(void)
{
    return RootPath;
}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. The order of
 * the file's variables in .debug has a use of ScePath behind GetRootPath, and the lines leave room
 * for a function of GetRootPath's size there.
 */
unsigned char *GetScePath(void) /* derived name */
{
    return ScePath;
}







void InitFileRead(void)
{
    InitCdvdRead();
}









int FileRead(char *filename, int size, unsigned char **lpBuf, unsigned char bSynch, int index,
             int filetype, unsigned int align)
{
    return CdvdRead(filename, size, lpBuf, bSynch, index, filetype, align);
}










void FileReadControl(int bDraw)
{
    CdvdAsyncProc(bDraw);
}










void FileBackReadControl(void)
{
    CdvdBackReadProc();
}










int FileCheckAsyncBusy(void)
{
    return CdvdCheckAsyncBusy();
}























void AfterFileReadFunc(unsigned char *lpAddr, int index, int fileType, int size)
{




    switch (fileType) {
    case FILETYPE_MDL_BND:
    case FILETYPE_MDL_BND | FILETYPE_FIXBUF:
        RemapBinderFile(lpAddr);
        SetMdlBndFile(index);

        if (GameSt.GameMode != GAME_MODE_MINIGAME) {

            if (index == 0) {

                MyAppear(0, &MdlMng[MDLMNG_MY], VW, 0.0f);
            }

            if (GameSt.PlayerId != 2) {
                if (index == 270) {
                    InitMyWeapon();
                }
            }
        }

        break;
    case FILETYPE_CAMERA:
        RemapCamData(lpAddr);
        break;
    case FILETYPE_MAP:
        RemapMapFile(lpAddr);
        ReadMapMdlFile(lpAddr);
        break;
    case FILETYPE_FONT_CCM:
    case FILETYPE_FONT_TM2:
        break;

    case FILETYPE_MDL_LINK:
        RemapMdlLink(lpAddr);
        SetMdlData(index, lpAddr);
        break;
    case FILETYPE_TEX_LIST:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 2);
        break;
    case FILETYPE_GAME_TEX:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 2);

        FsFontSetTexBuf(2, GetTexMngByName(GetGameTexList(), "iconfont.tm2")->lpTm2);

        ItemMng_CallBack_FinishLoadFile_ItemList();
        break;
    case FILETYPE_MAP_TEX:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 1);
        SetMapTexListFile(index);
        break;
    case FILETYPE_ANI:
        RemapMdlLink(lpAddr);
        SetAniData(index, lpAddr);
        break;
    case FILETYPE_HDL:
        RemapMdlLink(lpAddr);
        SetHdlData(index, lpAddr);
        break;
    case FILETYPE_SDL:
        RemapMdlLink(lpAddr);
        SetSdlData(index, lpAddr);
        break;
    case FILETYPE_12:
        break;
    case FILETYPE_RTA:
        RemapBinderFile(lpAddr);

        Rta_BndReadEndCallBack();
        break;
#ifndef VERSION_JPN
    case FILETYPE_MSG:
#endif
        break;
    case FILETYPE_STAGE_TEX:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 1);
        break;
    case FILETYPE_MAP_ICON:
        break;
    case FILETYPE_MENU_BND:
        RemapBinderFile(lpAddr);

        if (Menu_GetLastReloadType() == KUON_MENU_RELOAD_FLAG_TITLE) {
            Menu_FileReadCallBack(KUON_MENU_RELOAD_FLAG_TITLE);
            KnMenuMng_ReMakeMenu(KUON_MENU__MAKE_TITLE);
        }
        else if (Menu_GetLastReloadType() == KUON_MENU_RELOAD_FLAG_GAME) {
            Menu_FileReadCallBack(KUON_MENU_RELOAD_FLAG_GAME);
            KnMenuMng_ReMakeMenu(KUON_MENU__MAKE_GAME);

            SetFixMemoryEndIndex();
        }
        break;
    case FILETYPE_SCRIPT:
        SetScript(size, lpAddr);
        break;
    case FILETYPE_DEBUG_PARAM:
    case FILETYPE_MSG_TEX:
    case 129:
        break;

    case FILETYPE_DRAMA:
        RemapDramaData(lpAddr);
        if (index) SetDramaData();
        break;
    case FILETYPE_SEC:
        SND_LoadSecFromFileInMemory(index, lpAddr);
        break;
    case FILETYPE_RAND_SE:
        SND_LoadRandSeFromFileInMemory(lpAddr);
        break;
    case FILETYPE_ENE_PARAM:
        RemapBinderFile(lpAddr);
        break;
    case FILETYPE_SQ:
        SND_SqPrepare();
        break;
    case FILETYPE_SCENE:
        SetSceneBndFile();
        break;
    case FILETYPE_26:
        break;
    case FILETYPE_SFX_BND:
        SfxFIO_CallBack_FinishLoadSfxBindFile();
        break;
    case FILETYPE_28:
        break;
    case FILETYPE_RIDDLE:
        SetRiddleData();
        break;
    case FILETYPE_30:
        break;

    case FILETYPE_MIZ:
        RemapMiz(lpAddr);
        break;



    case FILETYPE_MOVIE_MSG:
    case 130:
        break;
    }
}
