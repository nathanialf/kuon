/*
 * MGPad.h
 *
 * The minigame's modes, driven by the pad. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGPad.c).
 */
#ifndef SEIMEI_MGPAD_H
#define SEIMEI_MGPAD_H

void SetLoopOutFlag(unsigned char Flag);
unsigned char GetLoopOutFlag(void);
unsigned char *GetChoisePiecePos(void);
unsigned char *GetChoiseDiePos(void);
void SetTimerFrameNum(unsigned char FrameNum);
unsigned char *GetMenuPos(void);
void SetMenuPos(unsigned char pos);
void SetPieceAnimeMovePos(unsigned int PieceID);
void SetChoisePiecePosSearch(unsigned char mode);
void MGPadCtrl(void);

#endif /* SEIMEI_MGPAD_H */
