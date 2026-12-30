#include "unknown.h"

int FUN_00159c20(Unknown006a1450 *obj, unsigned short *motion)
{
    int request = *motion;
    Unknown006a1450Work *work;
    int slot;

    if (request == 390 || request == 393) {
        work = obj->work;
        if (work->state == 3 && !obj->model->kind) {
            slot = work->slot;
            if (!slot) {
                return 0;
            }
            *motion = request + slot;
        }
    } else if (request >= 710 && request < 715) {
        if (obj->model->kind == 1 || obj->model->kind == 2) {
            if (((Unknown006b2e10Work *)obj->work)->kind == 7) {
                return 0;
            }
        }
    }
    return 1;
}
