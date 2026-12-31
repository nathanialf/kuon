/*
 * File.h (header name derived: the image names only File.c)
 *
 * File reading: the disc file system, and what is done with each kind of file once it is read.
 */
#pragma once

#include "KuonMenu.h"

void InitFileSystem(void);
void ReadRootPath(char *lpArg); /* the parameter is unused: its name is derived */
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
void Rta_BndReadEndCallBack(void); /* Rta.c */

enum _KUON_MENU__RELOAD_FLAG_EN Menu_GetLastReloadType(void);     /* menu_util.c */
int Menu_FileReadCallBack(enum _KUON_MENU__RELOAD_FLAG_EN _type); /* menu_util.c */
