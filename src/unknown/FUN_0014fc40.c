#include "unknown.h"

void FUN_0014fc40(char *out, char *name, char *extension)
{
    strncpy(out, name, strrchr(name, '.') - name);
    strcat(out, extension);
}
