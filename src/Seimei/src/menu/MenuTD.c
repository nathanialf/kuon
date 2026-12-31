/*
 * MenuTD.c
 *
 * The messages opened over play: the queue of calls and the dialog that shows them.
 */
#include "MenuTD.h"
#include "Font.h"
#include "FsFont.h"
#include "KuonMenu.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MenuItem.h"
#include "Pad.h"
#include "Script.h"
#include "Sprite.h"
#include "Tex.h"
#include "menu_util.h"
#include "msg_util.h"
#include "sce/string.h"

#define MSG_BUF_NUM 32    /* derived name */
#define MSG_BUF_NONE -1   /* derived name */
#define MSG_EVENT_NONE -1 /* derived name: the call sets no event flag */
#define MSG_CHECK_MENU 1  /* derived name: the call waits until no menu is open */

enum _MENU_TD_STATE_EN {
    MENU_TD_STATE__NONE,
    MENU_TD_STATE__WAIT,
    MENU_ID_STATE__INIT,
    MENU_TD_STATE__PLAY_START_IN,
    MENU_TD_STATE__PLAY_START,
    MENU_TD_STATE__PLAY_START_OUT,
    MENU_TD_STATE__PLAY_WAIT_IN,
    MENU_TD_STATE__PLAY_WAIT,
    MENU_TD_STATE__PLAY_WAIT_OUT,
    MENU_TD_STATE__PLAY_CHANGE_IN,
    MENU_TD_STATE__PLAY_CHANGE_DOWN,
    MENU_TD_STATE__PLAY_CHANGE_UP,
    MENU_TD_STATE__PLAY_CHANGE_OUT,
    MENU_TD_STATE__PLAY_END_IN,
    MENU_TD_STATE__PLAY_END,
    MENU_TD_STATE__PLAY_END_END,
    MENU_ID_STATE__TERMINATE
};

struct MENU_TD_MNG_ST {
    enum _MENU_TD_STATE_EN state; /* 0 */
    int msg_id;                   /* 4 */
    int now_msg_id;               /* 8 */
    int next;                     /* 12 */
    int dmy[4];                   /* 16 */
    unsigned char aMsg[512];      /* 32 */
};

struct _MENU_TD_BUF_TYPE_ST {
    int id;     /* 0 */
    int use;    /* 4 */
    int msg_id; /* 8 */
    int flag;   /* 12 */
    int check;  /* 16 */
    int prev;   /* 20 */
    int next;   /* 24 */
};

struct MENU_TD_MNG_ST s_MenuTdMng;
static struct _MENU_TD_BUF_TYPE_ST s_msg_buf[MSG_BUF_NUM];
struct MENU_TD_MNG_ST *pMenuTdMng = &s_MenuTdMng;
static int s_start_cur = 0;
static int s_end_cur = 0;
static int s_list_top = MSG_BUF_NONE;
static int s_list_tail = MSG_BUF_NONE;

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps an
 * array of four floats that no function left owns. The place is one of 63 free lines; the name and
 * the use of the array are derived.
 */
void Menu_TD_SetPos(float *pos) /* derived name */
{
    float tmp[4];

    sceVu0CopyVector(tmp, pos);
}

static int IsTutorialOn(void) /* derived name */
{
    if (GameSt.PlayerId == 2) {
        return 0;
    }
    if (GameSt.TutorialOff) {
        return 0;
    }

    return 1;
}

int Menu_TD_Init(void)
{
    int i;

    memset(&s_MenuTdMng, 0, sizeof(s_MenuTdMng));

    pMenuTdMng->state = MENU_TD_STATE__WAIT;
    pMenuTdMng->aMsg[0] = 0;
    pMenuTdMng->msg_id = 0;
    pMenuTdMng->now_msg_id = 0;
    pMenuTdMng->next = 1;

    for (i = 0; i < MSG_BUF_NUM; i++) {
        s_msg_buf[i].id = i;
        s_msg_buf[i].use = 0;
        s_msg_buf[i].msg_id = 0;
        s_msg_buf[i].flag = 0;
        s_msg_buf[i].check = 0;
        s_msg_buf[i].prev = MSG_BUF_NONE;
        s_msg_buf[i].next = MSG_BUF_NONE;
    }

    s_list_top = MSG_BUF_NONE;
    s_list_tail = MSG_BUF_NONE;

    return 1;
}

static int GetFreeNode(void) /* derived name */
{
    int i;

    for (i = 0; i < MSG_BUF_NUM; i++) {
        if (!s_msg_buf[i].use) {
            return i;
        }
    }

    return MSG_BUF_NONE;
}

static void CopyMsg(void *dst, const unsigned short *src) /* derived name */
{
    int i;

    for (i = 0; src[i]; i++) {}
    memcpy(dst, src, i * 2 + 2);
}

static int Menu_TD_AddList(int msg_id, int event_flag, int check_flag)
{
    int node = GetFreeNode(); /* derived name */

    if (node == MSG_BUF_NONE) {
        return -1;
    }

    s_msg_buf[node].use = 1;
    s_msg_buf[node].msg_id = msg_id;
    s_msg_buf[node].flag = event_flag;
    s_msg_buf[node].check = check_flag;

    if (s_list_top == MSG_BUF_NONE) {
        s_list_top = node;
        s_list_tail = node;
    } else {
        s_msg_buf[s_list_tail].next = node;
        s_msg_buf[node].prev = s_list_tail;
        s_msg_buf[node].next = MSG_BUF_NONE;
        s_list_tail = node;
    }

    return 1;
}

static int DeleteList(int node) /* derived names */
{
    int next = s_msg_buf[node].next;

    if (s_list_top == node) {
        s_list_top = s_msg_buf[node].next;
    }
    if (s_list_tail == node) {
        s_list_tail = s_msg_buf[node].prev;
    }
    if (s_msg_buf[node].prev != MSG_BUF_NONE) {
        s_msg_buf[s_msg_buf[node].prev].next = next;
    }
    if (s_msg_buf[node].next != MSG_BUF_NONE) {
        s_msg_buf[s_msg_buf[node].next].prev = s_msg_buf[node].prev;
    }
    s_msg_buf[node].use = 0;
    s_msg_buf[node].prev = MSG_BUF_NONE;
    s_msg_buf[node].next = MSG_BUF_NONE;

    return next;
}

static int IsCallable(int check) /* derived name */
{
    if ((check & MSG_CHECK_MENU) && KnMenuMng_GetPlayMenu_All()) {
        return 0;
    }

    return 1;
}

static int Menu_TD_Call(int msg_id);

static int Menu_TD_SetGetNextNode(void)
{
    int check_node = s_list_top;

    while (check_node != MSG_BUF_NONE) {
        if (s_msg_buf[check_node].flag != MSG_EVENT_NONE &&
            CheckEventFlag(s_msg_buf[check_node].flag)) {
            check_node = DeleteList(check_node);
        } else if (IsCallable(s_msg_buf[check_node].check)) {
            Menu_TD_Call(s_msg_buf[check_node].msg_id);
            if (s_msg_buf[check_node].flag != MSG_EVENT_NONE) {
                SetEventFlag(s_msg_buf[check_node].flag);
            }
            DeleteList(check_node);
            break;
        } else {
            check_node = s_msg_buf[check_node].next;
        }
    }

    return 1;
}

static int Menu_TD_Call(int msg_id)
{
    char *pMsg;

    if (!IsTutorialOn()) {
        return 0;
    }
    if (pMenuTdMng->state == MENU_TD_STATE__NONE) {
        return 0;
    }
    if (pMenuTdMng->state != MENU_TD_STATE__WAIT) {
        return 0;
    }
    pMenuTdMng->state = MENU_ID_STATE__INIT;

    pMsg = (char *)KnMsgMng_GetMsgStr(msg_id);
    if (*pMsg == 0) {
        return 0;
    }
    CopyMsg(pMenuTdMng->aMsg, (unsigned short *)"");
    if (pMsg) {
        CopyMsg(pMenuTdMng->aMsg, (unsigned short *)pMsg);
    }
    pMenuTdMng->msg_id = msg_id;
    pMenuTdMng->now_msg_id = msg_id;
    pMenuTdMng->next = 1;

    return 1;
}

static int IsPlayable(void) /* derived name */
{
    return !GameSt.Pause;
}

int Menu_TD_CallOrder(int msg_id, int flag, int check)
{
    if (CheckEventFlag(flag)) {
        return 0;
    }

    return Menu_TD_AddList(msg_id, flag, check);
}

int Menu_TD_IsPlay(void)
{
    if (pMenuTdMng->state == MENU_TD_STATE__NONE && s_start_cur == s_end_cur) {
        return 0;
    }
    if (pMenuTdMng->state == MENU_TD_STATE__WAIT && s_start_cur == s_end_cur) {
        return 0;
    }

    return 1;
}

int Menu_TD_Update(void)
{
    PADDATA *lpPad;
    char *pMsg;

    if (pMenuTdMng->state == MENU_TD_STATE__WAIT && s_list_top != MSG_BUF_NONE) {
        Menu_TD_SetGetNextNode();
    }

    switch (pMenuTdMng->state) {
    case MENU_TD_STATE__NONE:
        break;

    case MENU_TD_STATE__WAIT:
        break;

    case MENU_ID_STATE__INIT:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_START_IN:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_START:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_START_OUT:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_WAIT_IN:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_WAIT:
        lpPad = lpPadData[GameSt.padport];
        if ((IsPlayable() && lpPad->edge.bit.Rright) || lpPad->edge.bit.Rdown) {
            pMenuTdMng->state++;
            Menu_SND_Play2D(17, 100, 0);
        }
        break;

    case MENU_TD_STATE__PLAY_WAIT_OUT:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_CHANGE_IN:
        pMenuTdMng->now_msg_id += pMenuTdMng->next;
        pMsg = (char *)KnMsgMng_GetMsgStr(pMenuTdMng->now_msg_id);
        if (pMsg == 0 || *pMsg == 0) {
            pMenuTdMng->state = MENU_TD_STATE__PLAY_END_IN;
        } else {
            CopyMsg(pMenuTdMng->aMsg, (unsigned short *)"");
            if (pMsg) {
                CopyMsg(pMenuTdMng->aMsg, (unsigned short *)pMsg);
            }
        }
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_CHANGE_DOWN:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_CHANGE_UP:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_CHANGE_OUT:
        pMenuTdMng->state = MENU_TD_STATE__PLAY_WAIT_IN;
        break;

    case MENU_TD_STATE__PLAY_END_IN:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_END:
        pMenuTdMng->state++;
        break;

    case MENU_TD_STATE__PLAY_END_END:
        pMenuTdMng->state++;
        break;

    case MENU_ID_STATE__TERMINATE:
        pMenuTdMng->state = MENU_TD_STATE__WAIT;
        break;
    }

    return 1;
}

static int Menu_TD_DrawDialog(void);

int Menu_TD_Draw(void)
{
    if (pMenuTdMng->state != MENU_TD_STATE__NONE && pMenuTdMng->state != MENU_TD_STATE__WAIT) {
        Menu_TD_DrawDialog();
    }

    return 1;
}

static int Menu_TD_DrawDialog(void)
{
    {
        SPRITE Sp_black;
        sceVu0IVECTOR col = {0, 0, 0, 96};

        SetSprite(&Sp_black, -256, -224, 512, 448, col, 0, 0);
        MakeAndKickSpritePacket(&Sp_black);
    }

    {
        int alpha = 127; /* derived name */
        sceVu0FVECTOR tex_data = {0.0f, 0.0f, 0.859375f, 0.8515625f};
        SPRITE Sprite;
        sceVu0IVECTOR col = {127, 127, 127, alpha};
        TEX_MNG *pTexMng;
        int texW;
        int texH;

        pTexMng = GetTexMngByName(0, "fe_me_0019.tm2");

        SetSprite(&Sprite, -200, -125, 400, 250, col, pTexMng->id, 0);

        texW = 1 << pTexMng->lpTm2->tex0.TW;
        texH = 1 << pTexMng->lpTm2->tex0.TH;
        Sprite.tex0 = pTexMng->lpTm2->tex0;
        Sprite.tex1 = pTexMng->lpTm2->tex1;

        Sprite.uv[0][0] = (int)(tex_data[0] * texW) << 4;
        Sprite.uv[0][1] = (int)(tex_data[1] * texH) << 4;
        Sprite.uv[1][0] = ((int)(tex_data[0] * texW) + (int)(tex_data[2] * texW)) << 4;
        Sprite.uv[1][1] = (int)(tex_data[1] * texH) << 4;
        Sprite.uv[2][0] = (int)(tex_data[0] * texW) << 4;
        Sprite.uv[2][1] = ((int)(tex_data[1] * texH) + (int)(tex_data[3] * texH)) << 4;
        Sprite.uv[3][0] = ((int)(tex_data[0] * texW) + (int)(tex_data[2] * texW)) << 4;
        Sprite.uv[3][1] = ((int)(tex_data[1] * texH) + (int)(tex_data[3] * texH)) << 4;

        MenuItemMng_MakeAndKickSpritePacket(&Sprite, MENU_ITEM__RENDER_BREND_TYPE__ADD, 1);
    }

    {
        FONT_COLOR color;
        float rect[4]; /* derived name */

        FontDrawBegin(0);

        FsFontSetScale(0.8f, 1.0f);
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 127;
        SetFontColor(color);
        FsFontSetAlignment(160);
        rect[0] = 22.0f;
        rect[1] = 26.0f;
        rect[2] = 624.0f;
        rect[3] = 428.0f;
        FsFontSetDisableColor();
        FontPrintInRect(rect[0], rect[1], rect[2], rect[3], (char *)pMenuTdMng->aMsg);
        FsFontSetEnableColor();
        color.r = 127;
        color.g = 127;
        color.b = 127;
        color.a = 127;
        SetFontColor(color);
        rect[0] -= 2.0f;
        rect[1] -= 2.0f;
        rect[2] -= 2.0f;
        rect[3] -= 2.0f;
        FontPrintInRect(rect[0], rect[1], rect[2], rect[3], (char *)pMenuTdMng->aMsg);
        FsFontSetAlignment(256);

        Msg_DrawPageIcon(256, 300);
        FontDrawEnd();
    }

    if (GameSt.Pause) {
        SPRITE Sp_black;
        sceVu0IVECTOR col = {0, 0, 0, 96};

        SetSprite(&Sp_black, -256, -224, 512, 448, col, 0, 0);
        MakeAndKickSpritePacket(&Sp_black);
    }

    return 1;
}
