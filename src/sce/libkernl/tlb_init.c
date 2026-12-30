/* libkernl.a: TLB calls the kernel does not have */
#include <eekernel.h>
#include <libkernl_internal.h>

/* the added kernel code */
extern unsigned int tlbsrc[204];

char **_kExecArg = 0;

static SyscallEntry SysEntry[8] = {{90, tlb_kCopy},
                                   {91, (void *)0x80075000},
                                   {84, _kExitTLBHandler},
                                   {85, 0},
                                   {86, 0},
                                   {87, 0},
                                   {88, 0},
                                   {89, 0}};

/* copies the code in and points the calls at it */
void InitTLBFunctions(void)
{
    unsigned int i;

    tlb_setup(SysEntry[0].num, SysEntry[0].func);
    tlb_Copy((void *)0x80075000, tlbsrc, sizeof(tlbsrc));
    FlushCache(0);
    FlushCache(2);
    tlb_setup(SysEntry[1].num, SysEntry[1].func);
    tlb_setup(SysEntry[2].num, SysEntry[2].func);
    for (i = 3; i < 8; i++) {
        tlb_setup(SysEntry[i].num, tlb_GetEntryAddress(SysEntry[i].num));
    }
    _kExecArg = tlb_GetEntryAddress(3);
}
