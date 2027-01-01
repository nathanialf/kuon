/* tlbsrc: the TLB calls a kernel without them is given, linked at 0x80075000. The routine is linked into the image as bytes without symbols:
   its functions, variables, types and macros have derived names. */
#include "kpatch.h"

#define TLB_ENTRIES 48
#define SCRATCHPAD 0x70004000 /* the second 16 kilobytes of the scratchpad's segment */

int kPutTLBEntry(unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1);
int kSetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1);
int kGetTLBEntry(int index, unsigned int *mask, unsigned int *hi, unsigned int *lo0,
                 unsigned int *lo1);
int kProbeTLBEntry(unsigned int hi, unsigned int *mask, unsigned int *lo0, unsigned int *lo1);
int kExpandScratchPad(unsigned int addr);

/* the argument area ExecPS2 and its like fill: 16 words, then the strings */
static char kArg[16 * 4 + 256]; /* derived name; its size is not in the image */

static SyscallEntry SysEntry[6] = {{85, kPutTLBEntry},      {86, kSetTLBEntry},
                                   {87, kGetTLBEntry},      {88, kProbeTLBEntry},
                                   {89, kExpandScratchPad}, {3, kArg}};

/* system call 91 */
void *GetEntryAddress(int num)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        if (num == SysEntry[i].num) {
            return SysEntry[i].func;
        }
    }
    return 0;
}

/* writes an entry of the TLB's choice, in the segments a program may map */
int kPutTLBEntry(unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    int index;

    switch ((hi >> 24) & 0xF0) {
    case 0x10:
    case 0x50:
    case 0x60:
    case 0x70:
    default:
        return -1;
    case 0x00:
    case 0x20:
    case 0x30:
    case 0x40:
        break;
    }
    __asm__ __volatile__("mtc0 %0, $5" : : "r"(mask));
    __asm__ __volatile__("mtc0 %0, $10" : : "r"(hi));
    __asm__ __volatile__("mtc0 %0, $2" : : "r"(lo0));
    __asm__ __volatile__("mtc0 %0, $3" : : "r"(lo1));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("tlbwr");
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("tlbp");
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("mfc0 %0, $0" : "=r"(index));
    return index;
}

int kSetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    if ((unsigned int)index >= TLB_ENTRIES) {
        return -1;
    }
    __asm__ __volatile__("mtc0 %0, $0" : : "r"(index));
    __asm__ __volatile__("mtc0 %0, $5" : : "r"(mask));
    __asm__ __volatile__("mtc0 %0, $10" : : "r"(hi));
    __asm__ __volatile__("mtc0 %0, $2" : : "r"(lo0));
    __asm__ __volatile__("mtc0 %0, $3" : : "r"(lo1));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("tlbwi");
    __asm__ __volatile__("sync.p");
    return index;
}

int kGetTLBEntry(int index, unsigned int *mask, unsigned int *hi, unsigned int *lo0,
                 unsigned int *lo1)
{
    if ((unsigned int)index >= TLB_ENTRIES) {
        return -1;
    }
    __asm__ __volatile__("mtc0 %0, $0" : : "r"(index));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("tlbr");
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("mfc0 %0, $5" : "=r"(*mask));
    __asm__ __volatile__("mfc0 %0, $10" : "=r"(*hi));
    __asm__ __volatile__("mfc0 %0, $2" : "=r"(*lo0));
    __asm__ __volatile__("mfc0 %0, $3" : "=r"(*lo1));
    return index;
}

int kProbeTLBEntry(unsigned int hi, unsigned int *mask, unsigned int *lo0, unsigned int *lo1)
{
    int index;

    __asm__ __volatile__("mtc0 %0, $10" : : "r"(hi));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("tlbp");
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("mfc0 %0, $0" : "=r"(index));
    if (index < 0) {
        index = -1;
    } else {
        __asm__ __volatile__("tlbr");
        __asm__ __volatile__("sync.p");
        __asm__ __volatile__("mfc0 %0, $5" : "=r"(*mask));
        __asm__ __volatile__("mfc0 %0, $2" : "=r"(*lo0));
        __asm__ __volatile__("mfc0 %0, $3" : "=r"(*lo1));
    }
    return index;
}

/* maps two pages at addr behind the scratchpad, or, for address 0, removes
   them */
int kExpandScratchPad(unsigned int addr)
{
    unsigned int hi;
    unsigned int mask;
    unsigned int lo0;
    unsigned int lo1;
    int index;
    int wired;

    if ((addr & 0xFFF) != 0 || addr - 1 <= 0xFFFFE) {
        return -1;
    }
    index = kProbeTLBEntry(SCRATCHPAD, &mask, &lo0, &lo1);
    if (index < 0) {
        if (addr == 0) {
            return 0;
        }
        __asm__ __volatile__("mfc0 %0, $6" : "=r"(index));
        wired = index + 1;
        __asm__ __volatile__("mtc0 %0, $6" : : "r"(wired));
        __asm__ __volatile__("sync.p");
    } else if (addr == 0) {
        hi = 0xE0010000 + ((index - 1) << 13);
        __asm__ __volatile__("mfc0 %0, $6" : "=r"(wired));
        wired--;
        __asm__ __volatile__("mtc0 %0, $6" : : "r"(wired));
        __asm__ __volatile__("mtc0 %0, $0" : : "r"(index));
        __asm__ __volatile__("mtc0 $0, $5");
        __asm__ __volatile__("mtc0 %0, $10" : : "r"(hi));
        __asm__ __volatile__("mtc0 $0, $2");
        __asm__ __volatile__("mtc0 $0, $3");
        __asm__ __volatile__("sync.p");
        __asm__ __volatile__("tlbwi");
        __asm__ __volatile__("sync.p");
        return 0;
    }
    mask = 0;
    hi = SCRATCHPAD;
    lo0 = ((addr & 0xFFFFF000) >> 6) | 0x1F;
    lo1 = (((addr + 0x1000) & 0xFFFFF000) >> 6) | 0x1F;
    __asm__ __volatile__("mtc0 %0, $0" : : "r"(index));
    __asm__ __volatile__("mtc0 %0, $5" : : "r"(mask));
    __asm__ __volatile__("mtc0 %0, $10" : : "r"(hi));
    __asm__ __volatile__("mtc0 %0, $2" : : "r"(lo0));
    __asm__ __volatile__("mtc0 %0, $3" : : "r"(lo1));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__("tlbwi");
    __asm__ __volatile__("sync.p");
    return index;
}
