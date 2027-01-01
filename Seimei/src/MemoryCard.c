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
#ifdef VERSION_PAL
#define SAVE_NAME "BESLES-53411-KUON" /* derived name */
#elif defined(VERSION_JPN)
#define SAVE_NAME "BISLPS-25329-KUON" /* derived name */
#elif defined(VERSION_KOR)
#define SAVE_NAME "BKSLKA-25171-KUON" /* derived name */
#else
#define SAVE_NAME "BASLUS-21007-KUON" /* derived name */
#endif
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

/* What a procedure of the card does now: a request, then the wait for its end.  Derived names. */
#define MC_STATE_IDLE 0
#define MC_STATE_INFO 1
#define MC_STATE_INFO_WAIT 2
#define MC_STATE_DIR 4
#define MC_STATE_DIR_WAIT 5
#define MC_STATE_LOAD_SYS 6
#define MC_STATE_LOAD_SYS_WAIT 7
#define MC_STATE_LOAD_DATA 8
#define MC_STATE_LOAD_DATA_WAIT 9
#define MC_STATE_MKDIR 10
#define MC_STATE_MKDIR_WAIT 11
#define MC_STATE_SAVE_SYS 12
#define MC_STATE_SAVE_SYS_WAIT 13
#define MC_STATE_SAVE_DATA 14
#define MC_STATE_SAVE_DATA_WAIT 15
#define MC_STATE_SAVE_ICON 16
#define MC_STATE_SAVE_ICON_WAIT 17
#define MC_STATE_SAVE_ICON_SYS 18
#define MC_STATE_SAVE_ICON_SYS_WAIT 19
#define MC_STATE_FORMAT 20
#define MC_STATE_FORMAT_WAIT 21





















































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















    if (lpMCMng->State != MC_STATE_IDLE)
        return -1;

    lpMCMng->Mode = Mode;
    lpMCMng->Port = Port;
    lpMCMng->Slot = 0;
    lpMCMng->Data = Data;
    lpMCMng->Retry = 0;
    switch (Mode) {
    case MC_MODE_CHECK:
        lpMCMng->State = MC_STATE_INFO;
        lpMCMng->Function = MCProcCheck;





        lpMCMng->Message[Port] = MC_MSG_NONE;

        break;
    case MC_MODE_EASY_CHECK:
        lpMCMng->State = MC_STATE_INFO;
        lpMCMng->Function = MCProcEasyCheck;
        lpMCMng->Message[Port] = MC_MSG_NONE;
        break;
    case MC_MODE_LOAD_LIST:
        lpMCMng->State = MC_STATE_INFO;
        lpMCMng->Function = MCProcLoadList;
        lpMCMng->Message[Port] = MC_MSG_NONE;
        break;
    case MC_MODE_LOAD_DATA:
        lpMCMng->State = MC_STATE_INFO;
        lpMCMng->Function = MCProcLoadData;
        lpMCMng->Message[Port] = MC_MSG_NONE;
        break;
    case MC_MODE_SAVE_DATA:
        lpMCMng->State = MC_STATE_INFO;
        lpMCMng->Function = MCProcSaveData;
        lpMCMng->Message[Port] = MC_MSG_NONE;
        break;
    case MC_MODE_SAVE_HEADER:
        lpMCMng->State = MC_STATE_INFO;

        lpMCMng->Function = MCProcLoadList;
        lpMCMng->Message[Port] = MC_MSG_NONE;
        break;
    case MC_MODE_FORMAT:
        lpMCMng->State = MC_STATE_INFO;
        lpMCMng->Function = MCProcFormat;
        lpMCMng->Message[Port] = MC_MSG_NONE;
        break;
    }

    return 0;
}






int MemoryCardProc(void)
{
    int Ret;

    if (lpMCMng->State == MC_STATE_IDLE)
        return 0;

    Ret = lpMCMng->Function();


    if (Ret != 0) {
        if (Ret > 0 && lpMCMng->Mode == MC_MODE_SAVE_HEADER && lpMCMng->Function == MCProcLoadList) {
            lpMCMng->State = MC_STATE_INFO;
            lpMCMng->Function = MCProcSaveHeader;
            Ret = 0;
        }
        else {
            lpMCMng->State = MC_STATE_IDLE;
        }
    }

    return Ret;
}






static int MCProcCheck(void)
{
    int Ret;

    switch (lpMCMng->State)
    {
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();









        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE &&
            lpMCMng->Message[lpMCMng->Port] != MC_MSG_CHANGED)
            return -1;


        lpMCMng->State = MC_STATE_DIR;

    case MC_STATE_DIR:
        Ret = fsmc_GetDir(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME, 0, 8, MCLoadList);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_DIR_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_DIR_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        MCLoadListNum = fsmc_GetDirPoints();













#ifdef VERSION_JPN
        if (MCLoadListNum == 0) {
#else
        if (MCLoadListNum == 0 && lpMCMng->Message[lpMCMng->Port] != MC_MSG_CHANGED) {
#endif
            if (GetNeedCluster(0) > fsmc_GetFreeMemory(lpMCMng->Port, lpMCMng->Slot)) {
                lpMCMng->Message[lpMCMng->Port] = MC_MSG_LACKING;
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
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();









        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE &&
            lpMCMng->Message[lpMCMng->Port] != MC_MSG_CHANGED)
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
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] == MC_MSG_NO_FORMAT || lpMCMng->Message[lpMCMng->Port] == MC_MSG_NO_FORMAT_2)
        {
            lpMCMng->Message[lpMCMng->Port] = MC_MSG_NONE;
            MCLoadListNum = 0;

            memset(&SaveSys, 0, sizeof(SaveSys));



            return 1;
        }

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE &&
            lpMCMng->Message[lpMCMng->Port] != MC_MSG_CHANGED)
            return -1;

        lpMCMng->State = MC_STATE_DIR;

    case MC_STATE_DIR:
        Ret = fsmc_GetDir(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME, 0, 8, MCLoadList);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_DIR_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_DIR_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        MCLoadListNum = fsmc_GetDirPoints();
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE)
            return -1;

        if (MCLoadListNum == 0)
        {
            memset(&SaveSys, 0, sizeof(SaveSys));



            return 1;
        }
        lpMCMng->State = MC_STATE_LOAD_SYS;


    case MC_STATE_LOAD_SYS:
        Ret = fsmc_DataRead(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/" SAVE_NAME, &SaveSys,
                            sizeof(SaveSys));


        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_LOAD_SYS_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_LOAD_SYS_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_LOAD_OK)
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
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE) {
            return -1;
        }
        lpMCMng->State = MC_STATE_LOAD_DATA;

    case MC_STATE_LOAD_DATA:
        sprintf((char *)FileName, "/" SAVE_NAME "/" SAVE_NAME "%02d", lpMCMng->Data);
        Ret = fsmc_DataRead(lpMCMng->Port, lpMCMng->Slot, (char *)FileName, &SaveData, sizeof(SaveData));
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_LOAD_DATA_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_LOAD_DATA_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_LOAD_OK)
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
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE) {
            return -1;
        }

        if (MCLoadListNum != 0)
        {
            if (SaveSys.SaveDataHeader[lpMCMng->Data].Use == 0 && fsmc_GetFreeMemory(lpMCMng->Port, lpMCMng->Slot) < 2)
            {
                lpMCMng->Message[lpMCMng->Port] = MC_MSG_LACKING;
                return -1;
            }
            goto save;
        }
        lpMCMng->State = MC_STATE_MKDIR;

    case MC_STATE_MKDIR:
        Ret = fsmc_MkDir(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_MKDIR_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_MKDIR_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;







    save:
        MakeSaveData(lpMCMng->Data);
        lpMCMng->State = MC_STATE_SAVE_DATA;

    case MC_STATE_SAVE_DATA:
        sprintf((char *)FileName, "/" SAVE_NAME "/" SAVE_NAME "%02d", lpMCMng->Data);
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, (char *)FileName, &SaveData, sizeof(SaveData));
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_DATA_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_DATA_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
            return -1;

        lpMCMng->State = MC_STATE_SAVE_SYS;


    case MC_STATE_SAVE_SYS:
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/" SAVE_NAME, &SaveSys,
                             sizeof(SaveSys));


        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_SYS_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_SYS_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
            return -1;


        if (MCLoadListNum != 0)
            return 1;
        lpMCMng->State = MC_STATE_SAVE_ICON;

    case MC_STATE_SAVE_ICON:
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/view.ico", lpMCMng->lpIconData[0], lpMCMng->IconSize[0]);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_ICON_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_ICON_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
            return -1;

        lpMCMng->State = MC_STATE_SAVE_ICON_SYS;

    case MC_STATE_SAVE_ICON_SYS:
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/icon.sys", lpMCMng->lpIconSys, sizeof(ICON_SYS));
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_ICON_SYS_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_ICON_SYS_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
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
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE) {
            return -1;
        }

        if (MCLoadListNum != 0)
            goto save;
        lpMCMng->State = MC_STATE_MKDIR;

    case MC_STATE_MKDIR:
        Ret = fsmc_MkDir(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_MKDIR_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_MKDIR_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;







    save:
        SetSaveClear();
        lpMCMng->State = MC_STATE_SAVE_SYS;


    case MC_STATE_SAVE_SYS:
        Ret = fsmc_DataWrite(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/" SAVE_NAME, &SaveSys,
                             sizeof(SaveSys));


        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_SYS_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_SYS_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
            return -1;


        if (MCLoadListNum != 0)
            return 1;
        lpMCMng->State = MC_STATE_SAVE_ICON;

    case MC_STATE_SAVE_ICON:
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/view.ico", lpMCMng->lpIconData[0], lpMCMng->IconSize[0]);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_ICON_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_ICON_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
            return -1;

        lpMCMng->State = MC_STATE_SAVE_ICON_SYS;

    case MC_STATE_SAVE_ICON_SYS:
        Ret = fsmc_IconWrite(lpMCMng->Port, lpMCMng->Slot, "/" SAVE_NAME "/icon.sys", lpMCMng->lpIconSys, sizeof(ICON_SYS));
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_SAVE_ICON_SYS_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_SAVE_ICON_SYS_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_SAVE_OK)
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
    case MC_STATE_INFO:
        Ret = fsmc_GetFileInfo(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_INFO_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_INFO_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_NONE &&
            lpMCMng->Message[lpMCMng->Port] != MC_MSG_NO_FORMAT &&
            lpMCMng->Message[lpMCMng->Port] != MC_MSG_NO_FORMAT_2)
            return -1;

        lpMCMng->State = MC_STATE_FORMAT;

    case MC_STATE_FORMAT:
        Ret = fsmc_Format(lpMCMng->Port, lpMCMng->Slot);
        if (Ret != 0)
        {
            if (Ret < 0) return -1;
            if (++lpMCMng->Retry >= 10) return -1;
            break;
        }
        lpMCMng->State = MC_STATE_FORMAT_WAIT;
        lpMCMng->Retry = 0;

    case MC_STATE_FORMAT_WAIT:
        if (fsmc_FuncCheck() > 0)
            break;
        lpMCMng->Message[lpMCMng->Port] = fsmc_MessageCheck();

        if (lpMCMng->Message[lpMCMng->Port] != MC_MSG_FORMAT_OK)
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

#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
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

#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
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


    lpMy = &MdlMng[MDLMNG_MY];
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
#ifdef VERSION_JPN
    char *lpMsg;
#else
    unsigned short *lpMsg;
#endif
    int i;
    int SceneNo;
    for (i = 0; i < 20; i++) {
#ifdef VERSION_JPN
        if ((lpMsg = (char *)KnMsgMng_GetMsgStr(i + 110100)) != NULL) {
#else
        if ((lpMsg = KnMsgMng_GetMsgStr(i + 110100)) != NULL) {
#endif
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
