#include "unknown.h"

int GetMdlCtrlId(Unknown006a1450 *obj)
{
    if (obj->attached) {
        return obj->attached->node->id;
    }
    return -1;
}
