/*
 * MemoryCard.h (header name derived: the image names only MemoryCard.c)
 *
 * The memory card: the system save, the save data and the messages about them.
 */
#pragma once

typedef struct {
    unsigned char Use;
    unsigned char Player;
    unsigned char Map;
    unsigned char Level;
    unsigned int Time;
} SAVE_DATA_HEADER; /* derived name */

typedef struct {
    unsigned char ClearCount[3];
    unsigned char ExtraClear;
    unsigned char Sugoroku;
    unsigned char KeyConfType;
    unsigned char PadVib;
    char Brightness;
    unsigned short BGMVolume;
    unsigned short VoiceVolume;
    unsigned char SEVolume;
    unsigned char SndMode;
    unsigned char VoiceLanguage;
    unsigned char unused;
    SAVE_DATA_HEADER SaveDataHeader[8];
} SAVE_SYSTEM; /* derived name */

typedef struct {
    float Position[3];
    float Angle;
    unsigned char SceneNo;
    unsigned char CameraNo;
    unsigned char EquipType[3];
    unsigned char EquipId[3];
    unsigned char WepId;
    unsigned char Hp;
    unsigned char HeartBeat;
    unsigned char Clear;
    unsigned char NineHitNum;
    unsigned char Penance;
    unsigned char unused[2];
} SAVE_PLAYER_INFO; /* derived name */

typedef struct {
    SAVE_PLAYER_INFO PlayerInfo;
    unsigned char GameEventFlag[256];
    unsigned char ItemData[512];
} SAVE_DATA; /* derived name */

void InitMemoryCard(void);
int MemoryCardStart(unsigned char Mode, unsigned char Port, unsigned char Data);
int MemoryCardProc(void);
int GetMemoryCardMessage(unsigned char Port);
SAVE_DATA_HEADER *GetSaveDataHeader(int Index);
SAVE_SYSTEM *GetSaveSystem(void);
SAVE_DATA *GetSaveData(void);
int GetNeedCluster(int Mode);
int ExistKuonData(void);
int ExistSaveData(int Index);
void InitSavePointID(void);

/* The memory card library's entry points, whose header is not in the tree yet (fslibmc.c). */
struct sceMcTblGetDir;
int fsmc_Init(void);
int fsmc_FuncCheck(void);
int fsmc_MessageCheck(void);
int fsmc_GetDirPoints(void);
int fsmc_GetFreeMemory(int port, int slot);
int fsmc_GetFileInfo(int port, int slot);
int fsmc_GetDir(int port, int slot, char *name, unsigned int mode, unsigned int maxent,
                struct sceMcTblGetDir *table);
int fsmc_DataWrite(int port, int slot, char *fname, void *dthead, unsigned int size);
int fsmc_DataRead(int port, int slot, char *fname, void *dthead, unsigned int size);
int fsmc_IconWrite(int port, int slot, char *fname, void *dthead, unsigned int size);
int fsmc_Format(int port, int slot);
int fsmc_MkDir(int port, int slot, char *dirname);
