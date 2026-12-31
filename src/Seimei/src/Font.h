/*
 * Font.h (header name derived: the image names only Font.c)
 *
 * The font the debug and system text is drawn with.
 */
#pragma once

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} FONT_COLOR; /* derived name */

void FontInit(int Type);         /* the parameter is unused: its name is derived */
void FontDrawBegin(int bPacket); /* the parameter is unused: its name is derived */
void FontDrawEnd(void);
void SetFontColor(FONT_COLOR col);
void SetFontColorRGBA(unsigned int rgba);
void SetLastFontColor(void);
void GetFontColor(FONT_COLOR *col);
void FontPrintXY(float x, float y, char *lpFormat, ...);
void FontPrintInRect(float left, float top, float right, float bottom, char *lpFormat, ...);
void TransFontTex(void);
