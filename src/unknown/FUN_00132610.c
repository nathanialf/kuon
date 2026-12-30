#include "unknown.h"

void FUN_00132610(Unknown00262070Node *obj)
{
    Unknown00132610Entry *entry = obj->entry;
    int i;

    if (entry) {
        switch (entry->kind) {
        case 4:
            FUN_001aa5c0(entry->param);
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        default:
            FUN_001aa5e0();
            break;
        }
        for (i = 0; i < 4; i++) {
            FUN_001aa640((unsigned char)i, entry->level[i]);
        }
    }
}
