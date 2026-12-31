#include "unknown.h"

int CheckMyPauseDisable(void)
{
    switch (D_006a1450[160].work->state) {
    case 6:
        return 1;
    }
    return 0;
}
