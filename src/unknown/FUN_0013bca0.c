#include "unknown.h"

void RemapMdlLink(Unknown0013bca0 *entry)
{
    while (entry) {
        if (entry->name) {
            entry->name = (char *)entry + (int)entry->name;
        }
        if (entry->source) {
            entry->source = (char *)entry + (int)entry->source;
        }
        if (entry->data) {
            entry->data = (char *)entry + (int)entry->data;
        }
        if (entry->extra) {
            entry->extra = (char *)entry + (int)entry->extra;
        }
        if (entry->next) {
            entry->next = (Unknown0013bca0 *)((char *)entry + (int)entry->next);
        }
        entry = entry->next;
    }
}
