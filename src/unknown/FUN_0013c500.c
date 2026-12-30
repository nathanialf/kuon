#include "unknown.h"

int FUN_0013c500(Unknown006a1450 *obj)
{
    if (obj->kind) {
        return obj->model->header->node->group;
    }
    return -1;
}
