/*
 * List.h (header name derived: the image names only List.c)
 *
 * A doubly linked list over an array the caller owns: a stack, a queue or a priority queue.
 */
#pragma once

#include "util.h"

enum _LIST_MNG__LIST_TYTPE_EN {
    LIST_MNG__LIST_TYPE__NONE,
    LIST_MNG__LIST_TYPE__STACK,
    LIST_MNG__LIST_TYPE__QUEUE,
    LIST_MNG__LIST_TYPE__PRIORITY_QUEUE,
    LIST_MNG__LIST_TYPE__MAX,
};

enum _TYPE_TYPE_EN {
    TYPE_TYPE__S8,
    TYPE_TYPE__S16,
    TYPE_TYPE__S32,
    TYPE_TYPE__S64,
    TYPE_TYPE__F32,
    TYPE_TYPE__U8,
    TYPE_TYPE__U16,
    TYPE_TYPE__U32,
    TYPE_TYPE__U64,
    TYPE_TYPE__U128,
    TYPE_TYPE__Q128,
    TYPE_TYPE__FVECTOR,
    TYPE_TYPE__BOOL,
    TYPE_TYPE__MAX,
};

struct _LIST_NODE_ST {
    int next;
    int prev;
};

struct _LIST_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    enum _LIST_MNG__LIST_TYTPE_EN type;
    struct _LIST_NODE_ST *pList;
    unsigned char *pDataTop;
    unsigned char priority_type;
    unsigned int data_size;
    unsigned int key_offset;
    int node_num;
    int top_node_id;
    int end_node_id;
    int csr_node_id;
};

int ListMng_Init(struct _LIST_MNG_ST *pListMng, void *pDataTop, int node_num,
                 unsigned int data_size, unsigned int key_offset,
                 enum _LIST_MNG__LIST_TYTPE_EN type, enum _TYPE_TYPE_EN type_type);
int ListMng_Delete(struct _LIST_MNG_ST *pListMng);
int ListMng_AddList(struct _LIST_MNG_ST *pListMng, unsigned char *pData);
int ListMng_RemoveList(struct _LIST_MNG_ST *pListMng);
int ListMng_GetNextId(struct _LIST_MNG_ST *pListMng);
