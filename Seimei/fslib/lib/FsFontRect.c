#include "FsFontRect.h"

























void FsFontSetRect(struct _FS_FONT_RECT_ST *pRect, float left, float top, float right, float bottom)
{
    pRect->left = left;
    pRect->top = top;
    pRect->right = right;
    pRect->bottom = bottom;
}
