#include "Menu.h"
#include "Memory.h"
#include "menu_util.h"
#include "sce/stdio.h"
#include "util.h"

#define MENU_NODE_NONE -1 /* derived name: no control is current */
#define MENU_NODE_EXIT -2 /* derived name: leave this menu and the one that opened it */

struct _MENU_MNG_ST g_MenuMng;

static int InitCtrlGS(struct _MENU_CTRL_GET_SET_DATA_ST *pCtrlGS);
static void SetCtrlStateOrder(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng,
                              enum _MENU_CTRL_STATE_EN state_order);
static int ReadMenuFile(struct _MENU_MNG_ST *pMenuMng);
static int MenuMng_Free(struct _MENU_MNG_ST *pMenuMng);
static int SetNowCtrlNode(struct _MENU_MNG_ST *pMenuMng, int node, int restart);

int MenuMng_Initialize(struct _MENU_MNG_ST *pMenuMng)
{
    pMenuMng->pMenuFileBuf = 0;
    pMenuMng->pMenuCtrlMng = 0;
    pMenuMng->pMenuMng_Open = 0;

    return 1;
}

static int MenuMng_Alloc(struct _MENU_MNG_ST *pMenuMng, unsigned char *pPath);

int MenuMng_Init(struct _MENU_MNG_ST *pMenuMng, int file_id, unsigned char *pPath)
{
    unsigned char aPath[256];

    if (!pMenuMng) {
        return 0;
    }

    MngState_Init(&pMenuMng->mng_state);
    pMenuMng->file_id = file_id;
    pMenuMng->now_ctrl_node = MENU_NODE_NONE;
    pMenuMng->update_off = 0;
    pMenuMng->key_off = 0;
    sprintf((char *)aPath, "%s\\menu%04d", pPath, pMenuMng->file_id);

    if (MenuMng_Alloc(pMenuMng, aPath) != 1) {
        MenuMng_Delete(pMenuMng);
        return 0;
    }

    pMenuMng->mng_state.state = 2;

    return 1;
}

static int MenuMng_Alloc(struct _MENU_MNG_ST *pMenuMng, unsigned char *pPath)
{
    unsigned int i;
    struct _MENU_FILE_HEADER_ST *pMenuFileHeader;
    struct _MENU_PARAM_ST *pMenuParam;

    if (!pMenuMng) {
        return 0;
    }

    MenuMng_Free(pMenuMng);

    if (ReadMenuFile(pMenuMng) != 1) {
        return 0;
    }

    pMenuFileHeader = (struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf;
    pMenuParam = (struct _MENU_PARAM_ST *)((unsigned char *)pMenuMng->pMenuFileBuf +
                                           pMenuFileHeader->data_offset);

    if (!(pMenuMng->pMenuCtrlMng =
              _MemAlloc(pMenuFileHeader->ctrl_num * sizeof(struct _MENU_CTRL_MNG_ST)))) {
        return 0;
    }
    for (i = 0; i < ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num; i++) {
        MenuCtrlMng_Initialize(&pMenuMng->pMenuCtrlMng[i]);
        if (!MenuCtrlMng_Init(&pMenuMng->pMenuCtrlMng[i], pMenuParam[i].id, pMenuMng->file_id,
                              pPath)) {
            return 0;
        }
    }

    return 1;
}

static int InitCtrlGS(struct _MENU_CTRL_GET_SET_DATA_ST *pCtrlGS) /* derived name */
{
    if (pCtrlGS == 0) {
        return 0;
    }

    pCtrlGS->get_state = MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_DUMMY;
    pCtrlGS->get_goto = 0;
    pCtrlGS->get_goto_order = 0;
    pCtrlGS->get_call_menu_id = -1;

    return 1;
}

/* derived names */
static void SetCtrlStateOrder(struct _MENU_CTRL_MNG_ST *pMenuCtrlMng,
                              enum _MENU_CTRL_STATE_EN state_order)
{
    pMenuCtrlMng->state_order = state_order;
}

static int ReadMenuFile(struct _MENU_MNG_ST *pMenuMng) /* derived name */
{
    unsigned char aFile[256];

    sprintf((char *)aFile, "menu%04d.mnm", pMenuMng->file_id);

    return MenuReadFile(&pMenuMng->pMenuFileBuf, (char *)aFile) == 1;
}

static int MenuMng_Free(struct _MENU_MNG_ST *pMenuMng) /* derived name */
{
    int i;

    if (!pMenuMng) {
        return 0;
    }

    if (pMenuMng->pMenuFileBuf) {
        for (i = 0; i < ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num; i++) {
            if (!MenuCtrlMng_Delete(&pMenuMng->pMenuCtrlMng[i])) {
                return 0;
            }
        }
    }

    MemFree(pMenuMng->pMenuCtrlMng);
    pMenuMng->pMenuCtrlMng = 0;
    pMenuMng->pMenuFileBuf = 0;

    return 1;
}

/* derived names */
static int SetNowCtrlNode(struct _MENU_MNG_ST *pMenuMng, int node, int restart)
{
    pMenuMng->now_ctrl_node = node;
    if (node >= 0 && restart) {
        SetCtrlStateOrder(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                          MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_START);
    } else if (node < 0) {
        SetCtrlStateOrder(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                          MENU_CTRL_MNG__MENU_CTRL_STATE__NONE);
    }

    return 1;
}

int MenuMng_Update(struct _MENU_MNG_ST *pMenuMng)
{
    int i;
    struct _MENU_CTRL_GET_SET_DATA_ST CtrlGS;
    struct _MENU_FILE_HEADER_ST *pMenuFileHeader;
    struct _MENU_PARAM_ST *pMenuParam;
    int exit_menu;
    int tmp_ncn;

    if (!pMenuMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }

    if (pMenuMng->update_off == 1) {
        return 0;
    }
    if (pMenuMng->now_ctrl_node < 0) {
        return 0;
    }
    if (pMenuMng->now_ctrl_node >= 0) {
        pMenuFileHeader = (struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf;
        pMenuParam = (struct _MENU_PARAM_ST *)((unsigned char *)pMenuFileHeader +
                                               pMenuFileHeader->data_offset);
        exit_menu = 0;
        for (i = 0; i < pMenuFileHeader->ctrl_num; i++) {
            SetCtrlFuncCtrlId(i);
            if (!InitCtrlGS(&CtrlGS)) {
                return 0;
            }
            if (pMenuMng->now_ctrl_node != i &&
                MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[i], &CtrlGS, 0) != 1) {
                return 0;
            }
        }
        SetCtrlFuncCtrlId(pMenuMng->now_ctrl_node);
        if (!InitCtrlGS(&CtrlGS)) {
            return 0;
        }
        if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node], &CtrlGS,
                               !pMenuMng->key_off) != 1) {
            return 0;
        }

        if (CtrlGS.get_call_menu_id > 0) {
            Menu_CallMenu((unsigned char *)pMenuMng, CtrlGS.get_call_menu_id & 0xFFFF, 0);
        } else {
            tmp_ncn = pMenuMng->now_ctrl_node;
            if (CtrlGS.get_goto == -2) {
                SetNowCtrlNode(pMenuMng, MENU_NODE_NONE, 0);
                exit_menu = CtrlGS.get_goto;
            }
            if (CtrlGS.get_goto == -1) {
                tmp_ncn = pMenuParam[tmp_ncn].parent_id;
                if (tmp_ncn == MENU_NODE_NONE) {
                    SetNowCtrlNode(pMenuMng, MENU_NODE_NONE, 0);
                    exit_menu = -1;
                } else if (tmp_ncn == MENU_NODE_EXIT) {
                    SetNowCtrlNode(pMenuMng, MENU_NODE_NONE, 0);
                    exit_menu = -2;
                } else {
                    SetNowCtrlNode(pMenuMng, tmp_ncn,
                                   pMenuParam[tmp_ncn].menu_param_flag.cancel_restart);
                    SetCtrlFuncCtrlId(pMenuMng->now_ctrl_node);
                    Menu_SetNoSndOff(1);
                    if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                                           &CtrlGS, 0) != 1) {
                        return 0;
                    }
                    if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                                           &CtrlGS, 0) != 1) {
                        return 0;
                    }
                    Menu_SetNoSndOff(0);
                }
            }
            if (CtrlGS.get_goto == 1) {
                tmp_ncn = pMenuParam[tmp_ncn].child_id;
                if (tmp_ncn == MENU_NODE_NONE) {
                    SetNowCtrlNode(pMenuMng, pMenuMng->now_ctrl_node, 1);
                    goto END;
                }
                if (pMenuParam[tmp_ncn].menu_id >= 0) {
                    Menu_CallMenu((unsigned char *)pMenuMng, pMenuParam[tmp_ncn].menu_id, 0);
                } else {
                    SetNowCtrlNode(pMenuMng, tmp_ncn,
                                   pMenuParam[tmp_ncn].menu_param_flag.decide_restart);
                    SetCtrlFuncCtrlId(pMenuMng->now_ctrl_node);
                    Menu_SetNoSndOff(1);
                    if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                                           &CtrlGS, 0) != 1) {
                        return 0;
                    }
                    if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                                           &CtrlGS, 0) != 1) {
                        return 0;
                    }
                    Menu_SetNoSndOff(0);
                }
            }
            if (1 < CtrlGS.get_goto) {
                tmp_ncn = pMenuParam[tmp_ncn].child_id;
                if (tmp_ncn == MENU_NODE_NONE) {
                    SetNowCtrlNode(pMenuMng, pMenuMng->now_ctrl_node, 1);
                } else {
                    for (i = 1; i < CtrlGS.get_goto; i++) {
                        tmp_ncn = pMenuParam[tmp_ncn].sibling_id;
                        if (tmp_ncn == MENU_NODE_NONE) {
                            break;
                        }
                    }
                    if (tmp_ncn == MENU_NODE_NONE) {
                        tmp_ncn = pMenuMng->now_ctrl_node;
                        SetNowCtrlNode(pMenuMng, tmp_ncn, 1);
                    } else if (i == CtrlGS.get_goto) {
                        if (pMenuParam[tmp_ncn].menu_id >= 0) {
                            Menu_CallMenu((unsigned char *)pMenuMng, pMenuParam[tmp_ncn].menu_id,
                                          0);
                        } else {
                            SetNowCtrlNode(pMenuMng, tmp_ncn,
                                           pMenuParam[tmp_ncn].menu_param_flag.decide_restart);
                            SetCtrlFuncCtrlId(pMenuMng->now_ctrl_node);
                            Menu_SetNoSndOff(1);
                            if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                                                   &CtrlGS, 0) != 1) {
                                return 0;
                            }
                            if (MenuCtrlMng_Update(&pMenuMng->pMenuCtrlMng[pMenuMng->now_ctrl_node],
                                                   &CtrlGS, 0) != 1) {
                                return 0;
                            }
                            Menu_SetNoSndOff(0);
                        }
                    }
                }
            }
        }

        if (exit_menu) {
            if (pMenuMng->pMenuMng_Open) {
                if (exit_menu == -1) {
                    SetNowCtrlNode(pMenuMng->pMenuMng_Open, pMenuMng->pMenuMng_Open->now_ctrl_node,
                                   pMenuMng->pMenuMng_Open->update_off);
                }
                if (exit_menu == -2) {
                    SetNowCtrlNode(pMenuMng->pMenuMng_Open, MENU_NODE_NONE, 0);
                }
                pMenuMng->pMenuMng_Open->update_off = 0;
                pMenuMng->pMenuMng_Open->key_off = 0;
            } else {
                return 0;
            }
        }
    }

END:
    return 1;
}

int MenuMng_Draw(struct _MENU_MNG_ST *pMenuMng)
{
    int i;
    struct _MENU_FILE_HEADER_ST *pMenuFileHeader;

    if (!pMenuMng) {
        return 0;
    }
    if (MngState_DrawExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }

    if (pMenuMng->update_off == 1) {
        return 0;
    }
    if (pMenuMng->now_ctrl_node >= 0) {
        pMenuFileHeader = (struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf;
        for (i = 0; i < pMenuFileHeader->ctrl_num; i++) {
            if (MenuCtrlMng_Draw(&pMenuMng->pMenuCtrlMng[i]) != 1) {
                return 1;
            }
        }
    }

    return 1;
}

int MenuMng_Delete(struct _MENU_MNG_ST *pMenuMng)
{
    if (!pMenuMng) {
        return 0;
    }

    MenuMng_Free(pMenuMng);
    pMenuMng->mng_state.state = 0;

    return 1;
}

int MenuMng_PlayMenu(struct _MENU_MNG_ST *pMenuMng, struct _MENU_MNG_ST *pMenuMng_Open)
{
    struct _MENU_FILE_HEADER_ST *pMenuFileHeader;

    if (!pMenuMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }
    if (pMenuMng->now_ctrl_node >= 0) {
        return 0;
    }

    pMenuMng->pMenuMng_Open = pMenuMng_Open;
    if (pMenuMng_Open) {
        pMenuFileHeader = (struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf;
        pMenuMng_Open->update_off = pMenuFileHeader->header_data_flag.open_order_update_off;
        pMenuMng_Open->key_off = pMenuFileHeader->header_data_flag.open_order_key_off;
    }

    return SetNowCtrlNode(pMenuMng, 0, 1);
}

int MenuMng_GetTexId(struct _MENU_MNG_ST *pMenuMng)
{
    int i;

    if (!pMenuMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }

    for (i = 0; i < ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num; i++) {
        if (!MenuCtrlMng_GetTexId(&pMenuMng->pMenuCtrlMng[i])) {
            return 0;
        }
    }

    return 1;
}

int MenuMng_GetCursorId(struct _MENU_MNG_ST *pMenuMng, int ctrl)
{
    if (!pMenuMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }

    if (ctrl < ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num) {
        return pMenuMng->pMenuCtrlMng[ctrl].now_cursor_id;
    }

    return -1;
}

int MenuMng_CheckCtrlPlay(struct _MENU_MNG_ST *pMenuMng, int ctrl)
{
    if (!pMenuMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }

    if (ctrl >= ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num) {
        return -1;
    }

    if (pMenuMng->pMenuCtrlMng[ctrl].state != MENU_CTRL_MNG__MENU_CTRL_STATE__NONE) {
        return 1;
    }

    return 0;
}

int MenuMng_CheckCtrlPlayWait(struct _MENU_MNG_ST *pMenuMng, int ctrl)
{
    if (!pMenuMng) {
        return 0;
    }
    if (MngState_UpdateExeCheck(&pMenuMng->mng_state) != 1) {
        return 0;
    }

    if (ctrl >= ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num) {
        return -1;
    }

    if (pMenuMng->pMenuCtrlMng[ctrl].state == MENU_CTRL_MNG__MENU_CTRL_STATE__EXEC_WAIT) {
        return 1;
    }

    return 0;
}

sceVu0FVECTOR *MenuMng_GetDrawPos(struct _MENU_MNG_ST *pMenuMng, int ctrl, int item)
{
    struct _MENU_CTRL_MNG_ST *pMenuCtrlMng;

    if (ctrl >= ((struct _MENU_FILE_HEADER_ST *)pMenuMng->pMenuFileBuf)->ctrl_num) {
        return 0;
    }

    pMenuCtrlMng = &pMenuMng->pMenuCtrlMng[ctrl];

    if (item < ((struct _MENU_CTRL_FILE_HEADER_ST *)pMenuCtrlMng->pMenuCtrlFileBuf)->item_num) {
        return &pMenuCtrlMng->pMenuItemMng[item].old_draw_pos;
    }

    return 0;
}
