/* libkernl.a: the kernel's alarm calls, replaced (the file's name is
   derived) */
#include <eekernel.h>
#include <eeregs.h>
#include <libkernl_internal.h>

/* T3_MODE's compare interrupt enable */
#define T_MODE_CMPE 0x100 /* derived name */

/* where the kernel code of srcfile and the user code of eenull are linked and
   copied to */
#define SRCFILE_ADDR ((void *)0x80076000) /* derived name */
#define EENULL_ADDR ((void *)0x00082000)  /* derived name */

static int kCopy(unsigned int *dest, unsigned int *src, unsigned int size);

/* srcfile[], the words of kpatch/srcfile.c and usercall.s, and eenull[], those
   of kpatch/eenull.s, linked there */
#include "srcfile.h"
#include "eenull.h"

static SyscallEntry SysEntry[8] = {{90, kCopy}, {91, SRCFILE_ADDR}, {252, 0}, {254, 0},
                                   {253, 0},    {255, 0},           {300, 0}, {8, 0}};

/* sets the entry of a system call */
static void setup(int num, void *func)
{
    __asm__ __volatile__("li $3, 116\n\tsyscall");
}

/* system call 90, kCopy once InitAlarm has set it */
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

/* system call 91, the first function of srcfile in the same way */
static void *GetEntryAddress(int num)
{
    __asm__ __volatile__("li $3, 91\n\tsyscall");
}

/* copies replacement code for the kernel's alarm calls in and points the
   calls at it, unless an alarm is running */
void InitAlarm(void)
{
    unsigned int i;

    if (*T3_MODE & T_MODE_CMPE) {
        return;
    }
    setup(SysEntry[0].num, SysEntry[0].func);
    Copy(SRCFILE_ADDR, srcfile, sizeof(srcfile));
    Copy(EENULL_ADDR, eenull, sizeof(eenull));
    FlushCache(0);
    FlushCache(2);
    setup(SysEntry[1].num, SysEntry[1].func);
    for (i = 2; i < 8; i++) {
        setup(SysEntry[i].num, GetEntryAddress(SysEntry[i].num));
    }
}
