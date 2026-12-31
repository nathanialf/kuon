#include "unknown.h"

int GetClothDataId(Unknown006a1450 *obj)
{
    if (obj->kind) {
        return obj->model->header->node->group;
    }
    return -1;
}
