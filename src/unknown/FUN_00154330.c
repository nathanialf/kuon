#include "unknown.h"

void SetMyDamage(Unknown006a1450 *obj, Unknown006a1450Work *work, unsigned short motion)
{
    if (work->state == 7) {
        FECard_SetFade(1, 1);
    }
    work->state = 4;
    ChangeAnimParam(obj, motion, 0.0f);
    switch (motion) {
    case 70:
    case 100:
    case 120:
    case 143:
        work->dead = 1;
        break;
    }
}
