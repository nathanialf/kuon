/*
 * MmoFsFontRect.c: the font library's rectangle.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */

#include "MmoFsFontRect.h"

void MmoFsFontSetRect(struct _FS_FONT_RECT_ST *pRect, float left, float top, float right,
                      float bottom)
{
    pRect->left = left;
    pRect->top = top;
    pRect->right = right;
    pRect->bottom = bottom;
}
