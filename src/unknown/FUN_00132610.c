#include "unknown.h"

void SetCamReverb(Unknown00262070Node *obj)
{
    Unknown00132610Entry *entry = obj->entry;
    int i;

    if (entry) {
        switch (entry->kind) {
        case 4:
            SND_SetReverbStudioC(entry->param);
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
            SND_SetReverbOff();
            break;
        }
        for (i = 0; i < 4; i++) {
            SND_SqVolSetValue((unsigned char)i, entry->level[i]);
        }
    }
}
