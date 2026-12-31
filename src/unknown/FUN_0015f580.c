#include "unknown.h"

void SetEneDrawByMap(Unknown006a1450 *obj, Unknown006b2e10Work *work)
{
    Unknown006a1450 *other = obj->pad312;

    if (!other) {
        obj->pad3 = 0;
        return;
    }
    if (work->pad586) {
        obj->pad3 = 0;
        return;
    }
    switch (other->model->kind) {
    case 3:
        if (CheckDrawMapByCamParam(other - D_006a1450)) {
            obj->pad3 = 0;
        } else {
            obj->pad3 = 1;
        }
        break;
    case 4:
        obj->pad3 = other->pad3;
        break;
    default:
        obj->pad3 = 0;
        break;
    }
}
