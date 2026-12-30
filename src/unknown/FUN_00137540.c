#include "unknown.h"

void FUN_00137540(Unknown006a1450 *obj)
{
    unsigned char fog = D_00257b00->fog;

    if (fog && obj->model->shadow) {
        FUN_0015b890(obj, fog);
    } else {
        FUN_00136f00(obj);
    }
}
