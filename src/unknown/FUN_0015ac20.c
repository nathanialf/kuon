#include "unknown.h"

void DssInit(void)
{
    Unknown008fa750 *entry;

    for (entry = D_008fa750; entry != &D_008fa750[150]; entry++) {
        Unknown008fa750_Clear(entry);
    }
}
