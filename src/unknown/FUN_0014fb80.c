#include "unknown.h"

void FUN_0014fb80(char *path, int upper)
{
    char *p = path;
    int device = 0;
    int c;

    if (strncmp(path, "cdrom0:", 6)) {
        device = 1;
    }
    while ((c = *p) != '\0') {
        if (c == ':') {
            device = 1;
        }
        if (device && upper) {
            *p = toupper((char)c);
        }
        if (*p == '/') {
            *p = '\\';
        }
        p++;
    }
}
