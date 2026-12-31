#include "unknown.h"

/* derived name */
static inline int Unknown006a1450_Group(Unknown006a1450 *obj)
{
    if (obj->kind) {
        return obj->model->header->node->group;
    }
    return -1;
}

void FreeMdlMng(Unknown006a1450 *obj)
{
    if (obj->kind) {
        MemFree(obj->world);
        obj->world = NULL;
        if (obj->pad20) {
            MemFree(obj->pad20);
            obj->pad20 = NULL;
        }
        if (obj->local) {
            MemFree(obj->local);
            obj->local = NULL;
        }
        if (obj->pad396) {
            MemFree(obj->pad396);
            obj->pad396 = NULL;
        }
        MemFree(obj->animation);
        obj->animation = NULL;
        if (obj->model->pad72) {
            FreeDss(obj);
        }
        if (Unknown006a1450_Group(obj) > 0) {
            CsMngFreeRtaData(obj);
        }
        obj->kind = 0;
    }
}
