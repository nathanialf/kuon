/*
 * MenuCtrl.c
 *
 * One control of a menu: the items it shows, the cursor among them, and the state it is in.
 */
#include "MenuCtrl.h"
#include "Fade.h"
#include "Memory.h"
#include "Tex.h"
#include "Vram.h"
#include "menu_util.h"
#include "sce/stdio.h"
#include "sce/string.h"

/* The link removed this one: name and type are the debug information's (docs/FINISHING.md, F19). */
struct _MENU_CTRL_MNG_ST g_MenuCtrlMng;

/* derived name: a key pressed while the control takes keys */
#define MENU_KEY_ON(key_type) (pMenuCtrlMng->key_enable && GetKeyState(key_type) == 1)

/* derived name: an item changed state, so the item linked to it does too */
#define LINK_ITEM(item_gs, now_id)                                                                 \
    {                                                                                              \
        int linked_id = pMenuCtrlParam[now_id].linked_item_id;                                     \
        if (linked_id >= 0) {                                                                      \
            if (item_gs.get_state != item_gs.get_old_state) {                                      \
                pMenuCtrlMng->pMenuItemMng[linked_id].link_id = now_id;                            \
            }                                                                                      \
            if (now_id == pMenuCtrlMng->pMenuItemMng[linked_id].link_id) {                         \
                pMenuCtrlMng->pMenuItemMng[linked_id].state_order = item_gs.get_state;             \
            }                                                                                      \
        }                                                                                          \
    }

/* derived name: leave for the control a key leads to, unless the item holds it back */
#define MOVE_CTRL(ctrl_wait, ctrl_move, ctrl_end)                                                  \
    {                                                                                              \
        struct _MENU_ITEM_MNG_ST *pMenuItemMng =                                                   \
            &pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id];                              \
        g_MapFuncTable[pMenuItemMng->MenuItemData.func_id].CheckFunc(                              \
            (union _VARIABLE_UN *)&pMenuItemMng->wait_flag, pMenuItemMng->pMenuItemParam->p_data); \
        if (!pMenuItemMng->wait_flag.ctrl_wait) {                                                  \
            pCtrlGS->get_goto_order = pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move;       \
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].menu_ctrl_param_flag.ctrl_end) {       \
                pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END;              \
            }                                                                                      \
        }                                                                                          \
    }

/* derived name */
#define MENU_FREE(p)                                                                               \
    {                                                                                              \
        MemFree(p);                                                                                \
        p = 0;                                                                                     \
    }

/* derived name: enter the next state when another one is ordered */
#define NEXT_STATE()                                                                               \
    if (pMenuCtrlMng->state == pMenuCtrlMng->state_order) {                                        \
        break;                                                                                     \
    }                                                                                              \
    pMenuCtrlMng->state = tmp_next;

unsigned char *sMenuTexListBuf[8];

/* derived names */
static void SetItemStateOrder(struct _MENU_ITEM_MNG_ST *pMenuItemMng,
                              enum _MENU_ITEM_STATE_EN state_order)
{
    pMenuItemMng->state_order = state_order;
}

int MenuCtrlMng_Initialize(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng)
{
    pMenuCtrlMng->pMenuCtrlFileBuf = 0;
    pMenuCtrlMng->pMenuItemMng = 0;
    pMenuCtrlMng->pTexIdList = 0;
    pMenuCtrlMng->pMenuTexlistBuf = 0;

    return 1;
}

static int MenuCtrlMng_Alloc(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, unsigned char *pPath);

int MenuCtrlMng_Init(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, int file_id, int menu_file_id,
                     unsigned char *pPath)
{
    unsigned char aPath[256];
    struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader;

    if (!pMenuCtrlMng) {
        return 0;
    }

    MngState_Init(&pMenuCtrlMng->mng_state);
    pMenuCtrlMng->file_id = file_id;
    pMenuCtrlMng->menu_file_id = menu_file_id;
    pMenuCtrlMng->now_cursor_id = 0;
    pMenuCtrlMng->force_change_cursor_id = -1;
    pMenuCtrlMng->check_cursor_id = 0;
    pMenuCtrlMng->state = MENU_CTRL_MNG__MENU_CTRL_STATE__NONE;
    pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__NONE;
    pMenuCtrlMng->key_enable = 0;
    pMenuCtrlMng->MenuCtrlData.temp_wait = 0;
    pMenuCtrlMng->MenuCtrlData.get_goto_order = 0;
    pMenuCtrlMng->MenuCtrlData.size = 1.0f;
    pMenuCtrlMng->MenuCtrlData.colR = 1.0f;
    pMenuCtrlMng->MenuCtrlData.colG = 1.0f;
    pMenuCtrlMng->MenuCtrlData.colB = 1.0f;
    pMenuCtrlMng->MenuCtrlData.colA = 1.0f;
    sprintf((char *)aPath, "%s", pPath);

    if (MenuCtrlMng_Alloc(pMenuCtrlMng, aPath) != 1) {
        MenuCtrlMng_Delete(pMenuCtrlMng);
        return 0;
    }

    pMenuCtrlFileHeader = (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
    pMenuCtrlMng->now_cursor_id = pMenuCtrlFileHeader->default_item_id;
    pMenuCtrlMng->check_cursor_id = pMenuCtrlFileHeader->default_item_id;
    if (pMenuCtrlMng->now_cursor_id > pMenuCtrlFileHeader->item_num) {
        MenuCtrlMng_Delete(pMenuCtrlMng);
        return 0;
    }
    SetItemStateOrder(&pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id],
                      MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT);

    pMenuCtrlMng->mng_state.state = 2;

    return 1;
}

static void MenuCtrlMng_Free(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng);

static int ReadCtrlFile(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng); /* derived name */

static int MenuCtrlMng_Alloc(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, unsigned char *pPath)
{
    int i;
    struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader;
    struct _MENU_ITEM_PARAM_ST *pMenuItemParam;
    struct _MENU_CTRL_TEXLIST_PARAM_ST *pMenuCtrlTexlistParam;

    if (!pMenuCtrlMng) {
        return 0;
    }

    MenuCtrlMng_Free(pMenuCtrlMng);

    if (ReadCtrlFile(pMenuCtrlMng) != 1) {
        return 0;
    }
    pMenuCtrlFileHeader = (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
    pMenuItemParam =
        (struct _MENU_ITEM_PARAM_ST *)((struct _MENU_CTRL_PARAM_ST *)(pMenuCtrlFileHeader + 1) +
                                       pMenuCtrlFileHeader->item_num);
    pMenuCtrlTexlistParam =
        (struct _MENU_CTRL_TEXLIST_PARAM_ST
             *)((struct _MENU_CTRL_TEX_PARAM_ST *)((struct _MENU_ITEM_ANIM_ST *)(pMenuItemParam +
                                                                                 pMenuCtrlFileHeader
                                                                                     ->item_num) +
                                                   pMenuCtrlFileHeader->anim_num) +
                pMenuCtrlFileHeader->tex_num);

    if (!(pMenuCtrlMng->pMenuItemMng =
              _MemAlloc(pMenuCtrlFileHeader->item_num * sizeof(struct _MENU_ITEM_MNG_ST)))) {
        return 0;
    }
    if (!(pMenuCtrlMng->pTexIdList = _MemAlloc(pMenuCtrlFileHeader->tex_num * sizeof(int)))) {
        return 0;
    }
    if (!(pMenuCtrlMng->pMenuTexlistBuf =
              _MemAlloc(pMenuCtrlFileHeader->draw_priority_num * sizeof(unsigned char *)))) {
        return 0;
    }

    ResetVramAddr();
    for (i = 0; i < pMenuCtrlFileHeader->draw_priority_num; i++) {
        char aFilename[256] = {0};
        strcat(aFilename, (char *)pMenuCtrlFileHeader->aTexDirName);
        strcat(aFilename, pMenuCtrlTexlistParam[i].aFilename);
        pMenuCtrlMng->pMenuTexlistBuf[i] = 0;
        if (pMenuCtrlTexlistParam[i].menu_ctrl_texlist_param_flag.read_list_on) {
            if (!sMenuTexListBuf[i]) {
                MenuReadFile(&sMenuTexListBuf[i], aFilename);
            }
        }
    }

    for (i = 0; i < pMenuCtrlFileHeader->item_num; i++) {
        MenuItemMng_Initialize(&pMenuCtrlMng->pMenuItemMng[i]);
        if (!MenuItemMng_Init(
                &pMenuCtrlMng->pMenuItemMng[i], &pMenuItemParam[i], &pMenuCtrlFileHeader->pos_x,
                &pMenuCtrlFileHeader->pos_y, &pMenuCtrlFileHeader->anim_num,
                (struct _MENU_ITEM_ANIM_ST *)&pMenuItemParam[pMenuCtrlFileHeader->item_num],
                pMenuCtrlMng->pTexIdList)) {
            return 0;
        }
    }

    return 1;
}

static int ReadCtrlFile(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng) /* derived name */
{
    char aFile[256];

    MENU_FREE(pMenuCtrlMng->pMenuCtrlFileBuf);
    sprintf(aFile, "ctrl%02d%02d.mnc", pMenuCtrlMng->menu_file_id, pMenuCtrlMng->file_id);

    return MenuReadFile(&pMenuCtrlMng->pMenuCtrlFileBuf, aFile) == 1;
}

static void MenuCtrlMng_Free(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng)
{
    int i;
    struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader;

    if (!pMenuCtrlMng) {
        return;
    }

    if (pMenuCtrlMng->pMenuCtrlFileBuf) {
        pMenuCtrlFileHeader = (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        if (pMenuCtrlMng->pMenuTexlistBuf) {
            for (i = 0; i < pMenuCtrlFileHeader->draw_priority_num; i++) {
                FreeTexList(pMenuCtrlMng->pMenuTexlistBuf[i]);
                MENU_FREE(pMenuCtrlMng->pMenuTexlistBuf[i]);
            }
        }
        for (i = 0; i < 8; i++) {
            FreeTexList(sMenuTexListBuf[i]);
            MENU_FREE(sMenuTexListBuf[i]);
        }
        for (i = 0;
             i < ((struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf)->item_num;
             i++) {
            MenuItemMng_Delete(&pMenuCtrlMng->pMenuItemMng[i]);
        }
    }
    MENU_FREE(pMenuCtrlMng->pMenuItemMng);
    pMenuCtrlMng->pMenuCtrlFileBuf = 0;
    MENU_FREE(pMenuCtrlMng->pTexIdList);
    MENU_FREE(pMenuCtrlMng->pMenuTexlistBuf);
}

int MenuCtrlMng_GetTexId(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng)
{
    int i;
    struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader;
    struct _MENU_CTRL_TEX_PARAM_ST *pMenuCtrlTexParam;
    TEX_MNG *pTexMng;

    if (!pMenuCtrlMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuCtrlMng->mng_state) != 1) {
        return 0;
    }

    pMenuCtrlFileHeader = (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
    pMenuCtrlTexParam =
        (struct _MENU_CTRL_TEX_PARAM_ST
             *)((struct _MENU_ITEM_ANIM_ST
                     *)((struct _MENU_ITEM_PARAM_ST
                             *)((struct _MENU_CTRL_PARAM_ST *)(pMenuCtrlFileHeader + 1) +
                                pMenuCtrlFileHeader->item_num) +
                        pMenuCtrlFileHeader->item_num) +
                pMenuCtrlFileHeader->anim_num);
    for (i = 0; i < pMenuCtrlFileHeader->tex_num; i++) {
        pTexMng = GetTexMngByBaseName(sMenuTexListBuf[pMenuCtrlTexParam[i].draw_priority],
                                      pMenuCtrlTexParam[i].aFilename);
        if (pTexMng) {
            pMenuCtrlMng->pTexIdList[i] = pTexMng->id;
        } else {
            pMenuCtrlMng->pTexIdList[i] = -1;
        }
    }

    return 1;
}

static int InitItemGS(struct _MENU_ITEM_GET_SET_DATA_ST *pItemGS) /* derived name */
{
    if (pItemGS == 0) {
        return 0;
    }

    pItemGS->get_state = MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_DUMMY;
    pItemGS->get_goto = 0;
    pItemGS->get_through = 0;

    return 1;
}

static int MenuCtrlMng_Update_ExeWaitFunc(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng,
                                          struct _MENU_CTRL_GET_SET_DATA_ST *pCtrlGS);

int MenuCtrlMng_Update(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng,
                       struct _MENU_CTRL_GET_SET_DATA_ST *pCtrlGS, int key_enable)
{
    int i;
    struct _MENU_ITEM_GET_SET_DATA_ST ItemGS;
    struct _MENU_ITEM_GET_SET_DATA_ST ItemGS_dmy;
    enum _MENU_CTRL_STATE_EN tmp_next;

    if (!pMenuCtrlMng) {
        return 0;
    }
    if (!pCtrlGS) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuCtrlMng->mng_state) != 1) {
        return 0;
    }

    tmp_next = pMenuCtrlMng->state;
    {
        struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader =
            (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        struct _MENU_CTRL_PARAM_ST *pMenuCtrlParam =
            (struct _MENU_CTRL_PARAM_ST *)((unsigned char *)pMenuCtrlFileHeader +
                                           pMenuCtrlFileHeader->data_offset);

        pMenuCtrlMng->key_enable = key_enable;
        if (pMenuCtrlMng->state == MENU_CTRL_MNG__MENU_CTRL_STATE__NONE &&
            pMenuCtrlMng->state_order == MENU_CTRL_MNG__MENU_CTRL_STATE__NONE) {
            return 1;
        }

        if (pMenuCtrlMng->state == MENU_CTRL_MNG__MENU_CTRL_STATE__NONE) {
            Menu_SetNoSndOff(1);
        }

        if (!InitItemGS(&ItemGS)) {
            return 0;
        }
        if (!MenuItemMng_Update(&pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id],
                                &ItemGS)) {
            return 0;
        }
        LINK_ITEM(ItemGS, pMenuCtrlMng->now_cursor_id);

        if (!InitItemGS(&ItemGS_dmy)) {
            return 0;
        }
        for (i = 0; i < pMenuCtrlFileHeader->item_num; i++) {
            if (i != pMenuCtrlMng->now_cursor_id) {
                if (!MenuItemMng_Update(&pMenuCtrlMng->pMenuItemMng[i], &ItemGS_dmy)) {
                    return 0;
                }
                LINK_ITEM(ItemGS_dmy, i);
            }
        }

        if (pMenuCtrlMng->state == MENU_CTRL_MNG__MENU_CTRL_STATE__NONE) {
            Menu_SetNoSndOff(0);
        }

        for (i = 0; i < pMenuCtrlFileHeader->item_num; i++) {
            if (pMenuCtrlMng->pMenuItemMng[i].pMenuItemParam->set_item_data_on == 1) {
                union _VARIABLE_UN variable;
                variable._pv = &pMenuCtrlMng->pMenuItemMng[i].MenuItemData;
                g_MapFuncTable[pMenuCtrlMng->pMenuItemMng[i].MenuItemData.func_id].EvrfrmFunc(
                    &variable, pMenuCtrlMng->pMenuItemMng[i].pMenuItemParam->p_data);
            } else {
                g_MapFuncTable[pMenuCtrlMng->pMenuItemMng[i].MenuItemData.func_id].EvrfrmFunc(
                    &pMenuCtrlMng->pMenuItemMng[i].MenuItemData.variable,
                    pMenuCtrlMng->pMenuItemMng[i].pMenuItemParam->p_data);
            }
        }
    }

    while (1) {
        struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader =
            (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        struct _MENU_CTRL_PARAM_ST *pMenuCtrlParam =
            (struct _MENU_CTRL_PARAM_ST *)((unsigned char *)pMenuCtrlFileHeader +
                                           pMenuCtrlFileHeader->data_offset);
        switch (pMenuCtrlMng->state) {
        case MENU_CTRL_MNG__MENU_CTRL_STATE__NONE:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);
            pMenuCtrlMng->MenuCtrlData.colA = 0.0f;

            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_INIT:
            tmp_next++;
            if (pMenuCtrlFileHeader->system_fade_in_time > 0) {
                SetFadeMng(11, (int[4]){0, 0, 0, 0}, pMenuCtrlFileHeader->system_fade_in_time, NULL,
                           NULL, 0, 0);
            }
            Memu_CtrlFunc(0, pMenuCtrlMng->state);
            pMenuCtrlMng->MenuCtrlData.colA = 0.0f;

            {
                int store_key_enable = pMenuCtrlMng->key_enable;
                int store_snd_off = Menu_GetNoSndOff();
                Menu_SetNoSndOff(1);
                pMenuCtrlMng->key_enable = 0;
                for (i = 0; i < 10; i++) {
                    MenuCtrlMng_Update_ExeWaitFunc(pMenuCtrlMng, pCtrlGS);
                }
                pMenuCtrlMng->key_enable = store_key_enable;
                Menu_SetNoSndOff(store_snd_off);
            }

            if (pMenuCtrlFileHeader->restart_default_item_id_on) {
                for (i = 0; i < pMenuCtrlFileHeader->item_num; i++) {
                    pMenuCtrlMng->pMenuItemMng[i].state = MENU_ITEM_MNG__MENU_ITEM_STATE__NONE;
                    pMenuCtrlMng->pMenuItemMng[i].state_order =
                        MENU_ITEM_MNG__MENU_ITEM_STATE__NONE;
                }
                pMenuCtrlMng->pMenuItemMng[pMenuCtrlFileHeader->default_item_id].state =
                    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT;
                pMenuCtrlMng->pMenuItemMng[pMenuCtrlFileHeader->default_item_id].state_order =
                    MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT;
                pMenuCtrlMng->now_cursor_id = pMenuCtrlFileHeader->default_item_id;
            }

            if (pMenuCtrlMng->state == pMenuCtrlMng->state_order) {
                pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START;
            }
            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START_INIT:
            tmp_next++;
            pMenuCtrlMng->MenuCtrlData.colA = 1.0f;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            pMenuCtrlMng->MenuCtrlData.cloth_wait = pMenuCtrlFileHeader->cloth_wait_time_init;
            pMenuCtrlMng->MenuCtrlData.temp_wait = pMenuCtrlFileHeader->ctrl_init_time;
            NEXT_STATE();
            Menu_SND_Play2D(pMenuCtrlFileHeader->init_se_id, 100, 0);
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            if (pMenuCtrlMng->MenuCtrlData.temp_wait > 0) {
                pMenuCtrlMng->MenuCtrlData.temp_wait--;
                if (pMenuCtrlFileHeader->alpha_fade_on == 1) {
                    pMenuCtrlMng->MenuCtrlData.colA =
                        (float)(pMenuCtrlFileHeader->ctrl_init_time -
                                pMenuCtrlMng->MenuCtrlData.temp_wait) /
                        (float)pMenuCtrlFileHeader->ctrl_init_time;
                }
                break;
            }
            if (pMenuCtrlMng->MenuCtrlData.cloth_wait) {
                pMenuCtrlMng->MenuCtrlData.cloth_wait--;
                break;
            }

            if (pMenuCtrlMng->state == pMenuCtrlMng->state_order) {
                pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT;
            }
            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START_TERMINATE:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT_INIT:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);
            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].menu_ctrl_param_flag.check_cursol_on) {
                pMenuCtrlMng->check_cursor_id = pMenuCtrlMng->now_cursor_id;
            }

            MenuCtrlMng_Update_ExeWaitFunc(pMenuCtrlMng, pCtrlGS);

            if (ItemGS.get_goto == 0) {
                if (ItemGS.get_through) {
                    switch (ItemGS.get_state) {
                    case MENU_ITEM_MNG__MENU_ITEM_STATE__NONE:
                        if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                .item_state_none_change_type == 1) {
                            pMenuCtrlMng->now_cursor_id =
                                pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                    .item_state_none_change_id;
                            SetItemStateOrder(
                                &pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id],
                                MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT);
                        }
                        if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                .item_state_none_change_type == 2) {
                            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                    .item_state_none_change_id == 1) {
                                MOVE_CTRL(ctrl_decide, ctrl_move_decide, decide_end);
                            }
                            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                    .item_state_none_change_id == 2) {
                                MOVE_CTRL(ctrl_cancel, ctrl_move_cancel, cancel_end);
                            }
                        }
                        break;
                    case MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_END:
                        if (pMenuCtrlParam->item_state_end_change_type == 1) {
                            pMenuCtrlMng->now_cursor_id =
                                pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                    .item_state_end_change_id;
                            SetItemStateOrder(
                                &pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id],
                                MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT);
                        }
                        if (pMenuCtrlParam->item_state_end_change_type == 2) {
                            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                    .item_state_none_change_id == 1) {
                                MOVE_CTRL(ctrl_decide, ctrl_move_decide, decide_end);
                            }
                            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                                    .item_state_none_change_id == 2) {
                                MOVE_CTRL(ctrl_cancel, ctrl_move_cancel, cancel_end);
                            }
                        }
                        break;
                    }
                }
            }

            pMenuCtrlMng->MenuCtrlData.get_goto_order = pCtrlGS->get_goto_order;

            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT_TERMINATE:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_INIT:
            tmp_next++;
            Memu_CtrlFunc((union _VARIABLE_UN *)&pCtrlGS->get_goto_order, pMenuCtrlMng->state);

            pMenuCtrlMng->MenuCtrlData.cloth_wait = pMenuCtrlFileHeader->cloth_wait_time_end;
            pMenuCtrlMng->MenuCtrlData.temp_wait = pMenuCtrlFileHeader->ctrl_end_time;
            if (pMenuCtrlMng->MenuCtrlData.cloth_wait == 0 &&
                pMenuCtrlFileHeader->system_fade_out_time > 0) {
                SetFadeMng(9, (int[4]){0, 0, 0, 0}, pMenuCtrlFileHeader->system_fade_out_time, NULL,
                           NULL, 0, 0);
            }
            NEXT_STATE();
            Menu_SND_Play2D(pMenuCtrlFileHeader->end_se_id, 100, 0);
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END:
            tmp_next++;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            if (pMenuCtrlMng->MenuCtrlData.cloth_wait > 0) {
                pMenuCtrlMng->MenuCtrlData.cloth_wait--;
                break;
            }
            if (pMenuCtrlMng->MenuCtrlData.cloth_wait == 0) {
                if (pMenuCtrlFileHeader->system_fade_out_time > 0) {
                    SetFadeMng(9, (int[4]){0, 0, 0, 0}, pMenuCtrlFileHeader->system_fade_out_time,
                               NULL, NULL, 0, 0);
                }
                pMenuCtrlMng->MenuCtrlData.cloth_wait--;
            }

            if (pMenuCtrlMng->MenuCtrlData.temp_wait) {
                pMenuCtrlMng->MenuCtrlData.temp_wait--;
                if (pMenuCtrlFileHeader->alpha_fade_on == 1) {
                    pMenuCtrlMng->MenuCtrlData.colA = (float)pMenuCtrlMng->MenuCtrlData.temp_wait /
                                                      (float)pMenuCtrlFileHeader->ctrl_init_time;
                }
                if (pMenuCtrlMng->MenuCtrlData.temp_wait <= 0) {
                    pMenuCtrlMng->MenuCtrlData.colA = 0.0f;
                }
                break;
            }

            if (pMenuCtrlMng->state == pMenuCtrlMng->state_order) {
                pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE;
            }
            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END_TERMINATE:
            tmp_next++;
            pMenuCtrlMng->MenuCtrlData.colA = 0.0f;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);

            NEXT_STATE();
        case MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_TERMINATE:
            tmp_next = MENU_CTRL_MNG__MENU_CTRL_STATE__NONE;
            pMenuCtrlMng->MenuCtrlData.colA = 0.0f;
            Memu_CtrlFunc(0, pMenuCtrlMng->state);
            pCtrlGS->get_goto = pMenuCtrlMng->MenuCtrlData.get_goto_order;

            if (pMenuCtrlMng->state == pMenuCtrlMng->state_order) {
                pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__NONE;
            }
            if (pMenuCtrlMng->state != pMenuCtrlMng->state_order) {
                pMenuCtrlMng->state = tmp_next;
                continue;
            }
            break;
        }
        break;
    }

    pCtrlGS->get_state = pMenuCtrlMng->state;

    return 1;
}

/* derived name */
static void MenuCtrlMng_SetCursorId(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, int id)
{
    if (id >= 0) {
        SetItemStateOrder(&pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id],
                          MENU_ITEM_MNG__MENU_ITEM_STATE__NONE);
        pMenuCtrlMng->now_cursor_id = id;
        SetItemStateOrder(&pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id],
                          MENU_ITEM_MNG__MENU_ITEM_STATE__EXEC_INIT);
    }
}

static int MenuCtrlMng_Update_ExeWaitFunc(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng,
                                          struct _MENU_CTRL_GET_SET_DATA_ST *pCtrlGS)
{
    struct _MENU_ITEM_MNG_ST *pMenuItemMngNow;

    {
        struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader =
            (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        int func_type_id = -1;
        int func_id;
        struct _MENU_CTRL_PARAM_ST *pMenuCtrlParamNow =
            (struct _MENU_CTRL_PARAM_ST *)((unsigned char *)pMenuCtrlFileHeader +
                                           pMenuCtrlFileHeader->data_offset) +
            pMenuCtrlMng->now_cursor_id;

        pMenuItemMngNow = &pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id];
        g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
            (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
            pMenuItemMngNow->pMenuItemParam->p_data);
        func_id = pMenuItemMngNow->MenuItemData.func_id;

        if (MENU_KEY_ON(MENU__KEY_TYPE__DECIDE) && !pMenuItemMngNow->wait_flag.exe_decide) {
            func_type_id = pMenuCtrlParamNow->func_exe_decide;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__CANCEL) && !pMenuItemMngNow->wait_flag.exe_cancel) {
            func_type_id = pMenuCtrlParamNow->func_exe_cancel;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__UP) && !pMenuItemMngNow->wait_flag.exe_up) {
            func_type_id = pMenuCtrlParamNow->func_exe_up;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__DOWN) && !pMenuItemMngNow->wait_flag.exe_down) {
            func_type_id = pMenuCtrlParamNow->func_exe_down;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__LEFT) && !pMenuItemMngNow->wait_flag.exe_left) {
            func_type_id = pMenuCtrlParamNow->func_exe_left;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__RIGHT) && !pMenuItemMngNow->wait_flag.exe_right) {
            func_type_id = pMenuCtrlParamNow->func_exe_right;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__OPTION) && !pMenuItemMngNow->wait_flag.exe_option) {
            func_type_id = pMenuCtrlParamNow->func_exe_option;
        }
        if (func_type_id != -1) {
            if (pMenuItemMngNow->pMenuItemParam->set_item_data_on == 1) {
                union _VARIABLE_UN variable;
                variable._pv = &pMenuItemMngNow->MenuItemData;
                switch (func_type_id) {
                case 1:
                    g_MapFuncTable[func_id].GetDataFunc(&variable,
                                                        pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 2:
                    g_MapFuncTable[func_id].SetDataFunc(&variable,
                                                        pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 3:
                    g_MapFuncTable[func_id].DecideFunc(&variable,
                                                       pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 4:
                    g_MapFuncTable[func_id].CountUpFunc(&variable,
                                                        pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 5:
                    g_MapFuncTable[func_id].CountDownFunc(&variable,
                                                          pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 6:
                    g_MapFuncTable[func_id].Gene1Func(&variable,
                                                      pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 7:
                    g_MapFuncTable[func_id].Gene2Func(&variable,
                                                      pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                default:
                    break;
                }
            } else {
                switch (func_type_id) {
                case 1:
                    g_MapFuncTable[func_id].GetDataFunc(&pMenuItemMngNow->MenuItemData.variable,
                                                        pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 2:
                    g_MapFuncTable[func_id].SetDataFunc(&pMenuItemMngNow->MenuItemData.variable,
                                                        pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 3:
                    g_MapFuncTable[func_id].DecideFunc(&pMenuItemMngNow->MenuItemData.variable,
                                                       pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 4:
                    g_MapFuncTable[func_id].CountUpFunc(&pMenuItemMngNow->MenuItemData.variable,
                                                        pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 5:
                    g_MapFuncTable[func_id].CountDownFunc(&pMenuItemMngNow->MenuItemData.variable,
                                                          pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 6:
                    g_MapFuncTable[func_id].Gene1Func(&pMenuItemMngNow->MenuItemData.variable,
                                                      pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                case 7:
                    g_MapFuncTable[func_id].Gene2Func(&pMenuItemMngNow->MenuItemData.variable,
                                                      pMenuItemMngNow->pMenuItemParam->p_data);
                    break;
                default:
                    break;
                }
            }
            if (pMenuCtrlParamNow->func_break_on == 1) {
                return 1;
            }
        }
    }

    {
        struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader =
            (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        struct _MENU_CTRL_PARAM_ST *pMenuCtrlParam =
            (struct _MENU_CTRL_PARAM_ST *)((unsigned char *)pMenuCtrlFileHeader +
                                           pMenuCtrlFileHeader->data_offset);
        int next_id = -1;
        g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
            (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
            pMenuItemMngNow->pMenuItemParam->p_data);
        pMenuCtrlParam += pMenuCtrlMng->now_cursor_id;

        if (pMenuCtrlMng->force_change_cursor_id >= 0) {
            next_id = pMenuCtrlMng->force_change_cursor_id;
            pMenuCtrlMng->force_change_cursor_id = -1;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__DECIDE) && !pMenuItemMngNow->wait_flag.item_decide) {
            next_id = pMenuCtrlParam->item_move_decide;
            Menu_SND_Play2D(pMenuItemMngNow->pMenuItemParam->decide_se_id, 100, 0);
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__DECIDE) && pMenuItemMngNow->wait_flag.item_decide) {
            ;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__CANCEL) && !pMenuItemMngNow->wait_flag.item_cancel) {
            next_id = pMenuCtrlParam->item_move_cancel;
            Menu_SND_Play2D(pMenuItemMngNow->pMenuItemParam->cancel_se_id, 100, 0);
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__UP) && !pMenuItemMngNow->wait_flag.item_up) {
            next_id = pMenuCtrlParam->item_move_up;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__DOWN) && !pMenuItemMngNow->wait_flag.item_down) {
            next_id = pMenuCtrlParam->item_move_down;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__LEFT) && !pMenuItemMngNow->wait_flag.item_left) {
            next_id = pMenuCtrlParam->item_move_left;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__RIGHT) && !pMenuItemMngNow->wait_flag.item_right) {
            next_id = pMenuCtrlParam->item_move_right;
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__OPTION) && !pMenuItemMngNow->wait_flag.item_option) {
            next_id = pMenuCtrlParam->item_move_option;
        }
        if (next_id != -1) {
            if (next_id == -2) {
                MenuCtrlMng_SetCursorId(pMenuCtrlMng, pMenuCtrlMng->check_cursor_id);
            } else {
                MenuCtrlMng_SetCursorId(pMenuCtrlMng, next_id);
            }
            if (pMenuCtrlParam->item_break_on == 1) {
                return 1;
            }
        }
    }

    {
        struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader =
            (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        struct _MENU_CTRL_PARAM_ST *pMenuCtrlParam =
            (struct _MENU_CTRL_PARAM_ST *)((unsigned char *)pMenuCtrlFileHeader +
                                           pMenuCtrlFileHeader->data_offset);
        pMenuItemMngNow = &pMenuCtrlMng->pMenuItemMng[pMenuCtrlMng->now_cursor_id];

        if (MENU_KEY_ON(MENU__KEY_TYPE__DECIDE)) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_decide) {
                MOVE_CTRL(ctrl_decide, ctrl_move_decide, decide_end);
                return 1;
            }
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__CANCEL)) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_cancel) {
                MOVE_CTRL(ctrl_cancel, ctrl_move_cancel, cancel_end);
                return 1;
            }
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__UP)) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_up) {
                g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
                    (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
                    pMenuItemMngNow->pMenuItemParam->p_data);
                if (!pMenuItemMngNow->wait_flag.ctrl_up) {
                    pCtrlGS->get_goto_order =
                        pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_up;
                    if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].menu_ctrl_param_flag.up_end) {
                        pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END;
                    }
                }
                return 1;
            }
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__DOWN)) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_down) {
                g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
                    (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
                    pMenuItemMngNow->pMenuItemParam->p_data);
                if (!pMenuItemMngNow->wait_flag.ctrl_down) {
                    pCtrlGS->get_goto_order =
                        pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_down;
                    if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].menu_ctrl_param_flag.down_end) {
                        pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END;
                    }
                }
                return 1;
            }
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__LEFT)) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_left) {
                g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
                    (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
                    pMenuItemMngNow->pMenuItemParam->p_data);
                if (!pMenuItemMngNow->wait_flag.ctrl_left) {
                    pCtrlGS->get_goto_order =
                        pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_left;
                    if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].menu_ctrl_param_flag.left_end) {
                        pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END;
                    }
                }
                return 1;
            }
        } else if (MENU_KEY_ON(MENU__KEY_TYPE__RIGHT)) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_right) {
                g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
                    (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
                    pMenuItemMngNow->pMenuItemParam->p_data);
                if (!pMenuItemMngNow->wait_flag.ctrl_right) {
                    pCtrlGS->get_goto_order =
                        pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_right;
                    if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                            .menu_ctrl_param_flag.right_end) {
                        pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END;
                    }
                }
                return 1;
            }
        } else if (MENU_KEY_ON(Menu_GetMenuBreakKeyType())) {
            if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id].ctrl_move_cancel) {
                g_MapFuncTable[pMenuItemMngNow->MenuItemData.func_id].CheckFunc(
                    (union _VARIABLE_UN *)&pMenuItemMngNow->wait_flag,
                    pMenuItemMngNow->pMenuItemParam->p_data);
                if (!pMenuItemMngNow->wait_flag.ctrl_cancel) {
                    pCtrlGS->get_goto_order = -2;
                    if (pMenuCtrlParam[pMenuCtrlMng->now_cursor_id]
                            .menu_ctrl_param_flag.cancel_end) {
                        pMenuCtrlMng->state_order = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_END;
                    }
                    Menu_SND_Play2D(19, 100, 0);
                }
                return 1;
            }
        }
    }

    return 1;
}

/* derived name */
static void LoadTex(unsigned int *lpPacket, unsigned short id)
{
    TEX_MNG *pTexMng = GetTexMngByID(id);

    if (pTexMng) {
        lpMdlPacketMem = MakeTexPacket(lpPacket, pTexMng);
    }
}

int MenuCtrlMng_Draw(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng)
{
    int i;
    int priority;
    struct _MENU_CTRL_FILE_HEADER_ST *pMenuCtrlFileHeader;
    struct _MENU_CTRL_PARAM_ST *pMenuCtrlParam;
    struct _MENU_CTRL_TEX_PARAM_ST *pMenuCtrlTexParam;
    struct _MENU_CTRL_TEXLIST_PARAM_ST *pMenuCtrlTexlistParam;

    if (!pMenuCtrlMng) {
        return 0;
    }
    if (MngState_DrawExeCheck(&pMenuCtrlMng->mng_state) != 1) {
        return 1;
    }

    if (pMenuCtrlMng->state != MENU_CTRL_MNG__MENU_CTRL_STATE__NONE) {
        pMenuCtrlFileHeader = (struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf;
        pMenuCtrlParam = (struct _MENU_CTRL_PARAM_ST *)((unsigned char *)pMenuCtrlFileHeader +
                                                        sizeof(struct _MENU_CTRL_FILE_HEADER_ST));
        pMenuCtrlTexParam =
            (struct _MENU_CTRL_TEX_PARAM_ST *)((unsigned char *)pMenuCtrlParam +
                                               pMenuCtrlFileHeader->item_num *
                                                   sizeof(struct _MENU_CTRL_PARAM_ST) +
                                               pMenuCtrlFileHeader->item_num *
                                                   sizeof(struct _MENU_ITEM_PARAM_ST) +
                                               pMenuCtrlFileHeader->anim_num *
                                                   sizeof(struct _MENU_ITEM_ANIM_ST));
        pMenuCtrlTexlistParam =
            (struct _MENU_CTRL_TEXLIST_PARAM_ST *)((unsigned char *)pMenuCtrlTexParam +
                                                   pMenuCtrlFileHeader->tex_num *
                                                       sizeof(struct _MENU_CTRL_TEX_PARAM_ST));

        for (priority = pMenuCtrlFileHeader->draw_priority_num - 1; priority >= 0; priority--) {
            if (pMenuCtrlTexlistParam[priority].load_per_list_on == 1) {
                for (i = 0; i < pMenuCtrlFileHeader->tex_num; i++) {
                    if (pMenuCtrlTexParam[i].draw_priority == priority) {
                        LoadTex(lpMdlPacketMem, pMenuCtrlMng->pTexIdList[i]);
                    }
                }
            }
            for (i = 0; i < pMenuCtrlFileHeader->item_num; i++) {
                if (pMenuCtrlParam[i].draw_priority == priority &&
                    !MenuItemMng_Draw(
                        &pMenuCtrlMng->pMenuItemMng[i],
                        pMenuCtrlTexlistParam[priority].load_per_list_on == 0,
                        pMenuCtrlMng->MenuCtrlData.size, pMenuCtrlMng->MenuCtrlData.colR,
                        pMenuCtrlMng->MenuCtrlData.colG, pMenuCtrlMng->MenuCtrlData.colB,
                        pMenuCtrlMng->MenuCtrlData.colA)) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

int MenuCtrlMng_Delete(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng)
{
    if (!pMenuCtrlMng) {
        return 0;
    }

    MenuCtrlMng_Free(pMenuCtrlMng);
    pMenuCtrlMng->mng_state.state = 0;

    return 1;
}

/*
 * The link removed what stood here: nothing calls it and the image has no code of it; 58 lines are
 * free. .debug keeps an array of 192 unsigned ints that nothing left has, the type of MenuItem.c's
 * DMABuf, and lists sMenuTexListBuf before what MenuCtrlMng_Draw uses, so a user of it stood behind
 * that function. That one function had both, and what it did with them, is not known.
 */
unsigned char *MenuCtrlMng_GetTexList(int priority, unsigned int **lpPacket) /* derived name */
{
    static unsigned int DMABuf[192];

    *lpPacket = DMABuf;

    return sMenuTexListBuf[priority];
}

void MenuCtrlMng_SetForceChangeCursorId(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng, int id)
{
    pMenuCtrlMng->force_change_cursor_id = id;
}
