/*
 * FsFontReplace.c
 *
 * A formatted text in UTF-16: the format and its strings go through UTF-8.
 */
#include "FsFontReplace.h"
#include "FsFont.h"
#include "sce/stdio.h"
#include "stdarg.h"

/* fscconv.c */
int FsCConvUTF16To8(char *, unsigned short *);
int FsCConvUTF8To16(unsigned short *, char *);







































int FontReplaceUnicode(unsigned short *destStr, unsigned short *fmtStr, char *vaList)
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
    ret = FsCConvUTF16To8(pUTF8, fmtStr);
    if (ret < 0)
        return FSFONT_ERR_CONV;
    pUTF8 += ret;


    p = tmpUTF8;
    while (*p)
    {

        if (*p == '%')
        {
            isPercent = !isPercent;
            formatType = 0;
        }
        else { if (isPercent)
            {

                switch (*p) {
                case 'l':
                case 'L':
                    formatType = 2;
                    break;
                case 'h':
                    formatType = 1;
                    break;
                default:
                    switch (*p)
                    {
                    case 'c':
                    case 'C':
                        if (formatType & 2)
                            return FSFONT_ERR_WIDE;
                        *p = 's';


                        ppListPos = (char **)&va_arg(vaList, int);


                        ret = FsCConvUTF16To8(pUTF8, (unsigned short *)ppListPos);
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
                        ret = FsCConvUTF16To8(pUTF8, (unsigned short *)*ppListPos);
                        if (ret < 0)
                            return FSFONT_ERR_CONV;
                        *ppListPos = pUTF8;
                        pUTF8 += ret;
                        break;


                    case 'u':
                        /* every argument takes 8 bytes: this test leaves no code */ if (formatType & 2)
                            va_arg(vaList, unsigned long);
                        else
                            va_arg(vaList, unsigned int);
                        break;
                    case 'd':
                    case 'i':
                    case 'o':
                    case 'x':
                    case 'X':
                        va_arg(vaList, int);


                        break;
                    case 'e': case 'E':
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
            }
            else
            {
                formatType = 0; }
        }

        p++;
    }



    ret = vsprintf(tmp, tmpUTF8, saveVaList);
    if (ret < 0)
        return FSFONT_ERR_FORMAT;


    ret = FsCConvUTF8To16(destStr, tmp);

    return ret < 0 ? FSFONT_ERR_CONV : 0;


}
