#include "unknown.h"

void FUN_0013c530(Unknown006a1450 *obj)
{
    switch (obj->fadeState) {
    case 0:
        break;
    case 1:
        obj->alpha += obj->fadeSpeed;
        if (obj->alpha >= 1.0f) {
            obj->alpha = 1.0f;
            obj->fadeState = 0;
        }
        break;
    case 2:
        obj->alpha -= obj->fadeSpeed;
        if (obj->alpha <= 0.0f) {
            obj->alpha = 0.0f;
            obj->fadeState = 0;
        }
        break;
    }
}
