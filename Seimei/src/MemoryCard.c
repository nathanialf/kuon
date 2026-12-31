#include "MemoryCard.h"
#include "Camera.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "MCIconData.h"
#include "Main.h"
#include "Model.h"
#include "My.h"
#include "Script.h"
#include "Sound/Snd.h"
#include "Sound/SndSq.h"
#include "Sound/VagStm.h"
#include "fslib/lib/fslibmc.h"
#include "sce/libmc.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "sce/string.h"

/* The vector of icon.sys, which has the alignment of its float.  Derived name. */
typedef float ICON_FVECTOR[4];

/* The browser's icon.sys. */
typedef struct {
    unsigned char Head[4];
    unsigned short Reserv1;
    unsigned short OffsLF;
    unsigned int Reserv2;
    unsigned int TransRate;
    int BgColor[4][4];
    ICON_FVECTOR LightDir[3];
    ICON_FVECTOR LightColor[3];
    ICON_FVECTOR Ambient;
    unsigned char TitleName[68];
    unsigned char FnameView[64];
    unsigned char FnameCopy[64];
    unsigned char FnameDel[64];
    unsigned char Reserve3[512];
} ICON_SYS; /* derived name */

typedef struct {
    unsigned char Mode;
    unsigned char State;
    unsigned char Port;
    unsigned char Slot;
    unsigned char Data;
    unsigned char Retry;
    unsigned char Message[2];
    int (*Function)(void);
    ICON_SYS *lpIconSys;
    unsigned char *lpIconData[3];
    unsigned int IconSize[3];
} MEMORY_CARD_MNG; /* derived name */

static MEMORY_CARD_MNG MemoryCardMng;
static SAVE_DATA SaveData;
static SAVE_SYSTEM SaveSys;
static sceMcTblGetDir MCLoadList[8] __attribute__((aligned(64)));
static unsigned char FileName[64];
static unsigned char SavePointID[20];
static int MCLoadListNum;

static MEMORY_CARD_MNG *lpMCMng = &MemoryCardMng;

static ICON_SYS IconSys = {
#include "MemoryCard/IconSys.inc"
};

static int MCProcCheck(void);
static int MCProcEasyCheck(void);
static int MCProcLoadList(void);
static int MCProcLoadData(void);
static int MCProcSaveData(void);
static int MCProcSaveHeader(void);
static int MCProcFormat(void);
static void CopyLoadData(int Index);
static void MakeSaveData(int Index);
static void SetSaveClear(void);

/* The save point of a scene.  Derived name: the image has no copy of this function. */
static unsigned char GetSavePointID(unsigned char SceneNo)
{
    int i;

    for (i = 0; i < 20; i++)
    {
        if (SavePointID[i] == SceneNo)
            return i;
    }
    return 200;
}












































































void InitMemoryCard(void)
{
    while (fsmc_Init() < 0)
        ;

    memset(lpMCMng, 0, sizeof(MEMORY_CARD_MNG));

    lpMCMng->lpIconSys = &IconSys;
    lpMCMng->lpIconData[0] = GetIconDataPtr();
    lpMCMng->lpIconData[1] = NULL;
    lpMCMng->lpIconData[2] = NULL;
    lpMCMng->IconSize[0] = GetIconDataSize();
    lpMCMng->IconSize[1] = 0;
    lpMCMng->IconSize[2] = 0;
}






int MemoryCardStart(unsigned char Mode, unsigned char Port, unsigned char Data)
{















    if (lpMCMng->State != 0)
        return -1;

    lpMCMng->Mode = Mode;
    lpMCMng->Port = Port;
    lpMCMng->Slot = 0;
    lpMCMng->Data = Data;
    lpMCMng->Retry = 0;
    switch (Mode) {
    case 0:
        lpMCMng->State = 1;
        lpMCMng->Function = MCProcCheck;





        lpMCMng->Message[Port] = 0;

        break;
    case 6:
        lpMCMng->State = 1;
        lpMCMng->Function = MCProcEasyCheck;
        lpMCMng->Message[Port] = 0;
        break;
    case 1:
        lpMCMng->State = 1;
        lpMCMng->Function = MCProcLoadList;
        lpMCMng->Message[Port] = 0;
        break;
    case 2:
        lpMCMng->State = 1;
        lpMCMng->Function = MCProcLoadData;
        lpMCMng->Message[Port] = 0;
        break;
    case 3:
        lpMCMng->State = 1;
        lpMCMng->Function = MCProcSaveData;
        lpMCMng->Message[Port] = 0;
        break;
    case 4:
        lpMCMng->State = 1;

        lpMCMng->Function = MCProcLoadList;
        lpMCMng->Message[Port] = 0;
        break;
    case 5:
        lpMCMng->State = 1;
        lpMCMng->Function = MCProcFormat;
        lpMCMng->Message[Port] = 0;
        break;
    }

    return 0;
}






int MemoryCardProc(void)
{
    int Ret;

    if (lpMCMng->State == 0)
        return 0;

    Ret = lpMCMng->Function();


    if (Ret != 0) {
        if (Ret > 0 && lpMCMng->Mode == 4 && lpMCMng->Function == MCProcLoadList) {
            lpMCMng->State = 1;
            lpMCMng->Function = MCProcSaveHeader;
            Ret = 0;
        }
        else {
            lpMCMng->State = 0;
        }
    }

    return Ret;
}






static int MCProcCheck(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();









        if (lpMCMng->Message[lpMCMng->Port] != 0 && lpMCMng->Message[lpMCMng->Port] != 2)

            return -1;


        lpMCMng->State = 4;

    case 4:
#ifdef VERSION_KOR
        Ret = fsmc_GetDir(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON", 0, 8, MCLoadList);
#else
        Ret = fsmc_GetDir(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON", 0, 8, MCLoadList);
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 5;
        lpMCMng->Retry = 0;

    case 5:
        if (fsmc_FuncCheck() > 0)
            break;
        MCLoadListNum = fsmc_GetDirPoints();













        if (MCLoadListNum == 0 && lpMCMng->Message[lpMCMng->Port] != 2) {
            if (GetNeedCluster(0) > fsmc_GetFreeMemory(lpMCMng->Port, lpMCMng->Slot)) {
                lpMCMng->Message[lpMCMng->Port] = 31;
                return -1;
            }
        }

        return 1;
    }

    return 0;
}






static int MCProcEasyCheck(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();









        if (lpMCMng->Message[lpMCMng->Port] != 0 && lpMCMng->Message[lpMCMng->Port] != 2)

            return -1;

        return 1;
    }

    return 0;
}






static int MCProcLoadList(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] == 3 || lpMCMng->Message[lpMCMng->Port] == 4)
        {
            lpMCMng->Message[lpMCMng->Port] = 0;
            MCLoadListNum = 0;

            memset(&SaveSys, 0, sizeof(SaveSys));



            return 1;
        }

        if (lpMCMng->Message[lpMCMng->Port] != 0 && lpMCMng->Message[lpMCMng->Port] != 2)

            return -1;

        lpMCMng->State = 4;

    case 4:
#ifdef VERSION_KOR
        Ret = fsmc_GetDir(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON", 0, 8, MCLoadList);
#else
        Ret = fsmc_GetDir(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON", 0, 8, MCLoadList);
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 5;
        lpMCMng->Retry = 0;

    case 5:
        if (fsmc_FuncCheck() > 0)
            break;
        MCLoadListNum = fsmc_GetDirPoints();
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 0)
            return -1;

        if (MCLoadListNum == 0)
        {
            memset(&SaveSys, 0, sizeof(SaveSys));



            return 1;
        }
        lpMCMng->State = 6;


    case 6:
#ifdef VERSION_KOR
        Ret = fsmc_DataRead(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/BKSLKA-25171-KUON",
#else
        Ret = fsmc_DataRead(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/BASLUS-21007-KUON",
#endif
                            &SaveSys, sizeof(SaveSys));


        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 7;
        lpMCMng->Retry = 0;

    case 7:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 72)
            return -1;

        return 1;
    }

    return 0;
}






static int MCProcLoadData(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 0) {
            return -1;
        }
        lpMCMng->State = 8;

    case 8:
#ifdef VERSION_KOR
        sprintf((char *)FileName, "/BKSLKA-25171-KUON/BKSLKA-25171-KUON%02d", lpMCMng->Data);
#else
        sprintf((char *)FileName, "/BASLUS-21007-KUON/BASLUS-21007-KUON%02d", lpMCMng->Data);
#endif
        Ret = fsmc_DataRead(lpMCMng->Port, lpMCMng->Slot, (char *)FileName, &SaveData, sizeof(SaveData));
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 9;
        lpMCMng->Retry = 0;

    case 9:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 72)
            return -1;

        CopyLoadData(lpMCMng->Data);



        return 1;
    }

    return 0;
}






static int MCProcSaveData(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 0) {
            return -1;
        }

        if (MCLoadListNum != 0)
        {
            if (SaveSys.SaveDataHeader[lpMCMng->Data].Use == 0 && fsmc_GetFreeMemory(lpMCMng->Port, lpMCMng->Slot) < 2)
            {
                lpMCMng->Message[lpMCMng->Port] = 31;
                return -1;
            }
            goto save;
        }
        lpMCMng->State = 10;

    case 10:
#ifdef VERSION_KOR
        Ret = fsmc_MkDir(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON");
#else
        Ret = fsmc_MkDir(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON");
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 11;
        lpMCMng->Retry = 0;

    case 11:
        if (fsmc_FuncCheck() > 0)
            break;







    save:
        MakeSaveData(lpMCMng->Data);
        lpMCMng->State = 14;

    case 14:
#ifdef VERSION_KOR
        sprintf((char *)FileName, "/BKSLKA-25171-KUON/BKSLKA-25171-KUON%02d", lpMCMng->Data);
#else
        sprintf((char *)FileName, "/BASLUS-21007-KUON/BASLUS-21007-KUON%02d", lpMCMng->Data);
#endif
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, (char *)FileName, &SaveData, sizeof(SaveData));
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 15;
        lpMCMng->Retry = 0;

    case 15:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;

        lpMCMng->State = 12;


    case 12:
#ifdef VERSION_KOR
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/BKSLKA-25171-KUON",
#else
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/BASLUS-21007-KUON",
#endif
                             &SaveSys, sizeof(SaveSys));


        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 13;
        lpMCMng->Retry = 0;

    case 13:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;


        if (MCLoadListNum != 0)
            return 1;
        lpMCMng->State = 16;

    case 16:
#ifdef VERSION_KOR
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/view.ico", lpMCMng->lpIconData[0], lpMCMng->IconSize[0]);
#else
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/view.ico", lpMCMng->lpIconData[0], lpMCMng->IconSize[0]);
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 17;
        lpMCMng->Retry = 0;

    case 17:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;

        lpMCMng->State = 18;

    case 18:
#ifdef VERSION_KOR
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/icon.sys", lpMCMng->lpIconSys, sizeof(ICON_SYS));
#else
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/icon.sys", lpMCMng->lpIconSys, sizeof(ICON_SYS));
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 19;
        lpMCMng->Retry = 0;

    case 19:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;


        MCLoadListNum = 1;
        return 1;
    }

    return 0;
}






static int MCProcSaveHeader(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 0) {
            return -1;
        }

        if (MCLoadListNum != 0)
            goto save;
        lpMCMng->State = 10;

    case 10:
#ifdef VERSION_KOR
        Ret = fsmc_MkDir(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON");
#else
        Ret = fsmc_MkDir(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON");
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 11;
        lpMCMng->Retry = 0;

    case 11:
        if (fsmc_FuncCheck() > 0)
            break;







    save:
        SetSaveClear();
        lpMCMng->State = 12;


    case 12:
#ifdef VERSION_KOR
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/BKSLKA-25171-KUON",
#else
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/BASLUS-21007-KUON",
#endif
                             &SaveSys, sizeof(SaveSys));


        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 13;
        lpMCMng->Retry = 0;

    case 13:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;


        if (MCLoadListNum != 0)
            return 1;
        lpMCMng->State = 16;

    case 16:
#ifdef VERSION_KOR
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/view.ico", lpMCMng->lpIconData[0], lpMCMng->IconSize[0]);
#else
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/view.ico", lpMCMng->lpIconData[0], lpMCMng->IconSize[0]);
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 17;
        lpMCMng->Retry = 0;

    case 17:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;

        lpMCMng->State = 18;

    case 18:
#ifdef VERSION_KOR
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BKSLKA-25171-KUON/icon.sys", lpMCMng->lpIconSys, sizeof(ICON_SYS));
#else
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/BASLUS-21007-KUON/icon.sys", lpMCMng->lpIconSys, sizeof(ICON_SYS));
#endif
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 19;
        lpMCMng->Retry = 0;

    case 19:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 62)
            return -1;


        MCLoadListNum = 1;
        return 1;
    }

    return 0;
}






static int MCProcFormat(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case 1:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 2;
        lpMCMng->Retry = 0;

    case 2:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 0 && lpMCMng->Message[lpMCMng->Port] != 3 &&
            lpMCMng->Message[lpMCMng->Port] != 4)

            return -1;

        lpMCMng->State = 20;

    case 20:
        Ret = fsmc_Format(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = 21;
        lpMCMng->Retry = 0;

    case 21:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != 52)
            return -1;

        return 1;
    }

    return 0;
}







int GetMemoryCardMessage(unsigned char Port)
{
    return lpMCMng->Message[Port];
}







SAVE_DATA_HEADER *GetSaveDataHeader(int Index)
{
    return &SaveSys.SaveDataHeader[Index];



}






SAVE_SYSTEM *GetSaveSystem(void)
{
    return &SaveSys;
}






SAVE_DATA *GetSaveData(void)
{
    return &SaveData;
}






int GetNeedCluster(int Mode)
{
    switch (Mode) {
    case 0:
        return (lpMCMng->IconSize[0] + 1023) / 1024 + 7;
    case 1:
        return 2;
    }

    return 0;
}






int ExistKuonData(void)
{
    return MCLoadListNum;
}






int ExistSaveData(int Index)
{
    return SaveSys.SaveDataHeader[Index].Use;
}








static void CopyLoadData(int Index)
{


    GameSt.ClearCount[0] = SaveSys.ClearCount[0];
    GameSt.ClearCount[1] = SaveSys.ClearCount[1];
    GameSt.ClearCount[2] = SaveSys.ClearCount[2];
    GameSt.ExtraClear = SaveSys.ExtraClear;

    GameSt.Sugoroku |= SaveSys.Sugoroku;

    GameSt.KeyConfType = SaveSys.KeyConfType;
    GameSt.PadVib = SaveSys.PadVib;
    GameSt.Brightness = SaveSys.Brightness;
    SetVagMasterVolume(0, SaveSys.BGMVolume);
    SetVagMasterVolume(1, SaveSys.VoiceVolume);
    SND_SqSetVolume(SaveSys.BGMVolume * 255 / 16383);
    SND_SetVol(SND_VOLKIND_SE, SaveSys.SEVolume);
    g_pSndMng->SndMode = SaveSys.SndMode;

#ifndef VERSION_KOR
    GameSt.VoiceLanguage = SaveSys.VoiceLanguage;
#endif



    GameSt.PlayerId = SaveSys.SaveDataHeader[Index].Player;
    GameSt.SystemCounter = SaveSys.SaveDataHeader[Index].Time;
    GameSt.GameLevel = SaveSys.SaveDataHeader[Index].Level;





    GameSt.PenanceMode = SaveData.PlayerInfo.Penance;


    memcpy(GameEventFlag, SaveData.GameEventFlag, sizeof(SaveData.GameEventFlag));

    ItemMng_SetCollectData(SaveData.ItemData);
}






static void MakeSaveData(int Index)
{ struct _mdlmng *lpMy; MY_CTRL *lpMyCtrl; MY_EQUIP *lpEquip;
    int i;
    SaveSys.ClearCount[0] |= GameSt.ClearCount[0];
    SaveSys.ClearCount[1] |= GameSt.ClearCount[1];
    SaveSys.ClearCount[2] |= GameSt.ClearCount[2];
    SaveSys.ExtraClear |= GameSt.ExtraClear;

    SaveSys.Sugoroku |= GameSt.Sugoroku;

    SaveSys.KeyConfType = GameSt.KeyConfType;
    SaveSys.PadVib = GameSt.PadVib;
    SaveSys.Brightness = GameSt.Brightness;
    SaveSys.BGMVolume = GetVagMasterVolume(0);
    SaveSys.VoiceVolume = GetVagMasterVolume(1);
    SaveSys.SEVolume = SND_GetVol(SND_VOLKIND_SE);
    SaveSys.SndMode = g_pSndMng->SndMode;

#ifndef VERSION_KOR
    SaveSys.VoiceLanguage = GameSt.VoiceLanguage;
#endif



    SaveSys.SaveDataHeader[Index].Use = 1;
    SaveSys.SaveDataHeader[Index].Player = GameSt.PlayerId;
    SaveSys.SaveDataHeader[Index].Map = GetSavePointID(GameSt.sceneNo);
    SaveSys.SaveDataHeader[Index].Level = GameSt.GameLevel;
    SaveSys.SaveDataHeader[Index].Time = GameSt.SystemCounter;








    memset(&SaveData, 0, sizeof(SaveData));
    SaveData.PlayerInfo.Penance = GameSt.PenanceMode;
    SaveData.PlayerInfo.SceneNo = GameSt.sceneNo;
    SaveData.PlayerInfo.CameraNo = GetCurCamID();


    lpMy = &MdlMng[160];
    lpMyCtrl = lpMy->lpCtrlSt;
    lpEquip = GetMyEquip(lpMy, 0);

    SaveData.PlayerInfo.Position[0] = lpMy->Pos[0];
    SaveData.PlayerInfo.Position[1] = lpMy->Pos[1];
    SaveData.PlayerInfo.Position[2] = lpMy->Pos[2];
    SaveData.PlayerInfo.Angle = lpMy->Ang[1];
    for (i = 0; i < 2; i++) {
        SaveData.PlayerInfo.EquipType[i] = lpEquip[i].type;
        SaveData.PlayerInfo.EquipId[i] = lpEquip[i].id;
    }
    SaveData.PlayerInfo.WepId = GetMyWeaponId(lpMy);
    SaveData.PlayerInfo.Hp = lpMy->Hp;
    SaveData.PlayerInfo.HeartBeat = lpMyCtrl->HeartBeat;
    SaveData.PlayerInfo.NineHitNum = GameSt.NineHitNum;


    memcpy(SaveData.GameEventFlag, GameEventFlag, sizeof(SaveData.GameEventFlag));

    memcpy(SaveData.ItemData, ItemMng_GetCollectData(), sizeof(SaveData.ItemData));
}

/* What the game has cleared goes into the system save.
   Derived name: the image has no copy of this function. */
static void SetSaveClear(void)
{
    SaveSys.ClearCount[0] |= GameSt.ClearCount[0];
    SaveSys.ClearCount[1] |= GameSt.ClearCount[1];
    SaveSys.ClearCount[2] |= GameSt.ClearCount[2];
    SaveSys.ExtraClear |= GameSt.ExtraClear;
    SaveSys.Sugoroku |= GameSt.Sugoroku;
}















void InitSavePointID(void)
{
    unsigned short *lpMsg;
    int i;
    int SceneNo;
    for (i = 0; i < 20; i++) {
        if ((lpMsg = KnMsgMng_GetMsgStr(i + 110100)) != NULL) {
            SceneNo = 0;
            while (*lpMsg != 0)
            {
                SceneNo = SceneNo * 10 + *lpMsg - '0';



                lpMsg++;
            }
            SavePointID[i] = SceneNo;
        }
        else {
            SavePointID[i] = 200;
        }
    }
}
