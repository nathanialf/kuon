#include "unknown.h"

void FreeAllMdlMng(void)
{
    Unknown006a1450 *obj;

    for (obj = D_006a1450; obj != &D_006a1450[770]; obj++) {
        if (obj->kind) {
            FreeMdlMng(obj);
        }
    }
}
