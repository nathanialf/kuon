/*
 * MGFont.h
 *
 * The minigame's text. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGFont.c).
 */
#ifndef SEIMEI_MGFONT_H
#define SEIMEI_MGFONT_H

#include "Font.h"

void MGFontDrawBegin(int curFont);
void MGFontDrawEnd(void);
void MGFontPrintXYSclColShadow(float x, float y, float scl_x, float scl_y, FONT_COLOR col,
                               FONT_COLOR col_shadow, char *lpFormat, ...);

#endif /* SEIMEI_MGFONT_H */
