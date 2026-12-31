#include "unknown.h"

void SetMyLumpOff(void)
{
    Unknown006a1450Work *work = D_006a1450[160].work;

    FUN_001bba90(work->voice, 1);
    work->voice = -1;
    FUN_001bba90(work->sound, 1);
    work->sound = -1;
}
