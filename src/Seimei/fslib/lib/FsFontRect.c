#include "FsFontRect.h"

























void FsFontSetRect(FS_FONT_RECT *pRect, float left, float top, float right, float bottom)
{
    pRect->left = left;
    pRect->top = top;
    pRect->right = right;
    pRect->bottom = bottom;
}
