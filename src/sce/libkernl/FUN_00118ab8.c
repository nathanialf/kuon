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
        table = D_002601c8;
        count = RESET_ENTRIES;
    } else {
        table = D_002263a8;
        count = D_002263ac;
    }
    if ((unsigned int)index >= count) {
        return -105;
    }
    table[index].func = 0;
    return 0;
}
