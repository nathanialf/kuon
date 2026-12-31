/*
 * TmpMenu.h
 *
 * The black bands above and below the picture.
 * The image does not name its headers: this one's name is derived
 * from the source's.
 */
#ifndef SEIMEI_TMPMENU_H
#define SEIMEI_TMPMENU_H

#include "util.h"

enum _TMP_MENU__UDDRAW_ORDER_EN {
    TMP_MENU__UDDRAW_ORDER__ON,
    TMP_MENU__UDDRAW_ORDER__OFF,
    TMP_MENU__UDDRAW_ORDER__OFF_FORCE
};

struct _TMP_MENU_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    int DrawState;
    unsigned char **pTmpMenuFileBuf;
    float draw_up_rate;
    unsigned char dmy[12];
};

extern struct _TMP_MENU_MNG_ST g_TmpMenuMng;

int TmpMenuMng_Init(struct _TMP_MENU_MNG_ST *pTmpMenuMng);
int TmpMenuMng_Update(struct _TMP_MENU_MNG_ST *pTmpMenuMng);
int TmpMenuMng_Draw(struct _TMP_MENU_MNG_ST *pTmpMenuMng);
int TmpMenuMng_SetUDBlackDraw(struct _TMP_MENU_MNG_ST *pTmpMenuMng,
                              enum _TMP_MENU__UDDRAW_ORDER_EN order);
int TmpMenuMng_CheckDraw(struct _TMP_MENU_MNG_ST *pTmpMenuMng);

#endif /* SEIMEI_TMPMENU_H */
