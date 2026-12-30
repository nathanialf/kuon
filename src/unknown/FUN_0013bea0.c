#include "unknown.h"

int FUN_0013bea0(Unknown006a1450 *obj)
{
    if (obj->attached) {
        return obj->attached->node->id;
    }
    return -1;
}
