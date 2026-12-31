#include "unknown.h"

void LoadPrevGameLoop(void)
{
    InitMyEquip();
    ReadMyMdl();
    SND_SecLoadPlayer(D_003a6410.chapter + 1);
    KnMenuMng_ReLoadMenu(16384);
}
