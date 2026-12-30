#include "unknown.h"

void FUN_00140e50(Unknown00140e50 *node, char *base)
{
    if (node) {
        if (node->name) {
            node->name = base + (int)node->name;
        }
        if (node->data) {
            node->data = base + (int)node->data;
        }
        if (node->child) {
            node->child = (Unknown00140e50 *)(base + (int)node->child);
        }
        if (node->sibling) {
            node->sibling = (Unknown00140e50 *)(base + (int)node->sibling);
        }
        if (node->extra) {
            node->extra = base + (int)node->extra;
        }
        if (node->child) {
            FUN_00140e50(node->child, base);
        }
        if (node->sibling) {
            FUN_00140e50(node->sibling, base);
        }
    }
}
