/*
 * sce/libc/string.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (string.h).  Each one is
 * the signature of the member that defines the symbol in sce/.  Nothing here
 * is copied from an SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SCE_LIBC_STRING_H
#define SCE_LIBC_STRING_H

void *memcpy(void *dst, const void *src, unsigned int n);   /* newlib's prototype */
void *memset(void *dst, int c, unsigned int n);             /* newlib's prototype */
int memcmp(const void *s1, const void *s2, unsigned int n); /* newlib's prototype */
char *strcpy(char *dst, const char *src);
unsigned int strlen(const char *s);
char *strncpy(char *d, const char *s, unsigned int n);

#endif /* SCE_LIBC_STRING_H */
