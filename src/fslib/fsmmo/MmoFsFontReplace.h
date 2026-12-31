/*
 * MmoFsFontReplace.h (header name derived)
 *
 * The font library's formatted text in UTF-16.
 */
#ifndef MMOFSFONTREPLACE_H
#define MMOFSFONTREPLACE_H

#include "stdarg.h"

int MmoFontReplaceUnicode(unsigned short *destStr, unsigned short *fmtStr, va_list vaList);

#endif
