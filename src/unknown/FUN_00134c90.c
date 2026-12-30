#include "unknown.h"

int FUN_00134c90(Unknown006a1450 *obj)
{
    if (FUN_001a49c0()) {
        return 0;
    }
    switch (obj->model->kind) {
    case 5:
    case 8:
        return 1;
    }
    return 0;
}
