/* libkernl.a(cache.o) */
#include <eekernel.h>
#include <libkernl_internal.h>

/* the data cache: 4096 bytes a way in 64-byte lines, two ways, the way
   chosen by the low bit of the index address */
#define DCACHE_WAY_SIZE 4096        /* derived name */
#define DCACHE_LINE_SIZE 64         /* derived name */
#define DCACHE_LINE_MASK 0xFFFFFFC0 /* derived name */
#define DCACHE_TAG_MASK 0xFFFFF000  /* derived name */

/* COP0 Status ($12), bit 16 = interrupts enabled */
#define STATUS_EIE 0x10000 /* derived name */

/* writes back and invalidates every line of either way whose address is in
   start..end: the tag of each index is loaded into TagLo ($28) first */
void _sceSDC(unsigned int start, unsigned int end)
{
    int i;
    unsigned int addr;

    for (i = 0; i < DCACHE_WAY_SIZE; i += DCACHE_LINE_SIZE) {
        __asm__ __volatile__("sync");
        __asm__ __volatile__("cache 0x10, 0(%0)" : : "r"(i));
        __asm__ __volatile__("sync");
        __asm__ __volatile__("mfc0 %0, $28" : "=r"(addr));
        addr = (addr & DCACHE_TAG_MASK) + i;
        if (addr >= start && addr <= end) {
            __asm__ __volatile__("sync");
            __asm__ __volatile__("cache 0x14, 0(%0)" : : "r"(i));
            __asm__ __volatile__("sync");
        }
        __asm__ __volatile__("sync");
        __asm__ __volatile__("cache 0x10, 1(%0)" : : "r"(i));
        __asm__ __volatile__("sync");
        __asm__ __volatile__("mfc0 %0, $28" : "=r"(addr));
        addr = (addr & DCACHE_TAG_MASK) + i;
        if (addr >= start && addr <= end) {
            __asm__ __volatile__("sync");
            __asm__ __volatile__("cache 0x14, 1(%0)" : : "r"(i));
            __asm__ __volatile__("sync");
        }
        __asm__ __volatile__("sync");
    }
}

void SyncDCache(void *start, void *end)
{
    int eie;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        DIntr();
    }
    _sceSDC((unsigned int)start & DCACHE_LINE_MASK, (unsigned int)end & DCACHE_LINE_MASK);
    if (eie) {
        EIntr();
    }
}

void iSyncDCache(void *start, void *end)
{
    _sceSDC((unsigned int)start & DCACHE_LINE_MASK, (unsigned int)end & DCACHE_LINE_MASK);
}

/* as _sceSDC, but the lines are invalidated without being written back */
void _sceIDC(unsigned int start, unsigned int end)
{
    int i;
    unsigned int addr;

    for (i = 0; i < DCACHE_WAY_SIZE; i += DCACHE_LINE_SIZE) {
        __asm__ __volatile__("sync");
        __asm__ __volatile__("cache 0x10, 0(%0)" : : "r"(i));
        __asm__ __volatile__("sync");
        __asm__ __volatile__("mfc0 %0, $28" : "=r"(addr));
        addr = (addr & DCACHE_TAG_MASK) + i;
        if (addr >= start && addr <= end) {
            __asm__ __volatile__("sync");
            __asm__ __volatile__("cache 0x16, 0(%0)" : : "r"(i));
            __asm__ __volatile__("sync");
        }
        __asm__ __volatile__("sync");
        __asm__ __volatile__("cache 0x10, 1(%0)" : : "r"(i));
        __asm__ __volatile__("sync");
        __asm__ __volatile__("mfc0 %0, $28" : "=r"(addr));
        addr = (addr & DCACHE_TAG_MASK) + i;
        if (addr >= start && addr <= end) {
            __asm__ __volatile__("sync");
            __asm__ __volatile__("cache 0x16, 1(%0)" : : "r"(i));
            __asm__ __volatile__("sync");
        }
        __asm__ __volatile__("sync");
    }
}

void InvalidDCache(void *start, void *end)
{
    int eie;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        DIntr();
    }
    _sceIDC((unsigned int)start & DCACHE_LINE_MASK, (unsigned int)end & DCACHE_LINE_MASK);
    if (eie) {
        EIntr();
    }
}

void iInvalidDCache(void *start, void *end)
{
    _sceIDC((unsigned int)start & DCACHE_LINE_MASK, (unsigned int)end & DCACHE_LINE_MASK);
}
