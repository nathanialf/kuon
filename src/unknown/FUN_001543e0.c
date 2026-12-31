#include "unknown.h"

void SetMyStay(Unknown006a1450 *obj, Unknown006a1450Work *work, unsigned short motion)
{
    unsigned short next = motion;

    switch (motion) {
    case 0:
    case 1:
        if (CheckMyTired(obj)) {
            next = 1;
        } else {
            next = 0;
        }
        break;
    }
    work->state = 0;
    ChangeAnimParam(obj, next, 0.0f);
}
