/* libgraph.a(graph002): resets the path to the GS: VIF1, VU1 and the GIF */
#include <eekernel.h>
#include <eeregs.h>
#include <eestruct.h>
#include <libgraph.h>

typedef int quad __attribute__((mode(TI))); /* derived name */

void sceGsResetPath(void)
{
    /* VIF codes: STCYCL 4 4, STMASK and its mask, STMOD, MSKPATH3, BASE, OFFSET, ITOP */
    static unsigned int init_vif_regs[8] __attribute__((aligned(16))) = {
        0x01000404, 0x20000000, 0x00000000, 0x05000000,
        0x06000000, 0x03000000, 0x02000000, 0x04000000,
    };
    unsigned int v = 0;

    *VIF1_FBRST = 1;
    *VIF1_ERR = 2;
    __asm__ __volatile__("sync");
    __asm__ __volatile__("cfc2 %0, $vi28\n\tori %0, %0, 0x200\n\tctc2 %0, $vi28\n\tsync.p"
                         :
                         : "r"(v));
    /* volatile: the VIF1 FIFO takes a quadword at a time */
    *(volatile quad *)VIF1_FIFO = ((quad *)init_vif_regs)[0];
    /* volatile: the same */
    *(volatile quad *)VIF1_FIFO = ((quad *)init_vif_regs)[1];
    *GIF_CTRL = 1;
}
