/*
 * FsFontRect.h: declarations of FsFontRect.c. The image does not name the header; its name is derived from
 * the source file's.
 */
#ifndef FSFONTRECT_H
#define FSFONTRECT_H

struct _FS_FONT_RECT_ST {
    float left;
    float top;
    float right;
    float bottom;
};

void FsFontSetRect(struct _FS_FONT_RECT_ST *pRect, float left, float top, float right,
                   float bottom);

#endif /* FSFONTRECT_H */
