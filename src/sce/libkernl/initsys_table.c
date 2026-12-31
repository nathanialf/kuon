/* libkernl.a: the kernel's table of system calls */
#include <libkernl_internal.h>

/* the part of the kernel's memory that is searched */
#define KERNEL_START ((unsigned int *)0x80000000)
#define KERNEL_END ((unsigned int *)0x80080000)

static unsigned int *_SyscallEntry = 0;

static SyscallEntry SysEntry[2] = {{131, kFindAddress}, {90, initsys_kCopy}};

/* answers the entry of a system call */
unsigned int GetSystemCallEntry(int num)
{
    unsigned int entry;

    initsys_Copy(&entry, &_SyscallEntry[num], 4);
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

    initsys_setup(SysEntry[0].num, SysEntry[0].func);
    initsys_setup(SysEntry[1].num, SysEntry[1].func);
    find = FindAddress(KERNEL_START, KERNEL_END, kFindAddress);
    copy = FindAddress(KERNEL_START, KERNEL_END, initsys_kCopy);
    table0 = find - 131;
    table1 = copy - 90;
    while (table0 != table1) {
        if (table0 < table1) {
            find = FindAddress(find + 1, KERNEL_END, kFindAddress);
            table0 = find - 131;
        } else {
            copy = FindAddress(copy + 1, KERNEL_END, initsys_kCopy);
            table1 = copy - 90;
        }
    }
    _SyscallEntry = table0;
}
