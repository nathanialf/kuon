/*
 * MmoFsFontReplace.c: formatted text in UTF-16.
 * The image has no debug record of this file.  Its one function is the game's
 * FontReplaceUnicode (Seimei/fslib/lib/FsFontReplace.c), whose names it has,
 * but for the game's test for a long argument: no byte here needs it.
 * The names of the file and of its macros are derived.
 */

#include "MmoFsFontReplace.h"
#include "MmoFsCConv.h"
#include "MmoFsFont.h"
#include "sce/stdio.h"

/* beside MmoFsFont.h's codes: a wide conversion in the format, and text that does not convert */
#define FSFONT_ERR_WIDE -10
#define FSFONT_ERR_CONV -11

int MmoFontReplaceUnicode(unsigned short *destStr, unsigned short *fmtStr, va_list vaList)
{
    char *p;
    char *pUTF8;
    char tmpUTF8[768];
    char tmp[768];
    int ret;
    char *saveVaList;
    char **ppListPos;
    int isPercent;
    int formatType;

    saveVaList = vaList;
    isPercent = 0;
    formatType = 0;

    pUTF8 = tmpUTF8;
    ret = MmoFsCConvUTF16To8(pUTF8, fmtStr);
    if (ret < 0)
        return FSFONT_ERR_CONV;
    pUTF8 += ret;

    p = tmpUTF8;
    while (*p) {
        if (*p == '%') {
            isPercent = !isPercent;
            formatType = 0;
        } else {
            if (isPercent) {
                switch (*p) {
                case 'l':
                case 'L':
                    formatType = 2;
                    break;
                case 'h':
                    formatType = 1;
                    break;
                default:
                    switch (*p) {
                    case 'c':
                    case 'C':
                        if (formatType & 2)
                            return FSFONT_ERR_WIDE;
                        *p = 's';
                        ppListPos = (char **)&va_arg(vaList, int);
                        ret = MmoFsCConvUTF16To8(pUTF8, (unsigned short *)ppListPos);
                        if (ret < 0)
                            return FSFONT_ERR_CONV;
                        *ppListPos = pUTF8;
                        pUTF8 += ret;
                        break;
                    case 's':
                    case 'S':
                        if (formatType & 2)
                            return FSFONT_ERR_WIDE;
                        ppListPos = &va_arg(vaList, char *);
                        ret = MmoFsCConvUTF16To8(pUTF8, (unsigned short *)*ppListPos);
                        if (ret < 0)
                            return FSFONT_ERR_CONV;
                        *ppListPos = pUTF8;
                        pUTF8 += ret;
                        break;
                    case 'u':
                        va_arg(vaList, unsigned int);
                        break;
                    case 'd':
                    case 'i':
                    case 'o':
                    case 'x':
                    case 'X':
                        va_arg(vaList, int);
                        break;
                    case 'e':
                    case 'E':
                    case 'f':
                    case 'g':
                    case 'G':
                        va_arg(vaList, double);
                        break;
                    default:
                        formatType = 0;
                        p++;
                        continue;
                    }
                    formatType = 0;
                    isPercent = 0;
                    break;
                }
            } else {
                formatType = 0;
            }
        }
        p++;
    }

    ret = vsprintf(tmp, tmpUTF8, saveVaList);
    if (ret < 0)
        return FSFONT_ERR_FORMAT;

    ret = MmoFsCConvUTF8To16(destStr, (unsigned char *)tmp);
    return ret < 0 ? FSFONT_ERR_CONV : FSFONT_OK;
}
