/*
 * fsmmo.h (header name derived)
 *
 * The movie message library: the text and pictures drawn over a movie, from one file.
 */
#ifndef FSMMO_H
#define FSMMO_H

int fsmmo_GetMemorySize(void *lpFile);
int fsmmo_Initialize(void *lpFile, void *lpWork);
void fsmmo_SetBlurNum(unsigned int num);
int fsmmo_Exec(void);

#endif
