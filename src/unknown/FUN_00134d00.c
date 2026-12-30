#include "unknown.h"

int FUN_00134d00(Unknown006a1450 *obj)
{
    if (FUN_00179800()) {
        return 0;
    }
    switch (obj->model->kind) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 10:
        return 1;
    }
    return 0;
}
