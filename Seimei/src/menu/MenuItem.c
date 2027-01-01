/*
 * MenuItem.c
 *
 * One item of a menu's control: its animation, its state and how it is drawn.
 */
#include "MenuItem.h"
#include "Font.h"
#include "FsFont.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Packet.h"
#include "Tex.h"
#include "menu_util.h"
#include "msg_util.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
struct _MENU_ITEM_MNG_ST g_MenuItemMng;

/* derived name: the next state is ordered when no other one is */
#define ORDER_NEXT_STATE()                                                                         \
    if (pMenuItemMng->state == pMenuItemMng->state_order)                                          \
    {                                                                                              \
        pMenuItemMng->state_order = tmp_next;                                                      \
    }

/* derived name: enter the next state when another one is ordered */
#define NEXT_STATE()                                                                               \
    if (pMenuItemMng->state == pMenuItemMng->state_order)                                          \
    {                                                                                              \
        break;                                                                                     \
    }                                                                                              \
    pMenuItemMng->state = tmp_next;

/* derived names */
#define LERP_ARRANGE(out, from, to, ratio)                                                         \
    out.pos_x = (float)from.pos_x * (1.0f - ratio) + (float)to.pos_x * ratio + 0.5f;               \
    out.pos_y = (float)from.pos_y * (1.0f - ratio) + (float)to.pos_y * ratio + 0.5f;               \
    out.size_w = (float)from.size_w * (1.0f - ratio) + (float)to.size_w * ratio + 0.5f;            \
    out.size_h = (float)from.size_h * (1.0f - ratio) + (float)to.size_h * ratio + 0.5f;            \
    out.col_r = (float)from.col_r * (1.0f - ratio) + (float)to.col_r * ratio + 0.5f;               \
    out.col_g = (float)from.col_g * (1.0f - ratio) + (float)to.col_g * ratio + 0.5f;               \
    out.col_b = (float)from.col_b * (1.0f - ratio) + (float)to.col_b * ratio + 0.5f;               \
    out.col_a = (float)from.col_a * (1.0f - ratio) + (float)to.col_a * ratio + 0.5f;

/* derived names */
#define LERP_ARRANGE_2(out, from, to, ratio)                                                       \
    out.pos_x = (float)to.pos_x * ratio + (float)from.pos_x * (1.0f - ratio) + 0.5f;               \
    out.pos_y = (float)to.pos_y * ratio + (float)from.pos_y * (1.0f - ratio) + 0.5f;               \
    out.size_w = (float)to.size_w * ratio + (float)from.size_w * (1.0f - ratio) + 0.5f;            \
    out.size_h = (float)to.size_h * ratio + (float)from.size_h * (1.0f - ratio) + 0.5f;            \
    out.col_r = (float)to.col_r * ratio + (float)from.col_r * (1.0f - ratio) + 0.5f;               \
    out.col_g = (float)to.col_g * ratio + (float)from.col_g * (1.0f - ratio) + 0.5f;               \
    out.col_b = (float)to.col_b * ratio + (float)from.col_b * (1.0f - ratio) + 0.5f;               \
    out.col_a = (float)to.col_a * ratio + (float)from.col_a * (1.0f - ratio) + 0.5f;

/* derived names: where the font draws a point of the screen */
#ifdef VERSION_JPN
#define FONT_POS_X(x) (256.0f + (0.5f + (512.0f * ((x) - 256.0f)) / 640.0f))
#else
#define FONT_POS_X(x) (256.0f + (0.5f + (512.0f * ((x) - 256.0f)) / 640.0f) - 70.0f)
#endif
#define FONT_POS_Y(y) (224.0f + (0.5f + (448.0f * ((y) - 224.0f)) / 448.0f))












int MenuItemMng_Initialize(struct _MENU_ITEM_MNG_ST *pMenuItemMng)
{
    pMenuItemMng->pMenuItemParam = 0;
    pMenuItemMng->pParentPosX = 0;
    pMenuItemMng->pParentPosY = 0;
    pMenuItemMng->pAnimNum = 0;
    pMenuItemMng->pAnimList = 0;
    pMenuItemMng->pTexIdList = 0;

    return 1;
}


int MenuItemMng_Init(struct _MENU_ITEM_MNG_ST *pMenuItemMng,
                     struct _MENU_ITEM_PARAM_ST *pMenuItemParam, int *pParentPosX, int *pParentPosY,
                     int *pAnimNum, struct _MENU_ITEM_ANIM_ST *pAnimList, int *pTexIdList)
{

    if (!pMenuItemMng) { return 0; }





    MngState_Init(&pMenuItemMng->mng_state);
    pMenuItemMng->pMenuItemParam = pMenuItemParam;
    pMenuItemMng->state_order = MENU_ITEM_MNG__MENU_ITEM_STATE__NONE;
    pMenuItemMng->pParentPosX = pParentPosX;
    pMenuItemMng->pParentPosY = pParentPosY;
    pMenuItemMng->pAnimNum = pAnimNum;
    pMenuItemMng->pAnimList = pAnimList;
    pMenuItemMng->pTexIdList = pTexIdList;
    pMenuItemMng->state = MENU_ITEM_MNG__MENU_ITEM_STATE__NONE;
    pMenuItemMng->state_order = MENU_ITEM_MNG__MENU_ITEM_STATE__NONE;
    pMenuItemMng->goto_id = 0;
    pMenuItemMng->old_draw_pos[0] = 0.0f;
    pMenuItemMng->old_draw_pos[1] = 0.0f;
    pMenuItemMng->old_draw_pos[2] = 0.0f;
    pMenuItemMng->old_draw_pos[3] = 1.0f;

    memset(&pMenuItemMng->wait_flag, 0, sizeof(unsigned int));


    if (!pMenuItemMng)
    {
        MenuItemMng_Delete(pMenuItemMng);

        return 0;
    }


    pMenuItemMng->MenuItemData.anim_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;
    pMenuItemMng->MenuItemData.now_frame = 0;
    pMenuItemMng->MenuItemData.now_anim_id = -1;
    pMenuItemMng->MenuItemData.now_tex_anim_counter = 0;
    pMenuItemMng->MenuItemData.anim_play_counter = 0;
    pMenuItemMng->MenuItemData.func_id = GetMenuFuncId(pMenuItemParam->item_name);

    switch (pMenuItemMng->pMenuItemParam->data_type) { case 1:
        pMenuItemMng->MenuItemData.variable._s8 = 0;
        break; case 2: pMenuItemMng->MenuItemData.variable._s16 = 0;
        break; case 3: pMenuItemMng->MenuItemData.variable._s32 = 0;
        break; case 4: pMenuItemMng->MenuItemData.variable._s64 = 0;
        break; case 5: pMenuItemMng->MenuItemData.variable._u8 = 0;
        break; case 6: pMenuItemMng->MenuItemData.variable._u16 = 0;
        break; case 7: pMenuItemMng->MenuItemData.variable._u32 = 0;
        break; case 8: pMenuItemMng->MenuItemData.variable._u64 = 0;
        break; case 9: pMenuItemMng->MenuItemData.variable._f32 = 0;
        break; case 10: pMenuItemMng->MenuItemData.variable._u128 = 0;
        break; case 12: pMenuItemMng->MenuItemData.variable._p8 = 0;
        break;
    case 13: pMenuItemMng->MenuItemData.variable._pv = 0;
        break;
    }
    pMenuItemMng->MenuItemData.force_anim_id = -1;
    pMenuItemMng->MenuItemData.force_anim_ratio = 0.0f;


    pMenuItemMng->mng_state.state = 2;

    return 1;

}

/* derived names */
static void SetItemAnim(struct _MENU_ITEM_MNG_ST *pMenuItemMng, int anim_id, int play_num)
{
    if (play_num - 1 < 0)
    {
        anim_id = -1;
    }
    pMenuItemMng->MenuItemData.anim_play_counter = play_num - 1;
    pMenuItemMng->MenuItemData.now_anim_id = anim_id;
    if (pMenuItemMng->MenuItemData.now_anim_id != -1)
    {
        pMenuItemMng->MenuItemData.now_frame = 0;
    }
}

static void LerpArrange(struct _MENU_ITEM_ANIM_ARRANGE_ST *pOut,
                        struct _MENU_ITEM_ANIM_ARRANGE_ST *pParamA,
                        struct _MENU_ITEM_ANIM_ARRANGE_ST *pParamB, float ratio) /* derived name */
{
    pOut->pos_x = (float)pParamA->pos_x * (1.0f - ratio) + (float)pParamB->pos_x * ratio + 0.5f;
    pOut->pos_y = (float)pParamA->pos_y * (1.0f - ratio) + (float)pParamB->pos_y * ratio + 0.5f;
    pOut->size_w = (float)pParamA->size_w * (1.0f - ratio) + (float)pParamB->size_w * ratio + 0.5f;
    pOut->size_h = (float)pParamA->size_h * (1.0f - ratio) + (float)pParamB->size_h * ratio + 0.5f;
    pOut->col_r = (float)pParamA->col_r * (1.0f - ratio) + (float)pParamB->col_r * ratio + 0.5f;
    pOut->col_g = (float)pParamA->col_g * (1.0f - ratio) + (float)pParamB->col_g * ratio + 0.5f;
    pOut->col_b = (float)pParamA->col_b * (1.0f - ratio) + (float)pParamB->col_b * ratio + 0.5f;
    pOut->col_a = (float)pParamA->col_a * (1.0f - ratio) + (float)pParamB->col_a * ratio + 0.5f;
}

static int MenuItemMng_RelativeData_Add(struct _MENU_ITEM_ANIM_ARRANGE_ST *pOut,
                                        struct _MENU_ITEM_ANIM_ARRANGE_ST *pParamA,
                                        struct _MENU_ITEM_ANIM_ARRANGE_ST *pParamB,
                                        unsigned int relative_flag_set);



/* derived name: what the item does by its kind and by the function's number */
#define EXE_ITEM_FUNC(func)                                                                        \
    {                                                                                              \
        int func_type_id = pMenuItemMng->pMenuItemParam->func;                                     \
        if (func_type_id != -1)                                                                    \
        {                                                                                          \
            int func_id = pMenuItemMng->MenuItemData.func_id;                                      \
            if (pMenuItemMng->pMenuItemParam->set_item_data_on == 1)                               \
            {                                                                                      \
                union _VARIABLE_UN variable;                                                       \
                variable._pv = &pMenuItemMng->MenuItemData;                                        \
                switch (func_type_id)                                                              \
                {                                                                                  \
                case 1:                                                                            \
                    g_MapFuncTable[func_id].GetDataFunc(&variable,                                 \
                                                        pMenuItemMng->pMenuItemParam->p_data);     \
                    break;                                                                         \
                case 2:                                                                            \
                    g_MapFuncTable[func_id].SetDataFunc(&variable,                                 \
                                                        pMenuItemMng->pMenuItemParam->p_data);     \
                    break;                                                                         \
                case 3:                                                                            \
                    g_MapFuncTable[func_id].DecideFunc(&variable,                                  \
                                                       pMenuItemMng->pMenuItemParam->p_data);      \
                    break;                                                                         \
                case 4:                                                                            \
                    g_MapFuncTable[func_id].CountUpFunc(&variable,                                 \
                                                        pMenuItemMng->pMenuItemParam->p_data);     \
                    break;                                                                         \
                case 5:                                                                            \
                    g_MapFuncTable[func_id].CountDownFunc(&variable,                               \
                                                          pMenuItemMng->pMenuItemParam->p_data);   \
                    break;                                                                         \
                case 6:                                                                            \
                    g_MapFuncTable[func_id].Gene1Func(&variable,                                   \
                                                      pMenuItemMng->pMenuItemParam->p_data);       \
                    break;                                                                         \
                case 7:                                                                            \
                    g_MapFuncTable[func_id].Gene2Func(&variable,                                   \
                                                      pMenuItemMng->pMenuItemParam->p_data);       \
                    break;                                                                         \
                }                                                                                  \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                switch (func_type_id)                                                              \
                {                                                                                  \
                case 1:                                                                            \
                    g_MapFuncTable[func_id].GetDataFunc(&pMenuItemMng->MenuItemData.variable,      \
                                                        pMenuItemMng->pMenuItemParam->p_data);     \
                    break;                                                                         \
                case 2:                                                                            \
                    g_MapFuncTable[func_id].SetDataFunc(&pMenuItemMng->MenuItemData.variable,      \
                                                        pMenuItemMng->pMenuItemParam->p_data);     \
                    break;                                                                         \
                case 3:                                                                            \
                    g_MapFuncTable[func_id].DecideFunc(&pMenuItemMng->MenuItemData.variable,       \
                                                       pMenuItemMng->pMenuItemParam->p_data);      \
                    break;                                                                         \
                case 4:                                                                            \
                    g_MapFuncTable[func_id].CountUpFunc(&pMenuItemMng->MenuItemData.variable,      \
                                                        pMenuItemMng->pMenuItemParam->p_data);     \
                    break;                                                                         \
                case 5:                                                                            \
                    g_MapFuncTable[func_id].CountDownFunc(&pMenuItemMng->MenuItemData.variable,    \
                                                          pMenuItemMng->pMenuItemParam->p_data);   \
                    break;                                                                         \
                case 6:                                                                            \
                    g_MapFuncTable[func_id].Gene1Func(&pMenuItemMng->MenuItemData.variable,        \
                                                      pMenuItemMng->pMenuItemParam->p_data);       \
                    break;                                                                         \
                case 7:                                                                            \
                    g_MapFuncTable[func_id].Gene2Func(&pMenuItemMng->MenuItemData.variable,        \
                                                      pMenuItemMng->pMenuItemParam->p_data);       \
                    break;                                                                         \
                }                                                                                  \
            }                                                                                      \
        }                                                                                          \
    }

/* derived name: one frame of the animation being played */
#define UPDATE_ITEM_ANIM()                                                                         \
    {                                                                                              \
        if (pMenuItemMng->MenuItemData.now_anim_id >= 0)                                           \
        {                                                                                          \
            struct _MENU_ITEM_ANIM_ARRANGE_ST after_arrange;                                       \
            struct _MENU_ITEM_ANIM_ARRANGE_ST befor_arrange;                                       \
            float ratio;                                                                           \
            if (pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].next_anim_id !=    \
                -1)                                                                                \
            {                                                                                      \
                MenuItemMng_RelativeData_Add(                                                      \
                    &after_arrange,                                                                \
                    &pMenuItemMng                                                                  \
                         ->pAnimList[pMenuItemMng                                                  \
                                         ->pAnimList[pMenuItemMng->MenuItemData.now_anim_id]       \
                                         .next_anim_id]                                            \
                         .anim_arrange,                                                            \
                    &pMenuItemMng->pMenuItemParam->anim_arrange,                                   \
                    *(unsigned int *)&pMenuItemMng                                                 \
                         ->pAnimList[pMenuItemMng                                                  \
                                         ->pAnimList[pMenuItemMng->MenuItemData.now_anim_id]       \
                                         .next_anim_id]                                            \
                         .menu_ctrl_anim_flag);                                                    \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                after_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;                        \
            }                                                                                      \
            MenuItemMng_RelativeData_Add(                                                          \
                &befor_arrange,                                                                    \
                &pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].anim_arrange,     \
                &pMenuItemMng->pMenuItemParam->anim_arrange,                                       \
                *(unsigned int *)&pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id]  \
                     .menu_ctrl_anim_flag);                                                        \
            if (pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].next_anim_id !=    \
                -1)                                                                                \
            {                                                                                      \
                MenuItemMng_RelativeData_Add(                                                      \
                    &after_arrange,                                                                \
                    &pMenuItemMng                                                                  \
                         ->pAnimList[pMenuItemMng                                                  \
                                         ->pAnimList[pMenuItemMng->MenuItemData.now_anim_id]       \
                                         .next_anim_id]                                            \
                         .anim_arrange,                                                            \
                    &pMenuItemMng->pMenuItemParam->anim_arrange,                                   \
                    *(unsigned int *)&pMenuItemMng                                                 \
                         ->pAnimList[pMenuItemMng                                                  \
                                         ->pAnimList[pMenuItemMng->MenuItemData.now_anim_id]       \
                                         .next_anim_id]                                            \
                         .menu_ctrl_anim_flag);                                                    \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                after_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;                        \
            }                                                                                      \
            ratio = pow((float)pMenuItemMng->MenuItemData.now_frame /                              \
                            (float)pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id] \
                                .frame_num,                                                        \
                        pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].rate);     \
            LerpArrange(&pMenuItemMng->MenuItemData.anim_arrange, &befor_arrange, &after_arrange,  \
                        ratio);                                                                    \
            pMenuItemMng->MenuItemData.now_frame++;                                                \
            if (pMenuItemMng->MenuItemData.now_frame >=                                            \
                pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].frame_num)         \
            {                                                                                      \
                pMenuItemMng->MenuItemData.now_frame = -1;                                         \
            }                                                                                      \
        }                                                                                          \
    }

/* derived name: once the animation has ended, play it again, or the one after it */
#define NEXT_ITEM_ANIM()                                                                           \
    if (pMenuItemMng->MenuItemData.now_anim_id >= 0)                                               \
    {                                                                                              \
        if (pMenuItemMng->MenuItemData.now_frame != -1)                                            \
        {                                                                                          \
            break;                                                                                 \
        }                                                                                          \
        if (pMenuItemMng->MenuItemData.anim_play_counter > 0)                                      \
        {                                                                                          \
            pMenuItemMng->MenuItemData.anim_play_counter--;                                        \
            pMenuItemMng->MenuItemData.now_frame = 0;                                              \
            break;                                                                                 \
        }                                                                                          \
        if (pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].wait_through)          \
        {                                                                                          \
            g_MapFuncTable[pMenuItemMng->MenuItemData.func_id].CheckFunc(                          \
                (union _VARIABLE_UN *)&pMenuItemMng->wait_flag,                                    \
                pMenuItemMng->pMenuItemParam->p_data);                                             \
            if (!pMenuItemMng->wait_flag.through)                                                  \
            {                                                                                      \
                pMenuItemMng->MenuItemData.now_anim_id = -2;                                       \
                pItemGS->get_through = 1;                                                          \
            }                                                                                      \
        }                                                                                          \
        if (pMenuItemMng->MenuItemData.now_anim_id != -2 &&                                        \
            pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].next_anim_id != -1)    \
        {                                                                                          \
            pMenuItemMng->MenuItemData.now_anim_id =                                               \
                pMenuItemMng->pAnimList[pMenuItemMng->MenuItemData.now_anim_id].next_anim_id;      \
            pMenuItemMng->MenuItemData.now_frame = 0;                                              \
            break;                                                                                 \
        }                                                                                          \
    }

int MenuItemMng_Update(struct _MENU_ITEM_MNG_ST *pMenuItemMng,
                       struct _MENU_ITEM_GET_SET_DATA_ST *pItemGS)
{
    enum _MENU_ITEM_STATE_EN tmp_next;

    if (!pMenuItemMng) { return 0; }
    if (!pItemGS) { return 0; }

    if (MngState_UpdateExeCheck(&pMenuItemMng->mng_state) != 1) { return 0; }






    tmp_next = pMenuItemMng->state;
    pItemGS->get_old_state = pMenuItemMng->state;
    while (1)
    {

        switch (pMenuItemMng->state)
        {
        case MENU_ITEM_MNG__MENU_ITEM_STATE__NONE:
            tmp_next++;




            pMenuItemMng->MenuItemData.anim_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;

            NEXT_STATE();







        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT:
            tmp_next++;
            ORDER_NEXT_STATE();

            pMenuItemMng->goto_id = 0;

            NEXT_STATE();





        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_START_IN:
            tmp_next++;

            pMenuItemMng->MenuItemData.anim_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;
            pMenuItemMng->MenuItemData.now_frame = -1;

            EXE_ITEM_FUNC(start_func_id);


            SetItemAnim(pMenuItemMng, pMenuItemMng->pMenuItemParam->start_anim_id,
                        pMenuItemMng->pMenuItemParam->start_anim_play_num);

            ORDER_NEXT_STATE();

            NEXT_STATE();

            Menu_SND_Play2D(pMenuItemMng->pMenuItemParam->select_se_id, 100, 0);



        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_START:
            tmp_next++;



            UPDATE_ITEM_ANIM();


            NEXT_ITEM_ANIM();


            ORDER_NEXT_STATE();

            NEXT_STATE();



        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_START_OUT:
            tmp_next++;


            ORDER_NEXT_STATE();

            NEXT_STATE();





        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_WAIT_IN:
            tmp_next++;

            pMenuItemMng->MenuItemData.anim_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;
            pMenuItemMng->MenuItemData.now_frame = -1;

            EXE_ITEM_FUNC(wait_func_id);


            if (pMenuItemMng->MenuItemData.now_anim_id != -2) {
                SetItemAnim(pMenuItemMng, pMenuItemMng->pMenuItemParam->wait_anim_id,
                            pMenuItemMng->pMenuItemParam->wait_anim_play_num);
            }
            ORDER_NEXT_STATE();

            NEXT_STATE();



        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_WAIT:
            tmp_next++;




            UPDATE_ITEM_ANIM();


            if (pMenuItemMng->state == pMenuItemMng->state_order) { NEXT_ITEM_ANIM(); }


            if (pMenuItemMng->MenuItemData.now_anim_id == -2)
            { ORDER_NEXT_STATE(); }

            NEXT_STATE();



        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_WAIT_OUT:
            tmp_next++;


            ORDER_NEXT_STATE();

            NEXT_STATE();





        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END_IN:
            tmp_next++;

            pMenuItemMng->MenuItemData.anim_arrange = pMenuItemMng->pMenuItemParam->anim_arrange;
            pMenuItemMng->MenuItemData.now_frame = -1;

            EXE_ITEM_FUNC(end_func_id);


            SetItemAnim(pMenuItemMng, pMenuItemMng->pMenuItemParam->end_anim_id,
                        pMenuItemMng->pMenuItemParam->end_anim_play_num);

            ORDER_NEXT_STATE();

            NEXT_STATE();



        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END:
            tmp_next++;


            UPDATE_ITEM_ANIM();


            NEXT_ITEM_ANIM();


            ORDER_NEXT_STATE();

            NEXT_STATE();



        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END_OUT:
            tmp_next++;


            ORDER_NEXT_STATE();

            NEXT_STATE();

        case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_TERMINATE:
            tmp_next = MENU_ITEM_MNG__MENU_ITEM_STATE__NONE;






            ORDER_NEXT_STATE();

            pItemGS->get_goto = pMenuItemMng->goto_id;

            NEXT_STATE(); continue;
        }
        break;
    }










    pMenuItemMng->MenuItemData.tex_u = pMenuItemMng->pMenuItemParam->tex_u;
    pMenuItemMng->MenuItemData.tex_v = pMenuItemMng->pMenuItemParam->tex_v;
    pMenuItemMng->MenuItemData.tex_w = pMenuItemMng->pMenuItemParam->tex_w;
    pMenuItemMng->MenuItemData.tex_h = pMenuItemMng->pMenuItemParam->tex_h;
    switch (pMenuItemMng->pMenuItemParam->tex_anim_type)
    {
    case 1:
    case 2: {
        int tmp_tex_anim_x;
        int tmp_tex_anim_y;
        pMenuItemMng->MenuItemData.now_tex_anim_counter++;

        if (pMenuItemMng->MenuItemData.now_tex_anim_counter >= pMenuItemMng->pMenuItemParam->tex_anim_x * pMenuItemMng->pMenuItemParam->tex_anim_y) { pMenuItemMng->MenuItemData.now_tex_anim_counter = 0; }
        if (pMenuItemMng->pMenuItemParam->tex_anim_type == 1)
        {
            if (pMenuItemMng->pMenuItemParam->tex_anim_x == 0)
            {
                tmp_tex_anim_y = 1;
                tmp_tex_anim_x = 1; }
            else
            {
                tmp_tex_anim_x = pMenuItemMng->MenuItemData.now_tex_anim_counter % pMenuItemMng->pMenuItemParam->tex_anim_x;
                tmp_tex_anim_y = pMenuItemMng->MenuItemData.now_tex_anim_counter / pMenuItemMng->pMenuItemParam->tex_anim_x;
            }
        }
        else if (pMenuItemMng->pMenuItemParam->tex_anim_type == 2)
        {
            if (pMenuItemMng->pMenuItemParam->tex_anim_x == 0)
            {
                tmp_tex_anim_y = 1;
                tmp_tex_anim_x = 1; }
            else
            {
                tmp_tex_anim_x = pMenuItemMng->MenuItemData.now_tex_anim_counter % pMenuItemMng->pMenuItemParam->tex_anim_x;
                tmp_tex_anim_y = pMenuItemMng->MenuItemData.now_tex_anim_counter % pMenuItemMng->pMenuItemParam->tex_anim_y;
            }
        }

        pMenuItemMng->MenuItemData.tex_u = pMenuItemMng->pMenuItemParam->tex_u + (float)tmp_tex_anim_x / (float)pMenuItemMng->pMenuItemParam->tex_anim_x;
        pMenuItemMng->MenuItemData.tex_v =
            pMenuItemMng->pMenuItemParam->tex_v +
            (float)tmp_tex_anim_y / (float)pMenuItemMng->pMenuItemParam->tex_anim_y;

        break;
    }
    }



    pItemGS->get_state = pMenuItemMng->state;

    return 1;

}














































static int MenuItemMng_RelativeData_Add(struct _MENU_ITEM_ANIM_ARRANGE_ST *pOut,
                                        struct _MENU_ITEM_ANIM_ARRANGE_ST *pParamA,
                                        struct _MENU_ITEM_ANIM_ARRANGE_ST *pParamB,
                                        unsigned int relative_flag_set)
{
    *pOut = *pParamA;
    if (relative_flag_set & 0x1) { pOut->pos_x = pParamA->pos_x + pParamB->pos_x; }
    if (relative_flag_set & 0x2) { pOut->pos_y = pParamA->pos_y + pParamB->pos_y; }
    if (relative_flag_set & 0x4) { pOut->size_w = pParamA->size_w + pParamB->size_w; }
    if (relative_flag_set & 0x8) { pOut->size_h = pParamA->size_h + pParamB->size_h; }
    if (relative_flag_set & 0x10) { pOut->col_r = pParamA->col_r + pParamB->col_r; }
    if (relative_flag_set & 0x20) { pOut->col_g = pParamA->col_g + pParamB->col_g; }
    if (relative_flag_set & 0x40) { pOut->col_b = pParamA->col_b + pParamB->col_b; }
    if (relative_flag_set & 0x80) { pOut->col_a = pParamA->col_a + pParamB->col_a; }
    return 1;
}

static unsigned int *
MenuItemMng_MakeSpritePacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket,
                                   enum _MENU_ITEM__RENDER_BREND__TYPE_EN blend_type,
                                   int load_vram_on);








































































int MenuItemMng_Draw(struct _MENU_ITEM_MNG_ST *pMenuItemMng, int tex_load_on, float p_size,
                     float p_colR, float p_colG, float p_colB, float p_colA)
{ struct _MENU_ITEM_PARAM_ST *pItemP; struct _MENU_ITEM_DATA_ST *pItemD; int item_id; SPRITE SpTest; sceVu0IVECTOR col; int offset_pos_x, offset_pos_y; float offset_size_x, offset_size_y; unsigned short tex_id; struct _MENU_ITEM_ANIM_ARRANGE_ST DrawArrangeData; int tex_ok; int posX; int posY; int sizeX;
    int sizeY;
    int gray_texture_on;
    if (!pMenuItemMng) { return 0; }

    if (MngState_DrawExeCheck(&pMenuItemMng->mng_state) != 1) { return 1; }



    pItemP = pMenuItemMng->pMenuItemParam;
    pItemD = &pMenuItemMng->MenuItemData;




    item_id = Menu_GetGetItemId();
    item_id /= 10000; item_id %= 10;
    if (KnMenuMng_CheckCtrlPlay(7, 0) && pItemP->id == 11 && item_id == 3) { goto END; }
    if (KnMenuMng_CheckCtrlPlay(7, 0) && pItemP->id == 27 && item_id != 3) { goto END; }
    if (pItemP->special_proc_type == 4 && pItemP->data_type == 3 &&
        pItemP->p_data != pMenuItemMng->MenuItemData.variable._s32)
    {
        goto END;
    }





    offset_pos_y = offset_pos_x = 0;
    offset_size_y = offset_size_x = 1.0f;
    tex_id = 0;
    DrawArrangeData = pItemD->anim_arrange;


    gray_texture_on = 0;


    if (pItemD->force_anim_id >= 0)
    {
        struct _MENU_ITEM_ANIM_ARRANGE_ST tmpArrange;
        MenuItemMng_RelativeData_Add(
            &tmpArrange, &pMenuItemMng->pAnimList[pItemD->force_anim_id].anim_arrange,
            &pItemP->anim_arrange,
            *(unsigned int *)&pMenuItemMng->pAnimList[pItemD->force_anim_id].menu_ctrl_anim_flag);



        LerpArrange(&DrawArrangeData, &tmpArrange, &pItemP->anim_arrange, pItemD->force_anim_ratio);






    }


    if (pItemP->special_proc_type == 5 && pItemP->data_type == 9)
    {

        offset_pos_x += (float)(pItemP->p_data % 1000000 / 1000) * pMenuItemMng->MenuItemData.variable._f32;
        if (pItemP->p_data / 1000000 % 10 % 2 == 1) { offset_pos_x = -offset_pos_x; }
        offset_pos_y += (float)(pItemP->p_data % 1000) * pMenuItemMng->MenuItemData.variable._f32;
        if (pItemP->p_data / 1000000 % 10 >= 2) { offset_pos_y = -offset_pos_y; }
    }

    if (pItemP->special_proc_type == 6 && pItemP->data_type == 9)
    {

        offset_size_x = (float)(pItemP->p_data % 1000000 / 1000) * pMenuItemMng->MenuItemData.variable._f32;
        if (pItemP->p_data / 1000000 % 10 % 2 == 1) { offset_size_x *= -1.0f; }
        offset_size_y = (float)(pItemP->p_data % 1000) * pMenuItemMng->MenuItemData.variable._f32;
        if (pItemP->p_data / 1000000 % 10 >= 2) { offset_size_y *= -1.0f; }
        if (pItemP->p_data % 1000 == 0) { offset_size_y = 1.0f; }
    }


    col[0] = (float)DrawArrangeData.col_r * (pItemP->mip_gene_flag.use_ctrl_arg_data ? p_colR : 1.0f);
    col[1] = (float)DrawArrangeData.col_g * (pItemP->mip_gene_flag.use_ctrl_arg_data ? p_colG : 1.0f);
    col[2] = (float)DrawArrangeData.col_b * (pItemP->mip_gene_flag.use_ctrl_arg_data ? p_colB : 1.0f);
    col[3] =
        (float)DrawArrangeData.col_a * (pItemP->mip_gene_flag.use_ctrl_arg_data ? p_colA : 1.0f);


    posX = 0.5f + 0.8f * ((float)offset_pos_x + ((float)DrawArrangeData.pos_x + (float)*pMenuItemMng->pParentPosX * p_size) - 320.0f);
    posY = 0.5f + ((float)offset_pos_y +
                   ((float)DrawArrangeData.pos_y + (float)*pMenuItemMng->pParentPosY * p_size) - 224.0f);
    if (pItemP->size_def_on)
    {
        sizeX = p_size * ((float)DrawArrangeData.size_w * offset_size_x);
        sizeY = p_size * ((float)DrawArrangeData.size_h * offset_size_y);
    }
    else
    {
        sizeX = 0.5f + 0.8f * (p_size * ((float)DrawArrangeData.size_w * offset_size_x));
        sizeY = 0.5f + p_size * ((float)DrawArrangeData.size_h * offset_size_y);
    }
    pMenuItemMng->old_draw_pos[0] = (0.5f + ((float)posX + (float)sizeX / 2.0f)) / 256.0f;
    pMenuItemMng->old_draw_pos[1] = (0.5f + ((float)posY + (float)sizeY / 2.0f)) / 224.0f;



    if (pItemP->item_type == 1)
    {

        if (pItemP->special_proc_type == 3)
        {
            tex_id = pMenuItemMng->MenuItemData.variable._u16 & 0x7FFF;
            gray_texture_on = (pMenuItemMng->MenuItemData.variable._u16 & 0x8000) != 0;
            tex_ok = 1;
        }
        else
        {
            if (pMenuItemMng->pTexIdList[pItemP->tex_index_id] >= 0)
            {
                tex_id = pMenuItemMng->pTexIdList[pItemP->tex_index_id];
                tex_ok = 1;
            }

            else
            {
                tex_ok = 0;
            }

        }

        if (tex_ok == 1) {
            TEX_MNG *lpTexMng;
            if (gray_texture_on)
            {
                col[0] /= 4; col[1] /= 4; col[2] /= 4;
            }

            SetSprite(&SpTest, posX, posY, sizeX, sizeY, col, tex_id, 0);
            lpTexMng = NULL;











            if (tex_id >= 0)
            {
                lpTexMng = GetTexMngByID(tex_id);
            }

            if (lpTexMng)
            {

                int texW = 1 << lpTexMng->lpTm2->tex0.TW;
                int texH = 1 << lpTexMng->lpTm2->tex0.TH; int i;
                SpTest.tex0 = lpTexMng->lpTm2->tex0;
                SpTest.tex1 = lpTexMng->lpTm2->tex1;

                SpTest.Fst = 0;
                if (!SpTest.Fst) {
                    SpTest.uv[0][0] = (int)(pItemD->tex_u * (float)texW) << 4;
                    SpTest.uv[0][1] = (int)(pItemD->tex_v * (float)texH) << 4;
                    SpTest.uv[1][0] = ((int)(pItemD->tex_u * (float)texW) + (int)(pMenuItemMng->MenuItemData.tex_w * (float)texW)) << 4;
                    SpTest.uv[1][1] = (int)(pItemD->tex_v * (float)texH) << 4;
                    SpTest.uv[2][0] = (int)(pItemD->tex_u * (float)texW) << 4;
                    SpTest.uv[2][1] = ((int)(pItemD->tex_v * (float)texH) + (int)(pMenuItemMng->MenuItemData.tex_h * (float)texH)) << 4;
                    SpTest.uv[3][0] = ((int)(pItemD->tex_u * (float)texW) + (int)(pMenuItemMng->MenuItemData.tex_w * (float)texW)) << 4;
                    SpTest.uv[3][1] = ((int)(pItemD->tex_v * (float)texH) + (int)(pMenuItemMng->MenuItemData.tex_h * (float)texH)) << 4;
                }
                else {
                    SpTest.st[0][0] = 0.0f;
                    SpTest.st[0][1] = 0.0f;
                    SpTest.st[0][2] = 1.0f;
                    SpTest.st[1][0] = 1.0f;
                    SpTest.st[1][1] = 0.0f;
                    SpTest.st[1][2] = 1.0f;
                    SpTest.st[2][0] = 0.0f;
                    SpTest.st[2][1] = 1.0f;
                    SpTest.st[2][2] = 1.0f;
                    SpTest.st[3][0] = 1.0f;
                    SpTest.st[3][1] = 1.0f;
                    SpTest.st[3][2] = 1.0f;
                }
                for (i = 0; i < pItemP->tex_uv_rrot_num; i++)
                {
                    int aVer[4][2]; /* derived name */
                    aVer[0][0] = SpTest.ver[0][0];
                    aVer[0][1] = SpTest.ver[0][1];
                    aVer[1][0] = SpTest.ver[1][0];
                    aVer[1][1] = SpTest.ver[1][1];
                    aVer[2][0] = SpTest.ver[2][0];
                    aVer[2][1] = SpTest.ver[2][1];
                    aVer[3][0] = SpTest.ver[3][0];
                    aVer[3][1] = SpTest.ver[3][1];

                    SpTest.ver[0][0] = aVer[1][0];
                    SpTest.ver[0][1] = aVer[1][1];
                    SpTest.ver[1][0] = aVer[3][0];
                    SpTest.ver[1][1] = aVer[3][1];
                    SpTest.ver[2][0] = aVer[0][0];
                    SpTest.ver[2][1] = aVer[0][1];
                    SpTest.ver[3][0] = aVer[2][0];
                    SpTest.ver[3][1] = aVer[2][1];
                }
                if (pItemP->tex_uv_rl_symmetry == 1)
                {
                    int aUv[4][2]; /* derived name */
                    aUv[0][0] = SpTest.uv[0][0];
                    aUv[0][1] = SpTest.uv[0][1];
                    aUv[1][0] = SpTest.uv[1][0];
                    aUv[1][1] = SpTest.uv[1][1];
                    aUv[2][0] = SpTest.uv[2][0];
                    aUv[2][1] = SpTest.uv[2][1];
                    aUv[3][0] = SpTest.uv[3][0];
                    aUv[3][1] = SpTest.uv[3][1];

                    SpTest.uv[0][0] = aUv[1][0];
                    SpTest.uv[0][1] = aUv[1][1];
                    SpTest.uv[1][0] = aUv[0][0];
                    SpTest.uv[1][1] = aUv[0][1];
                    SpTest.uv[2][0] = aUv[3][0];
                    SpTest.uv[2][1] = aUv[3][1];
                    SpTest.uv[3][0] = aUv[2][0];
                    SpTest.uv[3][1] = aUv[2][1];
                }
                {
                    extern unsigned int *lpMdlPacketMem;




                    unsigned int *lpPacket = MenuItemMng_MakeSpritePacketUseSpr(&SpTest, lpMdlPacketMem, pItemP->blend_type, 1);
                    lpMdlPacketMem = lpPacket;
                }
                {

                    int bokasi_num = pItemP->bokasi_data / 10000 % 10;
                    int bokasi_offset = pItemP->bokasi_data / 1000 % 10;
                    int bokasi_alpha = pItemP->bokasi_data % 1000;
                    int b;
                    SPRITE Sprite;
                    memcpy(&Sprite, &SpTest, sizeof(SPRITE));
                    for (b = 0; b < bokasi_num * 2 + 1; b++)
                    {
                        extern unsigned int *lpMdlPacketMem;
                        unsigned int *lpPacket = lpMdlPacketMem;
                        int offset = 0;
                        int col = 0;
                        if (bokasi_num > 0) { offset = bokasi_offset * ((b - 1) % bokasi_num + 1); }
                        if (b > bokasi_num) { offset = -offset; }
                        if (b > 0) { col = bokasi_alpha * (bokasi_num - ((b - 1) % bokasi_num + 1)); }

                        Sprite.ver[0][0] = SpTest.ver[0][0] >> 4 << 4;
                        Sprite.ver[0][1] = ((SpTest.ver[0][1] >> 4) + offset) << 4;
                        Sprite.ver[1][0] = SpTest.ver[1][0] >> 4 << 4;
                        Sprite.ver[1][1] = ((SpTest.ver[1][1] >> 4) + offset) << 4;
                        Sprite.ver[2][0] = SpTest.ver[2][0] >> 4 << 4;
                        Sprite.ver[2][1] = ((SpTest.ver[2][1] >> 4) + offset) << 4;
                        Sprite.ver[3][0] = SpTest.ver[3][0] >> 4 << 4;
                        Sprite.ver[3][1] = ((SpTest.ver[3][1] >> 4) + offset) << 4;
                        Sprite.col[0][3] = col;
                        Sprite.col[1][3] = col;
                        Sprite.col[2][3] = col;
                        Sprite.col[3][3] = col;



                        lpPacket = MenuItemMng_MakeSpritePacketUseSpr(&Sprite, lpPacket, pItemP->blend_type, tex_load_on);
                        lpMdlPacketMem = lpPacket;
                    }
                }
            }
        }
    }










    if (pItemP->item_type == 2)
    {

        FontDrawBegin(0);
        SetFontColorRGBA(0x7F7F7F7F);


        if (pItemP->msg_id > 0)
        {
            unsigned char aMsgBuf[1024] = {0};
            unsigned char aMsgBufTmp[1024] = {0};
            unsigned short *pMsg = (unsigned short *)aMsgBuf;
            unsigned short *pMsgTmp = (unsigned short *)aMsgBufTmp;
            unsigned short *pMsgData;
            FONT_COLOR color;

            color.r = col[0]; color.g = col[1]; color.b = col[2]; color.a = col[3];
            FsFontSetScale(
                0.8f * pItemP->font_scale * (float)pItemP->font_size / 24.0f *
                    ((float)DrawArrangeData.size_w / (float)pItemP->anim_arrange.size_w),
                pItemP->font_scale * (float)pItemP->font_size / 24.0f *
                    ((float)DrawArrangeData.size_h / (float)pItemP->anim_arrange.size_h));

            SetFontColor(color);
            pMsgData = KnMsgMng_GetMsgStr(pItemP->msg_id);
            if (pMsgData) { MsgStrCpy(pMsg, pMsgData); }
            if (pMsgData) { MsgStrCpy(pMsgTmp, pMsgData); }

            if (pItemP->special_proc_type == 2)
            {
                switch (pItemP->data_type) {
                case 1:
                    FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._s8); break;
                case 2: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._s16); break;
                case 3: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._s32); break;
                case 4: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._s64); break;
                case 5: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._u8); break;
                case 6: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._u16); break;
                case 7: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._u32); break;
                case 8: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._u64); break;
                case 9: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._f32); break;
                case 10: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._u128); break;
                case 12: FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._p8); break;
                case 13: if (pMenuItemMng->MenuItemData.variable._pv) { FsFontReplaceText(pMsg, pMsgTmp, pMenuItemMng->MenuItemData.variable._pv); }
                    else { FsFontReplaceText(pMsg, pMsgTmp, ""); }
                    break;
                }
            }
            {



                FONT_COLOR color_black = {0}; color_black.a = color.a;
#ifndef VERSION_JPN
                FsFontSetAlignment(256);
#endif
                if (pItemP->center_flg == 1) {
#ifdef VERSION_JPN
                    struct _FS_FONT_RECT_ST rect; /* derived name */
#else
                    sceVu0FVECTOR rect; /* derived name */
#endif
                    FsFontSetAlignment(160);
                    SetFontColor(color_black);
                    FsFontSetDisableColor();
#ifdef VERSION_JPN
                    rect.left = 2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX;
                    rect.top = 2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY;
                    rect.right = pMenuItemMng->MenuItemData.anim_arrange.size_w + (2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX);
                    rect.bottom = pMenuItemMng->MenuItemData.anim_arrange.size_h + (2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY);
                    FsFontDrawTextInRect(&rect, (unsigned short *)pMsg);
#else
                    rect[0] = 2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX;
                    rect[1] = 2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY;
                    rect[2] = pMenuItemMng->MenuItemData.anim_arrange.size_w + (2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX);
                    rect[3] = pMenuItemMng->MenuItemData.anim_arrange.size_h + (2.0f + pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY);
                    FontPrintInRect(rect[0], rect[1], rect[2], rect[3], (char *)pMsg);
#endif
                    FsFontSetEnableColor();
                    SetFontColor(color);
#ifdef VERSION_JPN
                    rect.left = pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX;
                    rect.top = pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY;
                    rect.right = pMenuItemMng->MenuItemData.anim_arrange.size_w + (pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX);
                    rect.bottom = pMenuItemMng->MenuItemData.anim_arrange.size_h + (pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY);
                    FsFontDrawTextInRect(&rect, (unsigned short *)pMsg);
#else
                    rect[0] = pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX;
                    rect[1] = pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY;
                    rect[2] = pMenuItemMng->MenuItemData.anim_arrange.size_w + (pMenuItemMng->MenuItemData.anim_arrange.pos_x + *pMenuItemMng->pParentPosX);
                    rect[3] = pMenuItemMng->MenuItemData.anim_arrange.size_h + (pMenuItemMng->MenuItemData.anim_arrange.pos_y + *pMenuItemMng->pParentPosY);
                    FontPrintInRect(rect[0], rect[1], rect[2], rect[3], (char *)pMsg);
#endif
                    FsFontSetAlignment(256);
                }
                else
                {
                    SetFontColor(color_black);
                    FsFontSetDisableColor();
#ifdef VERSION_JPN
                    FsFontDrawText(FONT_POS_X(2.0f + (float)(DrawArrangeData.pos_x +
                                                          *pMenuItemMng->pParentPosX)),
                                FONT_POS_Y(2.0f + (float)(DrawArrangeData.pos_y +
                                                          *pMenuItemMng->pParentPosY)),
                                pMsg);
#else
                    FontPrintXY(FONT_POS_X(2.0f + (float)(DrawArrangeData.pos_x +
                                                          *pMenuItemMng->pParentPosX)),
                                FONT_POS_Y(2.0f + (float)(DrawArrangeData.pos_y +
                                                          *pMenuItemMng->pParentPosY)),
                                (char *)pMsg);
#endif

                    FsFontSetEnableColor();
                    SetFontColor(color);
#ifdef VERSION_JPN
                    FsFontDrawText(
                        FONT_POS_X((float)(DrawArrangeData.pos_x + *pMenuItemMng->pParentPosX)),
                        FONT_POS_Y((float)(DrawArrangeData.pos_y + *pMenuItemMng->pParentPosY)),
                        pMsg);
#else
                    FontPrintXY(
                        FONT_POS_X((float)(DrawArrangeData.pos_x + *pMenuItemMng->pParentPosX)),
                        FONT_POS_Y((float)(DrawArrangeData.pos_y + *pMenuItemMng->pParentPosY)),
                        (char *)pMsg);
#endif
                }
            }
        }



        FsFontSetScale(1.0f, 1.0f);
        SetFontColorRGBA(0x7F7F7F7F);
        FontDrawEnd();
    }
END:

    return 1;

}













int MenuItemMng_Delete(struct _MENU_ITEM_MNG_ST *pMenuItemMng)
{
    if (!pMenuItemMng) { return 0; }
















    pMenuItemMng->mng_state.state = 0;
    return 1;

}











void MenuItemMng_MakeAndKickSpritePacket(SPRITE *lpSp,
                                         enum _MENU_ITEM__RENDER_BREND__TYPE_EN blend_type,
                                         int load_vram_on)
{
    static unsigned int DMABuf[192];
    unsigned int *lpPacket = DMABuf; TEX_MNG *lpTexMng;
    int i;
    lpTexMng = GetTexMngByID(lpSp->texID);


    if (lpTexMng)
    {

        if (load_vram_on) { lpPacket = MakeTexPacket(lpPacket, lpTexMng); }



        *lpPacket++ = DMA_CNT(19);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(19);

        *lpPacket++ = 5;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->test;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;

        switch (blend_type)
        {
        case MENU_ITEM__RENDER_BREND_TYPE__ALPHA: *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0); break;
        case MENU_ITEM__RENDER_BREND_TYPE__ADD: *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 2, 0, 1, 0); break;
        case MENU_ITEM__RENDER_BREND_TYPE__SUB: *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 0, 0, 1, 0); break;
        case MENU_ITEM__RENDER_BREND_TYPE__DECAL: *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 2, 2, 0, 0); break;
        default: *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
            break; }
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex1;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex0;
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;




        *lpPacket++ = 4;
        *lpPacket++ = GIF_PRIM(3, 348);
        *lpPacket++ = 0x413;
        *lpPacket++ = 0;

        for (i = 0; i < 4; i++)
        {
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->uv[i];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[i];
            *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[i];
        }

    }
    else { return; }











































    *lpPacket++ = DMA_END(0);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = 0;

    FlushCache(0);
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
    { }


    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (int)DMABuf;
    *D1_CHCR = 0x145;
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
    { }
}

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps a
 * second array of 192 unsigned ints, the type of the DMABuf above, that no function left owns. The
 * place is one of 42 free lines; the name and the use of the array are derived.
 */
unsigned int *MenuItemMng_GetPacketBuf(void) /* derived name */
{
    static unsigned int DMABuf[192];

    return DMABuf;
}


























static unsigned int *
MenuItemMng_MakeSpritePacketUseSpr(SPRITE *lpSp, unsigned int *lpPacket,
                                   enum _MENU_ITEM__RENDER_BREND__TYPE_EN blend_type,
                                   int load_vram_on)
{
    TEX_MNG *lpTexMng;
    int i;
    lpTexMng = GetTexMngByID(lpSp->texID);

    if (!lpSp->bUse) { return lpPacket; }

    if (lpTexMng)
    {

        if (load_vram_on) { lpPacket = MakeTexPacket(lpPacket, lpTexMng); }


        *lpPacket++ = DMA_CNT(19);
        *lpPacket++ = 0;

        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(19);

        *lpPacket++ = 5;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->test;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;


        if (blend_type == MENU_ITEM__RENDER_BREND_TYPE__ALPHA) { *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0); }
        if (blend_type == MENU_ITEM__RENDER_BREND_TYPE__ADD) { *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 2, 0, 1, 0); }
        if (blend_type == MENU_ITEM__RENDER_BREND_TYPE__SUB) { *((unsigned long *)lpPacket)++ = GS_ALPHA(2, 0, 0, 1, 0); }








        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex1;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpSp->tex0;
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;

        if (!lpSp->Fst)
        {

















            *lpPacket++ = 4;
            *lpPacket++ = GIF_PRIM(3, 348);
            *lpPacket++ = 0x413;
            *lpPacket++ = 0;

            for (i = 0; i < 4; i++)
            {
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->uv[i];
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->col[i];
                *((u_long128 *)lpPacket)++ = *(u_long128 *)lpSp->ver[i];
            }
        }
    }



    return lpPacket;
}
