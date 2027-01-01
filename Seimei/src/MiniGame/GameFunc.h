/*
 * GameFunc.h
 *
 * The minigame's text. The image does not name its headers: this one's name is
 * derived from the source it declares for (GameFunc.c).
 */
#ifndef SEIMEI_GAMEFUNC_H
#define SEIMEI_GAMEFUNC_H

void MGTextControl(void);
void MGComplsionText(void);

#ifndef VERSION_JPN
/* The messages.  MGInit.c looks them up. */
extern unsigned short **gsHdOrderSerMsg;
extern unsigned short **gsHdPlayerName[2][2];
extern unsigned short **gsHdNowPlayerMsg[2][2];
extern unsigned short **gsOrderEndMsg[2][2];
extern unsigned short **gsOrderRetryMsg;
extern unsigned short **gsHelpTurnRestMsg;
extern unsigned short **gsScoreMsg[2][3];
extern unsigned short **gsReplayMsg[3];
extern unsigned short **gsGameEndMsg[3];
extern unsigned short **gsHelpKakunin;
extern unsigned short **gsHelpDiceCast;
extern unsigned short **gsHelpChoiKoma;
extern unsigned short **gsHelpChoiDice;
#endif

#endif /* SEIMEI_GAMEFUNC_H */
