#include "unknown.h"

int CheckDrawMyWrist(Unknown006a1450 *obj, int command)
{
    Unknown006a1450Work *work = obj->work;

    if (D_003a6410.mode == 4) {
        return 1;
    }
    if (!work) {
        return 1;
    }
    if (obj->model->kind) {
        return 1;
    }
    if (work->hidden) {
        return 1;
    }
    switch (D_003a6410.chapter) {
    case 0:
        if (command == 26 || (command >= 30 && command <= 33)) {
            return 0;
        }
        break;
    case 1:
        if (command >= 16 && command <= 20) {
            return 0;
        }
        break;
    }
    return 1;
}
