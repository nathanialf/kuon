#include "unknown.h"

void FUN_001513b0(void)
{
    Unknown006a1450Work *work = D_006a1450[160].work;

    FUN_001bba90(work->voice, 1);
    work->voice = -1;
    FUN_001bba90(work->sound, 1);
    work->sound = -1;
}
