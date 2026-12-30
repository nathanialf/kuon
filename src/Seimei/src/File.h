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
void AfterFileReadFunc(unsigned char *lpAddr, int index, int fileType, int size);
