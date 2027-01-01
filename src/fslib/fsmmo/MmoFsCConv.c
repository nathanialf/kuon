/*
 * MmoFsCConv.c: UTF-16 and UTF-8 conversion.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */

#include "MmoFsCConv.h"

static unsigned short getChar(const unsigned short *p) /* derived name */
{
    return *p;
}

int MmoFsCConvUTF16To8(char *dst, unsigned short *src)
{
    char *p = dst;
    unsigned short c;

    while (*src) {
        c = getChar(src);
        if (c & 0xf800) {
            *p++ = 0xe0 | ((c >> 12) & 0xf);
            *p++ = 0x80 | ((*src >> 6) & 0x3f);
            *p++ = 0x80 | (*src & 0x3f);
        } else if (c & 0x780) {
            *p++ = 0xc0 | ((c >> 6) & 0x1f);
            *p++ = 0x80 | (*src & 0x3f);
        } else {
            *p++ = c;
        }
        src++;
    }
    *p = 0;
    return p - dst + 1;
}

int MmoFsCConvUTF8To16(unsigned short *dst, const unsigned char *src)
{
    int table[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 4};
    unsigned short *p = dst;
    int n;

    while (*src) {
        n = table[(*src >> 4) & 0xf];
        switch (n) {
        case 0:
            *p = *src++;
            break;
        case 2:
            *p = (*src++ & 0x1f) << 6;
            *p += *src++ & 0x3f;
            break;
        case 3:
            *p = (*src++ & 0xf) << 12;
            *p += (*src++ & 0x3f) << 6;
            *p += *src++ & 0x3f;
            break;
        default:
            if (n == 1 || n >= 7) {
                return -2;
            }
            return -3;
        }
        p++;
    }
    *p = 0;
    return (p - dst + 1) * (int)sizeof(unsigned short);
}
