#include "unknown.h"

int CheckMyMenuOpenDisable(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;

    if (obj->life <= 0) {
        return 1;
    }
    if (D_006a1450[160].work->pad393) {
        return 1;
    }
    switch (work->state) {
    case 6:
    case 10:
        return 1;
    }
    return 0;
}
