/* libkernl.a: the kernel's table of system calls */
#include <libkernl_internal.h>

/* the part of the kernel's memory that is searched */
#define KERNEL_START ((unsigned int *)0x80000000)
#define KERNEL_END ((unsigned int *)0x80080000)

static unsigned int *syscallTable = 0; /* derived name */

static SyscallEntry syscallEntries[2] = {{131, kFindAddress},
                                         {90, FUN_00116a78}}; /* derived name */

/* answers the entry of a system call */
unsigned int GetSystemCallEntry(int num)
{
    unsigned int entry;

    FUN_00116a68(&entry, &syscallTable[num], 4);
    return entry;
}

/* finds the table: where the two entries just set, 131 and 90, lie as far
   apart as their numbers */
void InitSystemCallTableAddress(void)
{
    unsigned int *find;
    unsigned int *copy;
    unsigned int *table0;
    unsigned int *table1;

    FUN_00116c38(syscallEntries[0].num, syscallEntries[0].func);
    FUN_00116c38(syscallEntries[1].num, syscallEntries[1].func);
    find = FindAddress(KERNEL_START, KERNEL_END, kFindAddress);
    copy = FindAddress(KERNEL_START, KERNEL_END, FUN_00116a78);
    table0 = find - 131;
    table1 = copy - 90;
    while (table0 != table1) {
        if (table0 < table1) {
            find = FindAddress(find + 1, KERNEL_END, kFindAddress);
            table0 = find - 131;
        } else {
            copy = FindAddress(copy + 1, KERNEL_END, FUN_00116a78);
            table1 = copy - 90;
        }
    }
    syscallTable = table0;
}
