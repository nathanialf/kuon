/*
 * SfxFileIO.h
 *
 * Loading of the effects' bind file. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxFileIO.c).
 */
#ifndef SEIMEI_SFXFILEIO_H
#define SEIMEI_SFXFILEIO_H

#include "Binder.h"

char *SfxFIO_GetSfxDataFile_Data(void);
char *SfxFIO_GetPtclDataFile_Data(void);
char *SfxFIO_GetTextureFile_Data(void);
unsigned short SfxFIO_GetSfxDataNum(void);
unsigned short SfxFIO_GetPtclDataNum(void);
int SfxFIO_StartLoadSfxBindFile(char *szFilename_);
int SfxFIO_CheckLoadSfxBindFile(void);
void SfxFIO_CallBack_FinishLoadSfxBindFile(void);

#endif /* SEIMEI_SFXFILEIO_H */
