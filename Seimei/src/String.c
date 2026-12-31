#include "String.h"
#include "sce/string.h"

/* newlib's function, not the macro of its ctype.h. */
int toupper(int c);

/* The offset of a character in a string, -1 when it is not there. */
static int SearchChar(char *lpStr, char c) /* derived name */
{
    char *lpPos = lpStr;

    while (*lpPos != c && *lpPos) {
        lpPos++;
    }
    if (*lpPos == c) {
        return lpPos - lpStr;
    }
    return -1;
}

char *SearchFileName(char *lpStrTop)
{
    char *lpStr = lpStrTop;
    int strAdd;























































    while (strAdd = SearchChar(lpStr, '\\') != -1) { lpStr += strAdd; }

    return lpStr;
}





























void ChangeExtension(void *lpBuf, char *lpStrTop, char *lpExt)
{
    char *lpDot = strrchr(lpStrTop, '.');

    strncpy(lpBuf, lpStrTop, lpDot - lpStrTop);
    strcat(lpBuf, lpExt);
}







void StringCorrectPath4Disc(char *lpStrTop, int mode)
{
    char *lpStr = lpStrTop;
    int colonFlag = 0;

    if (strncmp(lpStrTop, "cdrom0:", 6))
        colonFlag = 1;
    while (*lpStr != 0) {
        if (*lpStr == ':') colonFlag = 1;
        if (colonFlag && mode) *lpStr = toupper(*lpStr);
        if (*lpStr == '/') {
            *lpStr = '\\';
        }
        lpStr++;
    }
}
