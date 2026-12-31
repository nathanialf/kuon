/* libkernl.a: the functions the IOP's reset calls */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <string.h>

ResetEntry *D_002263a8 = 0;
int D_002263ac = 0;

ResetEntry D_002601c8[RESET_ENTRIES];

void sceSifInitRebootNotify(void)
{
    D_002263a8 = 0;
    D_002263ac = 0;
    memset(D_002601c8, 0, sizeof(D_002601c8));
}

/* gives the program's table; answers the one before */
ResetEntry *sceSifSetRebootNotifyBuffer(ResetEntry *table, int count)
{
    ResetEntry *old;
    int eie;

    eie = DIntr();
    old = D_002263a8;
    D_002263a8 = table;
    D_002263ac = count;
    memset(table, 0, count * sizeof(ResetEntry));
    if (eie) {
        EIntr();
    }
    return old;
}
