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

/*
 * Derived, with MGFontPrintXYSclCol. The link removed both: nothing refers to them. .debug has two
 * char[512] more than there are variables of that type, and lines 37 to 114 are free. The bodies
 * are the one of MGFontPrintXYSclColShadow; what they leave out is a guess from its name.
 */
void MGFontPrintXY(float x, float y, char *lpFormat, ...) /* derived name */
{
    va_list vlist;
    char tmp[512];

    if (lpFormat != 0) {
        va_start(vlist, lpFormat);
        FsFontReplaceText(tmp, lpFormat, vlist);
        FontPrintXY(x, y, tmp);
    }
}

void MGFontPrintXYSclCol(float x, float y, float scl_x, float scl_y, FONT_COLOR col, char *lpFormat,
                         ...) /* derived name */
{
    va_list vlist;
    char tmp[512];

    if (lpFormat != 0) {
        va_start(vlist, lpFormat);
        FsFontReplaceText(tmp, lpFormat, vlist);
        SetFontColor(col);
        FsFontSetScale(scl_x, scl_y);
        FontPrintXY(x, y, tmp);
        SetLastFontColor();
    }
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
        } else
            tmp[0] = 0;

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
