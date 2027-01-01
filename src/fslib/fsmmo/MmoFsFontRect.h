/*
 * MmoFsFontRect.h (header name derived)
 *
 * The font library's rectangle.
 */
#ifndef MMOFSFONTRECT_H
#define MMOFSFONTRECT_H

struct _FS_FONT_RECT_ST {
    float left;
    float top;
    float right;
    float bottom;
};

void MmoFsFontSetRect(struct _FS_FONT_RECT_ST *pRect, float left, float top, float right,
                      float bottom);

#endif /* MMOFSFONTRECT_H */
