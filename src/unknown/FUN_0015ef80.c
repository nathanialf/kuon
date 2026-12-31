#include "unknown.h"

int CheckEneFlick(Unknown006a1450 *obj)
{
    if (obj->model->kind != 1) {
        return 0;
    }
    switch (obj->motion) {
    case 45:
    case 46:
    case 47:
    case 48:
        return 1;
    }
    return 0;
}
