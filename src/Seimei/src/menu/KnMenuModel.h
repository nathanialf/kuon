/*
 * KnMenuModel.h
 *
 * The models the menus show, and the main menu's map. The image does not name its headers: this one's name is
 * derived from the source it declares for (KnMenuModel.c).
 */
#ifndef SEIMEI_KNMENUMODEL_H
#define SEIMEI_KNMENUMODEL_H

#include "KuonMenu.h"
#include "MenuItem.h"

enum _MENU_SETTING_STICK_DATA_TYPE_EN {
    MSSDT_NONE = 0,
    MSSDT_UP = 1,
    MSSDT_DOWN = 2,
    MSSDT_LEFT = 3,
    MSSDT_RIGHT = 4,
};

int KnMenuModelMng_Init(void);
void KnMenuModelMng_ResetCtrlerAnim(void);
int Menu_CheckMapMove(void);
int Menu_GetMovementHelpId(void);
void Menu_SetMmCamPos(int pos_tex_id, int target_tex_id, int cursol_pos_on);
enum _MENU_SETTING_STICK_DATA_TYPE_EN KnMenuModelMng_GetCtrlerState(void);
int KnMenuModelMng_Update(void);
int KnMenuModelMng_Draw(void);
int Menu_ReLoadFile_MapIconData(int flag);
int KnMenuModelMng_Delete(void);
int KnMenuModelMng_ReLoadMdl(enum _KUON_MENU__RELOAD_FLAG_EN load_flag, int async_wait_on);
int KnMenuModelMng_ReMakeMdl(enum _KUON_MENU__RELOAD_FLAG_EN load_flag);
void Menu_SetModelState(int menu_id, int ctrl_id, int state, union _VARIABLE_UN *pVariable);

#endif /* SEIMEI_KNMENUMODEL_H */
