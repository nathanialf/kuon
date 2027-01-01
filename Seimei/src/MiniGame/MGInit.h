/*
 * MGInit.h
 *
 * Setting up the minigame's modes. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGInit.c).
 */
#ifndef SEIMEI_MGINIT_H
#define SEIMEI_MGINIT_H

#include "MiniGame.h"

unsigned char GetAIType(void);
unsigned char *GetWinNum(void);
void SetWinNumAdd(unsigned char Side);
unsigned char GetWinFlag(void);
void SetWinFlag(unsigned char flag);
void MGInitControl(void);
void MGInitTexInfo(MG_SPRITE_DRAW *lpSprite, MG_SPRITE_DRAW *lpTextureInfo);
void MGInitMdlInfo(void);
void MGFreeMdlInfo(void);
void MGInitCamData(void);
void MGInitPieceTbl(MGPIECETBL *pPieceTable);

#endif /* SEIMEI_MGINIT_H */
