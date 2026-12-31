/*
 * SfxFileIO.h
 *
 * Loading of the effects' bind file. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxFileIO.c).
 */
#ifndef SEIMEI_SFXFILEIO_H
#define SEIMEI_SFXFILEIO_H

/* Of Binder.c and Tex.c, declared here until this source can use their headers. */
typedef struct {
    unsigned short fileID;   /* 0 */
    unsigned short groupID;  /* 2 */
    unsigned int dataoffset; /* 4 */
    unsigned int nameoffset; /* 8 */
} BINDOFFSET;                /* derived name */

typedef struct {
    char appname[4];       /* 0 */
    unsigned int version;  /* 4 */
    unsigned int filesize; /* 8 */
    unsigned int filenum;  /* 12 */
} BINDHEAD;                /* derived name */

unsigned int GetBindNum(BINDHEAD *lpBindHead);
void RemapBinderFile(void *lpBuf);
unsigned int GetBindOffsetByIndex(BINDHEAD *lpBindHead, unsigned short Index);
void SetTexList(void *lpTexList, unsigned int ResetFlag);

char *SfxFIO_GetSfxDataFile_Data(void);
char *SfxFIO_GetPtclDataFile_Data(void);
char *SfxFIO_GetTextureFile_Data(void);
unsigned short SfxFIO_GetSfxDataNum(void);
unsigned short SfxFIO_GetPtclDataNum(void);
int SfxFIO_StartLoadSfxBindFile(char *szFilename_);
int SfxFIO_CheckLoadSfxBindFile(void);
void SfxFIO_CallBack_FinishLoadSfxBindFile(void);

#endif /* SEIMEI_SFXFILEIO_H */
