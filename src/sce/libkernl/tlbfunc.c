/* libkernl.a(tlbfunc.o): the TLB: its handlers, the calls the kernel lacks
   and the map of the console's memory */
#include <eekernel.h>
#include <libkernl_internal.h>

/* where the kernel code of tlbsrc is linked and copied to; its first function
   answers the addresses of the others */
#define TLBSRC_ADDR ((void *)0x80075000) /* derived name */

#define TLB_ENTRIES 48 /* derived name */
#define TLB_USER 13    /* derived name: the entries below are the kernel's */

/* one entry of the TLB, as the COP0 registers hold it */
typedef struct { /* field names derived */
    unsigned int mask;
    unsigned int hi;
    unsigned int lo0;
    unsigned int lo1;
} TLBEntry; /* derived name */

/* the map InitTLB32MB sets */
typedef struct { /* field names derived */
    int kernel_num;
    int default_num;
    int extend_num;
    int wired;
    TLBEntry *kernel;
    TLBEntry *dflt;
    TLBEntry *extend;
} TLBMap; /* derived name */

static int kCopy(unsigned int *dest, unsigned int *src, unsigned int size);
static int InitTLB32MB(void);

/* tlbsrc[], the words of kpatch/tlbsrc.c linked at TLBSRC_ADDR */
#include "tlbsrc.h"

/* the TLB miss handler, which _kTLBException calls, and the handler
   of each other cause, which _kDebugException calls */
void *_kTLBRefillHandler = 0;
void *_kDebugHandler[16] = {0};

char **_kExecArg = 0;

static SyscallEntry SysEntry[8] = {
    {90, kCopy}, {91, TLBSRC_ADDR}, {84, _kExitTLBHandler}, {85, 0}, {86, 0}, {87, 0}, {88, 0},
    {89, 0}};

/* the scratchpad, the hardware's registers and the kernel's own memory */
static TLBEntry kernelTLB[13] = {{0x00000000, 0x70000000, 0x80000007, 0x00000007},
                                 {0x00006000, 0xFFFF8000, 0x00001E1F, 0x00001F1F},
                                 {0x00000000, 0x10000000, 0x00400017, 0x00400053},
                                 {0x00000000, 0x10002000, 0x00400097, 0x004000D7},
                                 {0x00000000, 0x10004000, 0x00400117, 0x00400157},
                                 {0x00000000, 0x10006000, 0x00400197, 0x004001D7},
                                 {0x00000000, 0x10008000, 0x00400217, 0x00400257},
                                 {0x00000000, 0x1000A000, 0x00400297, 0x004002D7},
                                 {0x00000000, 0x1000C000, 0x00400313, 0x00400357},
                                 {0x00000000, 0x1000E000, 0x00400397, 0x004003D7},
                                 {0x0001E000, 0x11000000, 0x00440017, 0x00440415},
                                 {0x0001E000, 0x12000000, 0x00480017, 0x00480415},
                                 {0x01FFE000, 0x1E000000, 0x00780017, 0x007C0017}};

/* 32 megabytes from 0x00080000, cached, and again from 0x20080000, not */
static TLBEntry defaultTLB[18] = {{0x0007E000, 0x00080000, 0x0000201F, 0x0000301F},
                                  {0x0007E000, 0x00100000, 0x0000401F, 0x0000501F},
                                  {0x0007E000, 0x00180000, 0x0000601F, 0x0000701F},
                                  {0x001FE000, 0x00200000, 0x0000801F, 0x0000C01F},
                                  {0x001FE000, 0x00400000, 0x0001001F, 0x0001401F},
                                  {0x001FE000, 0x00600000, 0x0001801F, 0x0001C01F},
                                  {0x007FE000, 0x00800000, 0x0002001F, 0x0003001F},
                                  {0x007FE000, 0x01000000, 0x0004001F, 0x0005001F},
                                  {0x007FE000, 0x01800000, 0x0006001F, 0x0007001F},
                                  {0x0007E000, 0x20080000, 0x00002017, 0x00003017},
                                  {0x0007E000, 0x20100000, 0x00004017, 0x00005017},
                                  {0x0007E000, 0x20180000, 0x00006017, 0x00007017},
                                  {0x001FE000, 0x20200000, 0x00008017, 0x0000C017},
                                  {0x001FE000, 0x20400000, 0x00010017, 0x00014017},
                                  {0x001FE000, 0x20600000, 0x00018017, 0x0001C017},
                                  {0x007FE000, 0x20800000, 0x00020017, 0x00030017},
                                  {0x007FE000, 0x21000000, 0x00040017, 0x00050017},
                                  {0x007FE000, 0x21800000, 0x00060017, 0x00070017}};

/* the same memory from 0x30100000, uncached and accelerated */
static TLBEntry extendTLB[8] = {{0x0007E000, 0x30100000, 0x0000403F, 0x0000503F},
                                {0x0007E000, 0x30180000, 0x0000603F, 0x0000703F},
                                {0x001FE000, 0x30200000, 0x0000803F, 0x0000C03F},
                                {0x001FE000, 0x30400000, 0x0001003F, 0x0001403F},
                                {0x001FE000, 0x30600000, 0x0001803F, 0x0001C03F},
                                {0x007FE000, 0x30800000, 0x0002003F, 0x0003003F},
                                {0x007FE000, 0x31000000, 0x0004003F, 0x0005003F},
                                {0x007FE000, 0x31800000, 0x0006003F, 0x0007003F}};

TLBMap TLBInfo = {13, 18, 8, 0, kernelTLB, defaultTLB, extendTLB};

void *SetTLBHandler(void *handler)
{
    _kTLBRefillHandler = handler;
    SetVTLBRefillHandler(1, _kTLBException);
    SetVTLBRefillHandler(2, _kTLBException);
    SetVTLBRefillHandler(3, _kTLBException);
    return handler;
}

/* sets the handler of a cause; answers the one before */
unsigned int SetDebugHandler(int cause, void *handler)
{
    unsigned int old;

    if ((unsigned int)(cause - 1) >= 13) {
        return 0xFFFFFFFF;
    }
    old = (unsigned int)_kDebugHandler[cause];
    _kDebugHandler[cause] = handler;
    if ((unsigned int)(cause - 1) < 3) {
        SetVTLBRefillHandler(cause, _kDebugException);
    } else {
        SetVCommonHandler(cause, _kDebugException);
    }
    return old;
}

/* system call 90, kCopy once InitTLBFunctions has set it */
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

/* system call 91, the first function of tlbsrc in the same way */
static void *GetEntryAddress(int num)
{
    __asm__ __volatile__("li $3, 91\n\tsyscall");
}

/* sets the entry of a system call */
static void setup(int num, void *func)
{
    __asm__ __volatile__("li $3, 116\n\tsyscall");
}

/* copies the code in and points the calls at it */
void InitTLBFunctions(void)
{
    unsigned int i;

    setup(SysEntry[0].num, SysEntry[0].func);
    Copy(TLBSRC_ADDR, tlbsrc, sizeof(tlbsrc));
    FlushCache(0);
    FlushCache(2);
    setup(SysEntry[1].num, SysEntry[1].func);
    setup(SysEntry[2].num, SysEntry[2].func);
    for (i = 3; i < 8; i++) {
        setup(SysEntry[i].num, GetEntryAddress(SysEntry[i].num));
    }
    _kExecArg = GetEntryAddress(3);
}

/* the calls tlbsrc serves, each with its form for interrupt handlers */
int PutTLBEntry(unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    __asm__ __volatile__("li $3, 85\n\tsyscall");
}

int iPutTLBEntry(unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    __asm__ __volatile__("li $3, -85\n\tsyscall");
}

static int _SetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0,
                        unsigned int lo1)
{
    __asm__ __volatile__("li $3, 86\n\tsyscall");
}

/* writes one of the TLB entries a program may use */
int SetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    if ((unsigned int)(index - TLB_USER) >= TLB_ENTRIES - TLB_USER) {
        return -1;
    }
    return _SetTLBEntry(index, mask, hi, lo0, lo1);
}

int iSetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    __asm__ __volatile__("li $3, -86\n\tsyscall");
}

int GetTLBEntry(int index, unsigned int *mask, unsigned int *hi, unsigned int *lo0,
                unsigned int *lo1)
{
    __asm__ __volatile__("li $3, 87\n\tsyscall");
}

int iGetTLBEntry(int index, unsigned int *mask, unsigned int *hi, unsigned int *lo0,
                 unsigned int *lo1)
{
    __asm__ __volatile__("li $3, -87\n\tsyscall");
}

int ProbeTLBEntry(unsigned int hi, unsigned int *mask, unsigned int *lo0, unsigned int *lo1)
{
    __asm__ __volatile__("li $3, 88\n\tsyscall");
}

int iProbeTLBEntry(unsigned int hi, unsigned int *mask, unsigned int *lo0, unsigned int *lo1)
{
    __asm__ __volatile__("li $3, -88\n\tsyscall");
}

int ExpandScratchPad(unsigned int addr)
{
    __asm__ __volatile__("li $3, 89\n\tsyscall");
}

/* sets the TLB up for the memory the console has: the tables above for 32
   megabytes, the kernel's own for any other size */
int InitTLB(void)
{
    if (GetMemorySize() == 32 * 1024 * 1024) {
        return InitTLB32MB();
    }
    return _InitTLB();
}

/* writes the whole TLB; answers the number of entries in use */
static int InitTLB32MB(void)
{
    TLBEntry *e;
    int n;
    /* _SetTLBEntry's system call keeps $25 */
    register int i __asm__("$25");
    int j;

    kprintf("# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n", TLBInfo.kernel_num - 1,
            TLBInfo.kernel_num, TLBInfo.kernel_num + TLBInfo.default_num - 1,
            TLBInfo.kernel_num + TLBInfo.default_num,
            TLBInfo.kernel_num + TLBInfo.default_num + TLBInfo.extend_num - 1);
    __asm__ __volatile__("mtc0 $0, $6");
    __asm__ __volatile__("sync.p");
    i = 0;
    n = TLBInfo.kernel_num;
    if (n > TLB_ENTRIES) {
        kprintf("# TLB over flow (1)");
        Exit(1);
    }
    e = TLBInfo.kernel;
    for (; i < n; i++, e++) {
        _SetTLBEntry(i, e->mask, e->hi, e->lo0, e->lo1);
    }
    n = i + TLBInfo.default_num;
    if (n > TLB_ENTRIES) {
        kprintf("# TLB over flow (2)");
        Exit(1);
    }
    e = TLBInfo.dflt;
    for (; i < n; i++, e++) {
        _SetTLBEntry(i, e->mask, e->hi, e->lo0, e->lo1);
    }
    TLBInfo.wired = i;
    __asm__ __volatile__("mtc0 %0, $6" : : "r"(i));
    __asm__ __volatile__("sync.p");
    if (TLBInfo.extend_num > 0) {
        n = i + TLBInfo.extend_num;
        if (n > TLB_ENTRIES) {
            kprintf("# TLB over flow (3)");
            Exit(1);
        }
        e = TLBInfo.extend;
        for (; i < n; i++, e++) {
            _SetTLBEntry(i, e->mask, e->hi, e->lo0, e->lo1);
        }
    }
    for (j = i; j < TLB_ENTRIES; j++) {
        _SetTLBEntry(j, 0, 0xE0000000 + (j << 13), 0, 0);
    }
    return i;
}
