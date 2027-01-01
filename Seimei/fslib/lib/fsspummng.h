/*
 * fsspummng.h: declarations of fsspummng.c. The image does not name the header; its name is
 * derived from the source file's.
 */
#ifndef FSSPUMMNG_H
#define FSSPUMMNG_H

void FsSpuMmng_Init(void);
void FsSpuMmng_AddMemBlock(int id, int iSpuAddr, int iSize);
int FsSpuMmng_Alloc(int id, int iSize);
void FsSpuMmng_Free(int id, int iSpuAddr);

#endif /* FSSPUMMNG_H */
