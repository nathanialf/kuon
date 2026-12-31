/*
 * Title.h (header name derived: the image names only Title.c)
 *
 * The title: its logos, its menu, and the choice of a chapter and of a game mode.
 */
#ifndef SEIMEI_TITLE_H
#define SEIMEI_TITLE_H

void TitleLoop(int AfterClear);
void FreeTitleTexture(void);
void LoadTitleTexture(void);

#ifdef VERSION_PAL
void SelectLanguage(void); /* derived name */
#endif

#endif /* SEIMEI_TITLE_H */
