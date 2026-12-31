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
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information has two char[512] more than there are variables of that type, one or two functions'
 * (the ones left have one each). Lines 37 to 114 are free. Each of these has the one use that
 * lists it; the form of the uses and the name are derived, and what the function did is not known.
 */
void MGFontPrintXY(void) /* derived name */
{
    char tmp[512] = {0};
    char str[512] = {0};
}































































void MGFontPrintXYSclColShadow(float x, float y, float scl_x, float scl_y, FONT_COLOR col,
                               FONT_COLOR col_shadow, char *lpFormat, ...)
{
    va_list vlist;
    char tmp[512];

#ifdef VERSION_JPN
    va_start(vlist, lpFormat);
    if (lpFormat != 0)
    {
        vsnprintf(tmp, 512, lpFormat, vlist);
        tmp[511] = 0;
    }
    else tmp[0] = 0;

    SetFontColor(col_shadow);
    FsFontSetScale(scl_x, scl_y);
    FontPrintXY(x + 2.0f, y + 2.0f, tmp);
    SetLastFontColor();

    SetFontColor(col);
    FsFontSetScale(scl_x, scl_y);
    FontPrintXY(x, y, tmp);
    SetLastFontColor();
}
#else
    if (lpFormat != 0)
    {
        va_start(vlist, lpFormat);
        if (lpFormat != 0)
        {
            FsFontReplaceText(tmp, lpFormat, vlist);
            tmp[511] = 0;



            tmp[510] = 0;
        }
        else tmp[0] = 0;


        SetFontColor(col_shadow);
        FsFontSetScale(scl_x, scl_y);
        FontPrintXY(x + 2.0f, y + 2.0f, tmp);
        SetLastFontColor();

        SetFontColor(col);
        FsFontSetScale(scl_x, scl_y);
        FontPrintXY(x, y, tmp);
        SetLastFontColor();
    } }
#endif
