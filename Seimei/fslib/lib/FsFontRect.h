/*
 * FsFontRect.h: declarations of FsFontRect.c. The image does not name the header; its name is derived from
 * the source file's.
 */
#ifndef FSFONTRECT_H
#define FSFONTRECT_H

typedef struct _FS_FONT_RECT_ST {
    float left;
    float top;
    float right;
    float bottom;
} FS_FONT_RECT; /* derived name */

void FsFontSetRect(FS_FONT_RECT *pRect, float left, float top, float right, float bottom);

#endif /* FSFONTRECT_H */
