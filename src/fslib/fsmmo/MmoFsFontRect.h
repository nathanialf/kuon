/*
 * MmoFsFontRect.h: declarations of MmoFsFontRect.c. The image does not name the header; its name is derived from
 * the source file's.
 */
#ifndef MMOFSFONTRECT_H
#define MMOFSFONTRECT_H

typedef struct _FS_FONT_RECT_ST {
    float left;
    float top;
    float right;
    float bottom;
} FS_FONT_RECT; /* derived name */

void MmoFsFontSetRect(FS_FONT_RECT *pRect, float left, float top, float right, float bottom);

#endif /* MMOFSFONTRECT_H */
