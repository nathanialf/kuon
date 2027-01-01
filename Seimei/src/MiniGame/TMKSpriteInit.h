/*
 * TMKSpriteInit.h
 *
 * The sprites of the minigame's menus. The image does not name its headers: this one's name is
 * derived from the source it declares for (TMKSpriteInit.c).
 */
#ifndef SEIMEI_TMKSPRITEINIT_H
#define SEIMEI_TMKSPRITEINIT_H

void MGInitTopMenu(void);
void MGDrawSetMenuHelpWnd(unsigned char flag);
void MGInitSGHGameMemu(void);
void MGInitTMKGameMenu(void);
void MGInitOrderPlay(void);
void MGInitMainPlay(void);
void MGInitComplsion(void);
void MGInitTutorialTextView(void);
void MGInitTutorialView(void);
void MGInitSGHMenuFromTopMenuFade(void);
void MGInitTMKMenuFromTopMenuFade(void);
void MGInitTopMenuFromGameMenuFade(void);
void MGInitTopMenuMainFade(void);
void MGInitMovePieceFade(void);
void MGInitTopMenuTutorialFade(void);
void MGInitReturnTopMenuMainFade(void);
void MGInitResultWinTexAniFade(void);
void MGInitResultLoseTexAniFade(void);
void MGInitResultWinTexAniFade2(void);
void MGInitResultLoseTexAniFade2(void);
void MGInit2PModeResultWinTexAniFade(void);
void MGInit2PModeResultLoseTexAniFade(void);
void MGInit2PModeResultWinTexAniFade2(void);
void MGInit2PModeResultLoseTexAniFade2(void);
void MGInitGoTitleFade(void);
void MGTopMenuChoise(unsigned int id);
void MGTMKMenuChoise(unsigned int id);
void MGInitReturnSGHMenuFade(void);

#endif /* SEIMEI_TMKSPRITEINIT_H */
