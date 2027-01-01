/* libkernl.a: the settings calls and ExecPS2 of a later kernel, for one that
   lacks them (the file's name is derived) */
#include <eekernel.h>
#include <libkernl_internal.h>

/* where the kernel code of osdsrc is linked and copied to */
#define OSDSRC_ADDR ((void *)0x80074000) /* derived name */

/* the word the kernel keeps of the console's settings; a kernel without
   later calls leaves the version field zero whatever is stored */
typedef struct { /* field names derived */
    unsigned int spdif : 1;
    unsigned int aspect : 2;
    unsigned int video : 1;
    unsigned int language0 : 1;
    unsigned int ps1 : 8;
    unsigned int version : 3;
    unsigned int language : 5;
    unsigned int timezone : 11;
} OsdConfig; /* derived name */

static int kCopy(unsigned int *dest, unsigned int *src, unsigned int size);

/* osdsrc[], the words of kpatch/osdsrc.c linked at OSDSRC_ADDR */
#include "osdsrc.h"

SyscallEntry SysExecPS2Entry[3] = {{90, kCopy}, {91, OSDSRC_ADDR}, {-15358, 0}};

/* sets the entry of a system call */
static void setup(int num, void *func)
{
    __asm__ __volatile__("li $3, 116\n\tsyscall");
}

/* system call 90, kCopy once InitExecPS2 has set it */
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

/* system call 91, the first function of osdsrc in the same way */
static void *GetEntryAddress(int num)
{
    __asm__ __volatile__("li $3, 91\n\tsyscall");
}

/* answers whether the kernel is one that cannot keep a version */
static int PatchIsNeeded(void)
{
    OsdConfig saved;
    OsdConfig config;

    GetOsdConfigParam(&saved);
    config = saved;
    config.version = 1;
    SetOsdConfigParam(&config);
    GetOsdConfigParam(&config);
    SetOsdConfigParam(&saved);
    return config.version == 0;
}

/* on such a kernel, copies the replacement code in and points its calls at
   it */
void InitExecPS2(void)
{
    unsigned int i;

    if (PatchIsNeeded()) {
        setup(SysExecPS2Entry[0].num, SysExecPS2Entry[0].func);
        Copy(OSDSRC_ADDR, osdsrc, sizeof(osdsrc));
        FlushCache(0);
        FlushCache(2);
        setup(SysExecPS2Entry[1].num, SysExecPS2Entry[1].func);
        for (i = 2; i < 3; i++) {
            setup(SysExecPS2Entry[i].num, GetEntryAddress(SysExecPS2Entry[i].num));
        }
    }
}
