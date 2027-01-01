/*
 * sce/string.h
 *
 * The library's declarations, under the public name of the header for them
 * (string.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBC_STRING_H
#define SCE_LIBC_STRING_H

void *memcpy(void *dst, const void *src, unsigned int n);
void *memmove(void *dst, const void *src, unsigned int n);
void *memset(void *dst, int c, unsigned int n);
int memcmp(const void *s1, const void *s2, unsigned int n);
char *strcat(char *dst, const char *src);
int strcmp(const char *a, const char *b);
char *strcpy(char *dst, const char *src);
unsigned int strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned int n);
char *strncpy(char *d, const char *s, unsigned int n);
char *strstr(const char *searchee, const char *lookfor);
char *strrchr(const char *s, int i);
void *memchr(const void *s, int c, int n);
char *strtok(char *s, const char *delim);
char *strtok_r(char *s, const char *delim, char **last);

char *strchr(const char *s1, int i);
char *index(const char *s, int c);

#endif /* SCE_LIBC_STRING_H */
