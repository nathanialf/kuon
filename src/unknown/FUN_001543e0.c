#include "unknown.h"

void FUN_001543e0(Unknown006a1450 *obj, Unknown006a1450Work *work, unsigned short motion)
{
    unsigned short next = motion;

    switch (motion) {
    case 0:
    case 1:
        if (FUN_001517b0(obj)) {
            next = 1;
        } else {
            next = 0;
        }
        break;
    }
    work->state = 0;
    FUN_0012f3f0(obj, next, 0.0f);
}
