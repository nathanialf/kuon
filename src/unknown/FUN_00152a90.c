#include "unknown.h"

Unknown008fa560 *GetMyEquip(Unknown006a1450 *obj, int index)
{
    return &D_008fa560[obj - &D_006a1450[160]][index];
}
