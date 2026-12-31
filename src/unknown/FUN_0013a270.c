#include "unknown.h"

void FreePrevGameLoop(void)
{
    KnMenuMng_ReMakeMenu(100);
    FreeAllMyEquip();
    MyFree();
    SND_SecRemovePlayer();
    KnMsgMng_MsgAllClear();
    TmpMenuMng_SetUDBlackDraw(D_00a01270, 2);
}
