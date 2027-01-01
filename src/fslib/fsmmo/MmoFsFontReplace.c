/*
 * MmoFsFontReplace.c: formatted text in UTF-16.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */

#include "MmoFsFontReplace.h"
#include "MmoFsCConv.h"
#include "MmoFsFont.h"
#include "sce/stdio.h"

/* beside MmoFsFont.h's codes: a wide conversion in the format, and text that does not convert */
#define FSFONT_ERR_WIDE -10
#define FSFONT_ERR_CONV -11

#define TYPE_SHORT 1
#define TYPE_LONG 2

int MmoFontReplaceUnicode(unsigned short *destStr, unsigned short *fmtStr, va_list vaList)
{
    char workStr[768];
    char outStr[768];
    char *p;
    char *pWork = workStr;
    va_list args = vaList;
    int isFormat = 0;
    int type = 0;
    char *pArg;
    char c;
    int size;

    size = MmoFsCConvUTF16To8(pWork, fmtStr);
    if (size < 0)
        return FSFONT_ERR_CONV;
    pWork += size;

    p = workStr;
    while (*p) {
        c = *p;
        if (c == '%') {
            type = 0;
            isFormat = !isFormat;
        } else if (isFormat) {
            switch (c) {
            case 'l':
            case 'L':
                type = TYPE_LONG;
                break;
            case 'h':
                type = TYPE_SHORT;
                break;
            default:
                switch (c) {
                case 'c':
                case 'C':
                    if (type & TYPE_LONG)
                        return FSFONT_ERR_WIDE;
                    *p = 's';
                    pArg = (char *)&va_arg(vaList, unsigned int);
                    size = MmoFsCConvUTF16To8(pWork, (unsigned short *)pArg);
                    if (size < 0)
                        return FSFONT_ERR_CONV;
                    *(char **)pArg = pWork;
                    pWork += size;
                    break;
                case 's':
                case 'S':
                    if (type & TYPE_LONG)
                        return FSFONT_ERR_WIDE;
                    pArg = (char *)&va_arg(vaList, unsigned int);
                    size = MmoFsCConvUTF16To8(pWork, *(unsigned short **)pArg);
                    if (size < 0)
                        return FSFONT_ERR_CONV;
                    *(char **)pArg = pWork;
                    pWork += size;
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
                    type = 0;
                    p++;
                    continue;
                }
                type = 0;
                isFormat = 0;
                break;
            }
        } else {
            type = 0;
        }
        p++;
    }

    if (vsprintf(outStr, workStr, args) < 0)
        return FSFONT_ERR_FORMAT;
    if (MmoFsCConvUTF8To16(destStr, (unsigned char *)outStr) < 0)
        return FSFONT_ERR_CONV;
    return FSFONT_OK;
}
