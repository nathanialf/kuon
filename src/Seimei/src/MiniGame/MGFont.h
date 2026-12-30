/*
 * MGFont.h
 *
 * The minigame's text. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGFont.c).
 */
#ifndef SEIMEI_MGFONT_H
#define SEIMEI_MGFONT_H

/* The font entry points it is drawn with; their files' headers are not in the tree yet. */
typedef struct {
    unsigned char r; /* 0 */
    unsigned char g; /* 1 */
    unsigned char b; /* 2 */
    unsigned char a; /* 3 */
} FONT_COLOR;        /* derived name */

void SetFontColor(FONT_COLOR col);                              /* Font.c */
void SetLastFontColor(void);                                    /* Font.c */
void FontPrintXY(float x, float y, char *lpFormat, ...);        /* Font.c */
void FontDrawBegin(void);                                       /* Font.c */
void FontDrawEnd(void);                                         /* Font.c */
int FsFontSetScale(float x, float y);                           /* fslib/lib/FsFont.c */
int FsFontReplaceText(void *dstStr, void *srcStr, char *vlist); /* fslib/lib/FsFont.c */

void MGFontDrawBegin(int curFont);
void MGFontDrawEnd(void);
void MGFontPrintXYSclColShadow(float x, float y, float scl_x, float scl_y, FONT_COLOR col,
                               FONT_COLOR col_shadow, char *lpFormat, ...);

#endif /* SEIMEI_MGFONT_H */
