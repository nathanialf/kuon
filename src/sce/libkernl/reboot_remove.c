/* libkernl.a */
#include <libkernl_internal.h>

/* takes a function out of a table: the library's when bit 31 of the index is
   set, else the program's */
int sceSifRemoveRebootNotifyHandler(int index)
{
    ResetEntry *table;
    unsigned int count;

    if (index < 0) {
        index &= 0x7FFFFFFF;
        table = g_SysRebootBuf;
        count = RESET_ENTRIES;
    } else {
        table = g_pUserRebootBuf;
        count = g_iUserRebootSize;
    }
    if ((unsigned int)index >= count) {
        return -105;
    }
    table[index].func = 0;
    return 0;
}
