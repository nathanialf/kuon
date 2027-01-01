/* libkernl.a(initsys.o): the library's start-up, called by crt0 */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <libkernl_timer.h>

/* the part of the kernel's memory that is searched */
#define KERNEL_START ((unsigned int *)0x80000000) /* derived name */
#define KERNEL_END ((unsigned int *)0x80080000)   /* derived name */

static int kCopy(unsigned int *dest, unsigned int *src, unsigned int size);
static unsigned int *kFindAddress(unsigned int *start, unsigned int *end, unsigned int value);
static void setup(int num, void *func);

/* the kernel's table of system calls */
static unsigned int *_SyscallEntry = 0;

static SyscallEntry SysEntry[2] = {{131, kFindAddress}, {90, kCopy}};

int __sce_sema_id = 0; /* the allocator's lock waits on it (libc, mlock.o) */
int __sce_eh_sema_id = 0;

/* creates two semaphores, each free */
static void supplement_crt0(void)
{
    struct SemaParam param0;
    struct SemaParam param1;

    param0.maxCount = 1;
    param0.initCount = 1;
    param1.maxCount = 1;
    param1.initCount = 1;
    __sce_sema_id = CreateSema(&param0);
    __sce_eh_sema_id = CreateSema(&param1);
}

int __sceKernlGetEhSemaId(void)
{
    return __sce_eh_sema_id;
}

/* system call 90, kCopy once InitSystemCallTableAddress has set it */
static int Copy(void *dest, void *src, unsigned int size)
{
    __asm__ __volatile__("li $3, 90\n\tsyscall");
}

/* copies whole words */
static int kCopy(unsigned int *dest, unsigned int *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size / 4; i++) {
        *dest++ = *src++;
    }
    return 0;
}

/* finds a word; answers its address, or 0 */
static unsigned int *kFindAddress(unsigned int *start, unsigned int *end, unsigned int value)
{
    while (*start != value && start < end) {
        start++;
    }
    return start < end ? start : 0;
}

/* system call 131, kFindAddress in the same way */
static unsigned int *FindAddress(unsigned int *start, unsigned int *end, void *value)
{
    __asm__ __volatile__("li $3, 131\n\tsyscall");
}

/* answers the entry of a system call */
unsigned int GetSystemCallEntry(int num)
{
    unsigned int entry;

    Copy(&entry, &_SyscallEntry[num], 4);
    return entry;
}

/* finds the table: where the two entries just set, 131 and 90, lie as far
   apart as their numbers */
static void InitSystemCallTableAddress(void)
{
    unsigned int *find;
    unsigned int *copy;
    unsigned int *table0;
    unsigned int *table1;

    setup(SysEntry[0].num, SysEntry[0].func);
    setup(SysEntry[1].num, SysEntry[1].func);
    find = FindAddress(KERNEL_START, KERNEL_END, kFindAddress);
    copy = FindAddress(KERNEL_START, KERNEL_END, kCopy);
    table0 = find - 131;
    table1 = copy - 90;
    while (table0 != table1) {
        if (table0 < table1) {
            find = FindAddress(find + 1, KERNEL_END, kFindAddress);
            table0 = find - 131;
        } else {
            copy = FindAddress(copy + 1, KERNEL_END, kCopy);
            table1 = copy - 90;
        }
    }
    _SyscallEntry = table0;
}

/* sets the entry of a system call */
static void setup(int num, void *func)
{
    __asm__ __volatile__("li $3, 116\n\tsyscall");
}

void _InitSys(void)
{
    supplement_crt0();
    InitSystemCallTableAddress();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}
