/*
 * File.h (header name derived: the image names only File.c)
 *
 * File reading: the disc file system, and what is done with each kind of file once it is read.
 */
#pragma once

void InitFileSystem(void);
void ReadRootPath(void);
unsigned char *GetRootPath(void);
void InitFileRead(void);
int FileRead(char *filename, int size, unsigned char **lpBuf, unsigned char bSynch, int index,
             int filetype, unsigned int align);
void FileReadControl(int bDraw);
void FileBackReadControl(void);
int FileCheckAsyncBusy(void);
extern unsigned char ScePath[128];
extern unsigned char RootPath[128];
extern unsigned int GlobalLoadTimer;

void AfterFileReadFunc(unsigned char *lpAddr, int index, int fileType, int size);

/* The other sources' entry points this file calls, whose headers are not in the tree yet. */
int CdvdRead(char *filename, int size, unsigned char **lpBuf, unsigned char bSynch, int index,
             int filetype, unsigned int align);                    /* Cdvd.c */
int CdvdCheckAsyncBusy(void);                                      /* Cdvd.c */
void CdvdBackReadProc(void);                                       /* Cdvd.c */
unsigned int CdvdAsyncProc(int bDraw);                             /* Cdvd.c */
void InitCdvdRead(void);                                           /* Cdvd.c */
void RemapBinderFile(void *lpBuf);                                 /* Binder.c */
void RemapCamData(void *lpBuf);                                    /* Camera.c */
void SetAniData(int Index, void *lpMdlLink);                       /* AniFile.c */
void SetSdlData(int Index, void *lpMdlLink);                       /* ShadowVolume.c */
void Rta_BndReadEndCallBack(void);                                 /* Rta.c */
int SetScript(int size, void *lpScrBuf);                           /* Script.c */
void RemapDramaData(void *lpBuf);                                  /* Drama.c */
void SetDramaData(void);                                           /* Drama.c */
void SetSceneBndFile(void);                                        /* Scene.c */
void SetRiddleData(void);                                          /* Riddle.c */
int FsFontSetTexBuf(int id, void *pTexFileBuf);                    /* FsFont.c */
int SND_LoadSecFromFileInMemory(unsigned char SeKind, void *pSec); /* Snd.c */
int SND_LoadRandSeFromFileInMemory(void *pRandSe);                 /* SndVoice.c */
void SND_SqPrepare(void);                                          /* SndSq.c */
void SfxFIO_CallBack_FinishLoadSfxBindFile(void);                  /* SfxFileIO.c */

enum _KUON_MENU__TYPE_EN {
    KUON_MENU__MAKE_NONE = 100,
    KUON_MENU__MAKE_TITLE = 101,
    KUON_MENU__MAKE_GAME = 102,
};

enum _KUON_MENU__RELOAD_FLAG_EN {
    KUON_MENU_RELOAD_FLAG_GAME = 0x4000,
    KUON_MENU_RELOAD_FLAG_TITLE = 0x8000,
};

int KnMenuMng_ReMakeMenu(enum _KUON_MENU__TYPE_EN menu_id);       /* KuonMenu.c */
enum _KUON_MENU__RELOAD_FLAG_EN Menu_GetLastReloadType(void);     /* menu_util.c */
int Menu_FileReadCallBack(enum _KUON_MENU__RELOAD_FLAG_EN _type); /* menu_util.c */
