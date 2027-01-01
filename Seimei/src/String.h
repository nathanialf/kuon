/*
 * String.h
 *
 * Strings and file names. The image does not name its headers: this one's name is derived from the
 * source's.
 */
#ifndef SEIMEI_STRING_H
#define SEIMEI_STRING_H

char *SearchFileName(char *lpStrTop);
void ChangeExtension(void *lpBuf, char *lpStrTop, char *lpExt);
void StringCorrectPath4Disc(char *lpStrTop, int mode);

#endif /* SEIMEI_STRING_H */
