#include "unknown.h"

int FUN_00141550(int align)
{
    D_00257b18->current = align * ((D_00257b18->current + align - 1) / align);
    return (D_00257b18->current + align - 1) / align;
}
