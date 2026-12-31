#include "unknown.h"

int CheckPadEnable(unsigned char index)
{
    if (D_00257ec8[index] != 2 && D_00257ec8[index] != 6) {
        return 0;
    }
    if (D_00257ec0[index]) {
        return 0;
    }
    return 1;
}
