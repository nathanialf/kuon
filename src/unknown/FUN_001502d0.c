#include "unknown.h"

int CheckMyHeadUpdate(Unknown006a1450 *obj)
{
    switch (obj->work->state) {
    case 6:
    case 7:
        return 0;
    }
    return 1;
}
