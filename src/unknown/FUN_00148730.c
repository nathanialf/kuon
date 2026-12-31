#include "unknown.h"

int fssdsynthGetSeState(int voice)
{
    if (voice < 0 || voice >= 64) {
        return 0;
    }
    return D_00257f38[(unsigned int)voice / 8] & (1 << (voice % 8));
}
