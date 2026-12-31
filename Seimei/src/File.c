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
#include "sfx/SfxFileIO.h"
#include "sce/libcdvd.h"
#include "sce/sifrpc.h"
#include "sce/stdio.h"
#include "sce/string.h"

int sceFsReset(void); /* sifdev.h */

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
    case 0:
    case 128:
        RemapBinderFile(lpAddr);
        SetMdlBndFile(index);

        if (GameSt.GameMode != 4) {

            if (index == 0) {

                MyAppear(0, &MdlMng[160], VW, 0.0f);
            }

            if (GameSt.PlayerId != 2) {
                if (index == 270) {
                    InitMyWeapon();
                }
            }
        }

        break;
    case 1:
        RemapCamData(lpAddr);
        break;
    case 2:
        RemapMapFile(lpAddr);
        ReadMapMdlFile(lpAddr);
        break;
    case 3:
    case 4:
        break;

    case 5:
        RemapMdlLink(lpAddr);
        SetMdlData(index, lpAddr);
        break;
    case 6:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 2);
        break;
    case 7:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 2);

        FsFontSetTexBuf(2, GetTexMngByName(GetGameTexList(), "iconfont.tm2")->lpTm2);

        ItemMng_CallBack_FinishLoadFile_ItemList();
        break;
    case 8:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 1);
        SetMapTexListFile(index);
        break;
    case 9:
        RemapMdlLink(lpAddr);
        SetAniData(index, lpAddr);
        break;
    case 10:
        RemapMdlLink(lpAddr);
        SetHdlData(index, lpAddr);
        break;
    case 11:
        RemapMdlLink(lpAddr);
        SetSdlData(index, lpAddr);
        break;
    case 12:
        break;
    case 13:
        RemapBinderFile(lpAddr);

        Rta_BndReadEndCallBack();
        break;
    case 14:
        break;
    case 17:
        RemapMdlLink(lpAddr);
        SetTexList(lpAddr, 1);
        break;
    case 15:
        break;
    case 16:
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
    case 18:
        SetScript(size, lpAddr);
        break;
    case 19:
    case 20:
    case 129:
        break;

    case 21:
        RemapDramaData(lpAddr);
        if (index) SetDramaData();
        break;
    case 22:
        SND_LoadSecFromFileInMemory(index, lpAddr);
        break;
    case 33:
        SND_LoadRandSeFromFileInMemory(lpAddr);
        break;
    case 23:
        RemapBinderFile(lpAddr);
        break;
    case 24:
        SND_SqPrepare();
        break;
    case 25:
        SetSceneBndFile();
        break;
    case 26:
        break;
    case 27:
        SfxFIO_CallBack_FinishLoadSfxBindFile();
        break;
    case 28:
        break;
    case 29:
        SetRiddleData();
        break;
    case 30:
        break;

    case 31:
        RemapMiz(lpAddr);
        break;



    case 32:
    case 130:
        break;
    }
}
