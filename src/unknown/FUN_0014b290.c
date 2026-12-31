#include "unknown.h"

int SetSaveDrama(void)
{
    if (D_003a6410.chapter != 0 || D_003a6410.room != 51) {
        return 0;
    }
    if (CheckEventFlag(1151)) {
        return 0;
    }
    SetEventFlag(1151);
    D_007931c0.state = 3;
    return 1;
}
