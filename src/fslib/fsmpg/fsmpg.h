/*
 * src/fslib/fsmpg/fsmpg.h
 *
 * The movie library's entry points.  The file, type and parameter names are
 * derived.
 */

#ifndef FSMPG_H
#define FSMPG_H

int fsmpg_MovieStart(char *filename, void *buff, int size, int (*isQuit)(void), int volume,
                     int mode, int dx, int dy, unsigned short isDigital);
int fsmpg_Startup(void *buff, int size, int volume, int mode, int dx, int dy, int isDigital);
void fsmpg_SetPriority(int prio);
void fsmpg_RegisterCallBack(void (*func)(int frame));
int fsmpg_GetRequiredBufferSize(int mode, int isDigital);
void fsmpg_Quit(void);

#endif /* FSMPG_H */
