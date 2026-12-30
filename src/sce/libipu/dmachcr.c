/* libipu.a: the channel 3 and 4 control helpers libipu.o calls, just before it
   in the link.  Whether they are libipu.o's own is not known. */
#include <eekernel.h>
#include <eeregs.h>
#include <libipu_internal.h>

void setD3_CHCR(int chcr)
{
    int intr = DIntr();

    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
    if (intr) {
        EIntr();
    }
}

void setD4_CHCR(int chcr)
{
    int intr = DIntr();

    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
    if (intr) {
        EIntr();
    }
}
