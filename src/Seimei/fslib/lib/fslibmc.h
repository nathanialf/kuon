/*
 * fslibmc.h: declarations of fslibmc.c, the memory card. The image does not name the header; its
 * name is derived from the source file's.
 */
#ifndef FSLIBMC_H
#define FSLIBMC_H

#include "sce/libmc.h"

int fsmc_GetFileInfo(int port, int slot);
int fsmc_GetDir(int port, int slot, char *name, unsigned int mode, unsigned int maxent,
                struct sceMcTblGetDir *table);
int fsmc_DataWrite(int port, int slot, char *fname, void *dthead, unsigned int size);
int fsmc_DataRead(int port, int slot, char *fname, void *dthead, unsigned int size);
int fsmc_IconWrite(int port, int slot, char *fname, void *dthead, unsigned int size);
int fsmc_Format(int port, int slot);
int fsmc_MkDir(int port, int slot, char *dirname);
int fsmc_FuncCheck(void);
int fsmc_Init(void);
int fsmc_GetFreeMemory(int port, int slot);
int fsmc_GetDirPoints(void);
int fsmc_MessageCheck(void);

#endif /* FSLIBMC_H */
