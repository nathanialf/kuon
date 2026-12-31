#include "unknown.h"

int CheckDramaDrawModel(Unknown006a1450 *obj)
{
    if (GetDramaFreeFlag()) {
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
