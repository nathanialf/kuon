#include "unknown.h"

int CheckMyControlOff(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    if (work->dead) {
        return 0;
    }
    switch (work->state) {
    case 4:
    case 5:
        return 0;
    }
    return 1;
}
