/*
 * MmoFsCConv.h (header name derived)
 *
 * The movie message library's text conversion.
 */
#ifndef MMOFSCCONV_H
#define MMOFSCCONV_H

int MmoFsCConvUTF16To8(char *dst, unsigned short *src);
int MmoFsCConvUTF8To16(unsigned short *dst, const unsigned char *src);

#endif
