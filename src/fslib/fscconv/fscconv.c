/*
 * src/fslib/fscconv/fscconv.c
 *
 * UTF-16 and UTF-8 conversion, a prebuilt library (ee-gcc, no debug record).
 * The function names are the ELF's; the file, parameter and local names are
 * derived.
 */

#include "fscconv.h"

int FsCConvUTF16To8(char *dst, const unsigned short *src)
{
    unsigned char *p = (unsigned char *)dst;

    while (*src != 0) {
        if (*src & 0xf800) {
            *p++ = 0xe0 | (*src >> 12);
            *p++ = 0x80 | ((*src >> 6) & 0x3f);
            *p++ = 0x80 | (*src & 0x3f);
        } else if (*src & 0x780) {
            *p++ = 0xc0 | ((*src >> 6) & 0x1f);
            *p++ = 0x80 | (*src & 0x3f);
        } else {
            *p++ = *src;
        }
        src++;
    }
    *p = 0;
    return (char *)p - dst + 1;
}

int FsCConvUTF8To16(unsigned short *dst, const unsigned char *src)
{
    int table[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 4};
    unsigned short *p = dst;
    int n;

    while (*src != 0) {
        n = table[*src >> 4];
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
    return (p - dst + 1) * sizeof(unsigned short);
}
