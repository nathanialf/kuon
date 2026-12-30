/* libkernl.a: the functions the IOP's reset calls */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <string.h>

ResetEntry *g_pUserRebootBuf = 0;
int g_iUserRebootSize = 0;

ResetEntry g_SysRebootBuf[RESET_ENTRIES];

void sceSifInitRebootNotify(void)
{
    g_pUserRebootBuf = 0;
    g_iUserRebootSize = 0;
    memset(g_SysRebootBuf, 0, sizeof(g_SysRebootBuf));
}

/* gives the program's table; answers the one before */
ResetEntry *sceSifSetRebootNotifyBuffer(ResetEntry *table, int count)
{
    ResetEntry *old;
    int eie;

    eie = DIntr();
    old = g_pUserRebootBuf;
    g_pUserRebootBuf = table;
    g_iUserRebootSize = count;
    memset(table, 0, count * sizeof(ResetEntry));
    if (eie) {
        EIntr();
    }
    return old;
}
