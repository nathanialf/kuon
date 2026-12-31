#include "unknown.h"

void ChangeExtension(char *out, char *name, char *extension)
{
    strncpy(out, name, strrchr(name, '.') - name);
    strcat(out, extension);
}
