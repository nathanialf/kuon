#include "unknown.h"

int CheckMyBlastAnimEnable(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;

    if (obj->life <= 0) {
        return 0;
    }
    switch (work->state) {
    case 5:
    case 6:
    case 9:
    case 10:
    case 12:
        return 0;
    }
    if (obj->motion == 89) {
        return 0;
    }
    return 1;
}
