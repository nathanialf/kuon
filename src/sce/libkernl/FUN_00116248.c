/* libkernl.a: TLB calls the kernel does not have */
#include <eekernel.h>
#include <libkernl_internal.h>

/* the added kernel code */
extern unsigned int D_00224da8[204];

char **D_00225120 = 0;

static SyscallEntry tlbEntries[8] = {{90, FUN_001161f0},
                                     {91, (void *)0x80075000},
                                     {84, _kExitTLBHandler},
                                     {85, 0},
                                     {86, 0},
                                     {87, 0},
                                     {88, 0},
                                     {89, 0}}; /* derived name */

/* copies the code in and points the calls at it */
void InitTLBFunctions(void)
{
    unsigned int i;

    FUN_00116238(tlbEntries[0].num, tlbEntries[0].func);
    FUN_001161e0((void *)0x80075000, D_00224da8, sizeof(D_00224da8));
    FlushCache(0);
    FlushCache(2);
    FUN_00116238(tlbEntries[1].num, tlbEntries[1].func);
    FUN_00116238(tlbEntries[2].num, tlbEntries[2].func);
    for (i = 3; i < 8; i++) {
        FUN_00116238(tlbEntries[i].num, FUN_00116228(tlbEntries[i].num));
    }
    D_00225120 = FUN_00116228(3);
}
