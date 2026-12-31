#include "unknown.h"

void ReadMdlBndFile(char *name, int index, void *buffer)
{
    Unknown00625c50 *model = &D_00625c50[index];

    if (!buffer) {
        ReadBinderFile(name, &model->file, index, 0);
    } else {
        model->file = buffer;
        ReadBinderFile(name, &model->file, index, 128);
    }
}
