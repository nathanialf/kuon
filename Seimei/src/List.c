#include "List.h"
#include "Memory.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
struct _LIST_MNG_ST g_ListMng;

static int ListMng_Alloc(struct _LIST_MNG_ST *pListMng);
static void ListMng_Free(struct _LIST_MNG_ST *pListMng);
static void ListMng_InitList(struct _LIST_MNG_ST *pListMng);
static void ListMng_ExchangeNode(struct _LIST_MNG_ST *pListMng, int now_node_id, int prev_node_id);











































int ListMng_Init(struct _LIST_MNG_ST *pListMng, void *pDataTop, int node_num,
                 unsigned int data_size, unsigned int key_offset,
                 enum _LIST_MNG__LIST_TYTPE_EN type, enum _TYPE_TYPE_EN type_type)
{




    if (!pListMng) return 0;
    if (!pDataTop) return 0;
    if (node_num <= 0) return 0;
    if (!data_size) return 0;

    if (type >= LIST_MNG__LIST_TYPE__MAX) return 0;
    if (type_type >= TYPE_TYPE__MAX) return 0;





    MngState_Init(&pListMng->mng_state);
    pListMng->type = type;
    pListMng->pList = NULL;
    pListMng->pDataTop = pDataTop;
    pListMng->data_size = data_size;
    pListMng->key_offset = key_offset;
    pListMng->node_num = node_num;
    pListMng->top_node_id = -1;
    pListMng->end_node_id = -1;
    pListMng->csr_node_id = 0;
    pListMng->priority_type = type_type;


    if (ListMng_Alloc(pListMng) != 1)
    {
        ListMng_Delete(pListMng);

        return 0;
    }
    ListMng_InitList(pListMng);



    pListMng->mng_state.state = 2;

    return 1;

}

static int ListMng_Alloc(struct _LIST_MNG_ST *pListMng)
{
    if (!pListMng)
        return 0;

    ListMng_Free(pListMng);

    if ((pListMng->pList = MemAlloc(pListMng->node_num * sizeof(struct _LIST_NODE_ST))) == NULL)
        return 0;

    return 1;
}

/* Derived name: the image has no copy of this function. */
static void ListMng_Free(struct _LIST_MNG_ST *pListMng)
{
    if (pListMng)
    {
        MEM_FREE(pListMng->pList)
    }
}

/* Links the nodes in a ring.  Derived name: the image has no copy of this function. */
static void ListMng_InitList(struct _LIST_MNG_ST *pListMng)
{
    int i;

    if (pListMng)
    {
        for (i = 0; i < pListMng->node_num; i++)
        {
            pListMng->pList[i].next = i + 1;
            pListMng->pList[i].prev = i - 1;
        }
        pListMng->pList[0].next = (pListMng->node_num + 1) % pListMng->node_num;
        pListMng->pList[0].prev = pListMng->node_num - 1;
        pListMng->pList[pListMng->node_num - 1].next = 0;
        pListMng->pList[pListMng->node_num - 1].prev =
            (pListMng->node_num + pListMng->node_num - 2) % pListMng->node_num;
    }
}






























































































int ListMng_Delete(struct _LIST_MNG_ST *pListMng)
{




    if (!pListMng) return 0;








    ListMng_Free(pListMng);








    pListMng->mng_state.state = 0;
    return 1;

}












int ListMng_AddList(struct _LIST_MNG_ST *pListMng, unsigned char *pData)
{




    if (!pListMng) return -1;
    if (!pData) return -1;

    if (MngState_DrawExeCheck(&pListMng->mng_state) != 1) return -1;




    if (pListMng->top_node_id == -1)
    {

        pListMng->end_node_id = 0;
        pListMng->top_node_id = 0;



        memcpy(pListMng->pDataTop, pData, pListMng->data_size);


        return 0;
    }
    if (pListMng->top_node_id == pListMng->pList[pListMng->end_node_id].next)
    {
        unsigned char *pPriorityData_End = pListMng->pDataTop + pListMng->data_size * pListMng->end_node_id + pListMng->key_offset;
        unsigned int exchange = 0;
        switch (pListMng->priority_type)
        {
        case TYPE_TYPE__U32:

            if (*(unsigned int *)pPriorityData_End < *(unsigned int *)(pData + pListMng->key_offset))
            {
                exchange = 1;
            }



            break;
        }
        if (exchange == 1)
        {
            switch (pListMng->type)
            {
            case LIST_MNG__LIST_TYPE__NONE:


                return -1;



            case LIST_MNG__LIST_TYPE__STACK:
            case LIST_MNG__LIST_TYPE__QUEUE:
                return -1;



            case LIST_MNG__LIST_TYPE__PRIORITY_QUEUE:
                memcpy(pListMng->pDataTop + pListMng->data_size * pListMng->end_node_id, pData, pListMng->data_size);
                break; }
        }

        else
        {
            return -1;
        }
    }
    switch (pListMng->type)
    {
    case LIST_MNG__LIST_TYPE__NONE:


        return -1;
    case LIST_MNG__LIST_TYPE__STACK:
    case LIST_MNG__LIST_TYPE__QUEUE:
    {
        int now_node_id;


        pListMng->end_node_id = pListMng->pList[pListMng->end_node_id].next;
        now_node_id = pListMng->end_node_id;



        memcpy(pListMng->pDataTop + pListMng->data_size * now_node_id, pData, pListMng->data_size);


        return now_node_id;
    }

    case LIST_MNG__LIST_TYPE__PRIORITY_QUEUE:
    {
        int now_node_id;
        unsigned int loop_end;
        pListMng->end_node_id = pListMng->pList[pListMng->end_node_id].next;
        now_node_id = pListMng->end_node_id;



        memcpy(pListMng->pDataTop + pListMng->data_size * pListMng->end_node_id, pData,
               pListMng->data_size);

        do
        {
            unsigned char *pPriorityData_prev;
            unsigned char *pPriorityData_now;
            int prev_node_id;
            unsigned int exchange = 0;
            loop_end = 1;
            if (now_node_id == pListMng->top_node_id) break;
            prev_node_id = pListMng->pList[now_node_id].prev;
            pPriorityData_prev = pListMng->pDataTop + pListMng->data_size * prev_node_id + pListMng->key_offset;
            pPriorityData_now = pListMng->pDataTop + pListMng->data_size * now_node_id + pListMng->key_offset;
            switch (pListMng->priority_type)
            {
            case TYPE_TYPE__U32:

                if (*(unsigned int *)pPriorityData_prev < *(unsigned int *)pPriorityData_now)
                {
                    exchange = 1;
                }
                break;
            }



            if (exchange == 1)
            {
                ListMng_ExchangeNode(pListMng, now_node_id, prev_node_id);
                if (now_node_id == pListMng->end_node_id) pListMng->end_node_id = prev_node_id;
                if (prev_node_id == pListMng->top_node_id) pListMng->top_node_id = now_node_id;
                loop_end = 0;
            }
        } while (loop_end != 1);

        return now_node_id;
    }
    }



    return -1;

}
/* Puts a node ahead of the one before it.  Derived name: the image has no copy of this function. */ static void ListMng_ExchangeNode(struct _LIST_MNG_ST *pListMng, int now_node_id, int prev_node_id)
{
    pListMng->pList[now_node_id].prev = pListMng->pList[prev_node_id].prev;
    pListMng->pList[prev_node_id].next = pListMng->pList[now_node_id].next;
    pListMng->pList[pListMng->pList[prev_node_id].prev].next = now_node_id;
    pListMng->pList[pListMng->pList[now_node_id].next].prev = prev_node_id;
    pListMng->pList[now_node_id].next = prev_node_id;
    pListMng->pList[prev_node_id].prev = now_node_id;
}
int ListMng_RemoveList(struct _LIST_MNG_ST *pListMng)
{




    if (!pListMng) return 0;

    if (MngState_DrawExeCheck(&pListMng->mng_state) != 1) return 1;



    switch (pListMng->type)
    {
    case LIST_MNG__LIST_TYPE__NONE:

        return 0;



    case LIST_MNG__LIST_TYPE__STACK:
        if (pListMng->top_node_id == pListMng->end_node_id)
        {
            pListMng->top_node_id = -1;
            pListMng->end_node_id = -1;
            return 1;
        }
        pListMng->end_node_id = pListMng->pList[pListMng->end_node_id].prev;
        return 1;


    case LIST_MNG__LIST_TYPE__QUEUE:
    case LIST_MNG__LIST_TYPE__PRIORITY_QUEUE:

        if (pListMng->top_node_id == pListMng->end_node_id)
        {
            pListMng->top_node_id = -1;
            pListMng->end_node_id = -1;
            return 1;
        }
        pListMng->top_node_id = pListMng->pList[pListMng->top_node_id].next;

        return 1;



    }

    return 0;

}






























































int ListMng_GetNextId(struct _LIST_MNG_ST *pListMng)
{




    if (!pListMng) return -1;

    if (MngState_DrawExeCheck(&pListMng->mng_state) != 1) return 1;



    switch (pListMng->type)
    {
    case LIST_MNG__LIST_TYPE__NONE:

        return -1;



    case LIST_MNG__LIST_TYPE__STACK:
        return pListMng->end_node_id;



    case LIST_MNG__LIST_TYPE__QUEUE:
    case LIST_MNG__LIST_TYPE__PRIORITY_QUEUE:
        return pListMng->top_node_id;
    }




    return -1;

}
