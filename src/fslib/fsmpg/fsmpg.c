/*
 * fsmpg.c: the movie library's entry points.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "fsmpg.h"

#include "sce/string.h"
#include "mpg.h"
#include "strFile.h"

#define OPEN_RETRY 10

static StrFile s_infile;

static int _cbFileRead(unsigned char *buff, int size)
{
    memset(buff, 0, size);
    return strFileRead(&s_infile, buff, size);
}

int fsmpg_MovieStart(char *filename, void *buff, int size, int (*isQuit)(void), int volume,
                     int mode, int dx, int dy, unsigned short isDigital)
{
    int retry = 0;
    int ret;

    if (!filename) {
        return 0;
    }
    strFileInit(&s_infile);
    while (!strFileOpen(&s_infile, filename)) {
        if (retry++ > OPEN_RETRY) {
            strFileClose(&s_infile);
            return 0;
        }
    }
    if (!mpg_InitPss(buff, size, mode, 0, volume, dx, dy, isDigital)) {
        strFileClose(&s_infile);
        return 0;
    }
    ret = mpg_PlayPss(s_infile.size, _cbFileRead, isQuit);
    strFileClose(&s_infile);
    return ret;
}

int fsmpg_Startup(void *buff, int size, int volume, int mode, int dx, int dy, int isDigital)
{
    return mpg_InitPss(buff, size, mode, 0, volume, dx, dy, isDigital) != 0;
}

void fsmpg_SetPriority(int prio)
{
    mpg_SetDefPrio(prio);
}

void fsmpg_RegisterCallBack(void (*func)(int frame))
{
    mpg_RegisterCallBack(func);
}

int fsmpg_GetRequiredBufferSize(int mode, int isDigital)
{
    return mpg_GetRequiredBufferSize(mode, isDigital);
}

void fsmpg_Quit(void)
{
    mpg_QuitPss();
}
