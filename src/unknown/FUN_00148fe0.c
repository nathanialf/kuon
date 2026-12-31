#include "unknown.h"

/* derived name */
static inline unsigned int Align16(unsigned int size)
{
    return (size + 15) & ~15;
}

int fssdsynthSeFlush(void)
{
    int *used;
    int size;
    int id;

    if (!D_00784950.started) {
        return -1;
    }
    used = (int *)(D_00784950.pad1028 | 0x20000000);
    size = Align16(*used + 4);
    D_00784940.data = (void *)D_00784950.pad1028;
    D_00784940.addr = (void *)D_00784950.pad1020;
    D_00784940.size = size;
    D_00784940.mode = 0;
    FlushCache(0);
    id = sceSifSetDma(&D_00784940, 1);
    if (!id) {
        return -1;
    }
    while (sceSifDmaStat(id) >= 0) {}
    *used = 0;
    fssdCallRpcVoid(4, 1, 0x10800);
    return 0;
}
