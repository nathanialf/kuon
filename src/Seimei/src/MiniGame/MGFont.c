#include "MGFont.h"
#include "FsFont.h"
#include "stdarg.h"

void MGFontDrawBegin(int curFont)
{
    FontDrawBegin(curFont);
}

void MGFontDrawEnd(void)
{
    FontDrawEnd();
}

void MGFontPrintXYSclColShadow(float x, float y, float scl_x, float scl_y, FONT_COLOR col,
                               FONT_COLOR col_shadow, char *lpFormat, ...)
{
    va_list vlist;
    char tmp[512];

    if (lpFormat != 0) {
        va_start(vlist, lpFormat);
        if (lpFormat != 0) {
            FsFontReplaceText(tmp, lpFormat, vlist);
            tmp[511] = 0;
            tmp[510] = 0;
        } else {
            tmp[0] = 0;
        }

        SetFontColor(col_shadow);
        FsFontSetScale(scl_x, scl_y);
        FontPrintXY(x + 2.0f, y + 2.0f, tmp);
        SetLastFontColor();

        SetFontColor(col);
        FsFontSetScale(scl_x, scl_y);
        FontPrintXY(x, y, tmp);
        SetLastFontColor();
    }
}
