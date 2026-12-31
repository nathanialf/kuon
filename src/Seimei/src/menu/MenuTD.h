/*
 * MenuTD.h
 *
 * The messages the game opens over play: the queue of calls and the dialog that shows them. The image does not name its headers: this one's name is
 * derived from the source it declares for (MenuTD.c).
 */
#ifndef SEIMEI_MENUTD_H
#define SEIMEI_MENUTD_H

/*
 * The queue's own types. Their place is derived: MenuTD.c needs them in its first
 * function and has 63 lines above it, too few for them.
 */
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

int Menu_TD_Init(void);
int Menu_TD_CallOrder(int msg_id, int flag, int check);
int Menu_TD_IsPlay(void);
int Menu_TD_Update(void);
int Menu_TD_Draw(void);

#endif /* SEIMEI_MENUTD_H */
