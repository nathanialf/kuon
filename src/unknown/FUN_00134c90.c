#include "unknown.h"

int CheckRiddleDrawModel(Unknown006a1450 *obj)
{
    if (GetRiddleFreeState()) {
        return 0;
    }
    switch (obj->model->kind) {
    case 5:
    case 8:
        return 1;
    }
    return 0;
}
