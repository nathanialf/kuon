/*
 * src/fslib/fscconv/fscconv.h
 *
 * What fscconv.c defines.  The file and parameter names are derived.
 */

#ifndef FSCCONV_H
#define FSCCONV_H

int FsCConvUTF16To8(char *dst, const unsigned short *src);
int FsCConvUTF8To16(unsigned short *dst, const unsigned char *src);

#endif /* FSCCONV_H */
