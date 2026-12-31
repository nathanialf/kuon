/* The disc check of the retail builds: an IOP module inside the ELF, whose
   import table names it `ck01`, asks the CD/DVD driver one question. The
   image gives no name for the archive or its function. */
#include <ck01.h>
#include <eekernel.h>
#include <sifrpc.h>

extern char ck01_irx_start[]; /* derived name */
extern char ck01_irx_end[];   /* derived name */

/* Loads the module from memory. Returns its id, or below zero; *result is
   what its start gave without the two bits that say whether it stays. */
int ck01Check(int *result) /* derived name */
{
    sceSifDmaData dma;
    unsigned int id;
    int size = (ck01_irx_end - ck01_irx_start + 15) & 0xfffffff0;
    int module = -1;
    int addr;

    *result = 0;
    addr = sceSifAllocIopHeap(size);
    if (addr) {
        dma.src = (unsigned int)ck01_irx_start;
        dma.dest = addr;
        dma.size = size;
        dma.u.attr = 0;
        do {
            id = sceSifSetDma(&dma, 1);
        } while (!id);
        while (sceSifDmaStat(id) >= 0) {}
        module = sceSifLoadStartModuleBuffer((void *)addr, 0, 0, result);
        *result &= 0xfffffffc;
        sceSifFreeIopHeap(addr);
    }
    return module;
}
