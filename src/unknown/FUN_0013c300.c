#include "unknown.h"

void SetModelWorldMatrix(Unknown006a1450 *obj, float (*matrix)[4])
{
    obj->hasMatrix = 1;
    sceVu0CopyMatrix(obj->matrix, matrix);
}
