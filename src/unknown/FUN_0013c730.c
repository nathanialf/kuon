#include "unknown.h"

/* derived name */
static inline int Unknown006a1450_Group(Unknown006a1450 *obj)
{
    if (obj->kind) {
        return obj->model->header->node->group;
    }
    return -1;
}

void FUN_0013c730(Unknown006a1450 *obj)
{
    if (obj->kind) {
        FUN_0014af80(obj->world);
        obj->world = NULL;
        if (obj->pad20) {
            FUN_0014af80(obj->pad20);
            obj->pad20 = NULL;
        }
        if (obj->local) {
            FUN_0014af80(obj->local);
            obj->local = NULL;
        }
        if (obj->pad396) {
            FUN_0014af80(obj->pad396);
            obj->pad396 = NULL;
        }
        FUN_0014af80(obj->animation);
        obj->animation = NULL;
        if (obj->model->pad72) {
            FUN_0015abd0(obj);
        }
        if (Unknown006a1450_Group(obj) > 0) {
            FUN_001696f0(obj);
        }
        obj->kind = 0;
    }
}
