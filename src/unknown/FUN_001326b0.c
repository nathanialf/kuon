#include "unknown.h"

void SetCamAmbient(Unknown00262070Node *node)
{
    Vector4 *spawn = node->spawn;

    if (spawn->x == 0.0f && spawn->y == 0.0f && spawn->z == 0.0f) {
        GetMapAmbient(spawn);
        FUN_00135340(spawn);
    } else {
        FUN_00135340(spawn);
    }
}
