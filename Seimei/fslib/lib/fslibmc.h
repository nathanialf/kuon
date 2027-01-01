/*
 * fslibmc.h: declarations of fslibmc.c, the memory card. The image does not name the header; its
 * name is derived from the source file's.
 */
#ifndef FSLIBMC_H
#define FSLIBMC_H

#include "sce/libmc.h"

/* What fsmc_MessageCheck tells: nothing, or how the last request ended. */
#define MC_MSG_NONE 0        /* derived name */
#define MC_MSG_CHANGED 2     /* derived name: another card */
#define MC_MSG_NO_FORMAT 3   /* derived name */
#define MC_MSG_NO_FORMAT_2 4 /* derived name: another card, without a format */
#define MC_MSG_LACKING 31    /* derived name: too little room */
#define MC_MSG_FORMAT_OK 52  /* derived name */
#define MC_MSG_SAVE_OK 62    /* derived name */
#define MC_MSG_LOAD_OK 72    /* derived name */

int fsmc_GetFileInfo(int port, int slot);
int fsmc_GetDir(int port, int slot, char *name, unsigned int mode, unsigned int maxent,
                sceMcTblGetDir *table);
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
