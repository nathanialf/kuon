#include "unknown.h"

int GetVramAddr(int align)
{
    D_00257b18->current = align * ((D_00257b18->current + align - 1) / align);
    return (D_00257b18->current + align - 1) / align;
}
