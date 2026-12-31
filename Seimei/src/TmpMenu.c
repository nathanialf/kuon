#include "TmpMenu.h"
#include "Model.h"
#include "Sprite.h"
#include "sce/stddef.h"

struct _TMP_MENU_MNG_ST g_TmpMenuMng;


















































int TmpMenuMng_Init(struct _TMP_MENU_MNG_ST *pTmpMenuMng)
{
#ifdef VERSION_JPN
    static int init_flag = 0; /* derived name */
#endif

    if (pTmpMenuMng == NULL) { return 0; }






    MngState_Init(&pTmpMenuMng->mng_state);
    pTmpMenuMng->DrawState = 0;
    pTmpMenuMng->draw_up_rate = 0.0f;
#ifdef VERSION_JPN
    if (!init_flag)
    {
        init_flag = 1;
        pTmpMenuMng->pTmpMenuFileBuf = NULL;
    }
#endif


    if (pTmpMenuMng == NULL) {

        if (pTmpMenuMng) { pTmpMenuMng->mng_state.state = 0; }

        return 0;
    }



    pTmpMenuMng->mng_state.state = 2;

    return 1;

}

























































int TmpMenuMng_Update(struct _TMP_MENU_MNG_ST *pTmpMenuMng)
{


    if (pTmpMenuMng == NULL) { return 0; }
    if (MngState_UpdateExeCheck(&pTmpMenuMng->mng_state) != 1) {
        return 0;
    }




    return 1;
}











int TmpMenuMng_Draw(struct _TMP_MENU_MNG_ST *pTmpMenuMng)
{
    unsigned int *lpPacket;
    SPRITE SpTest;
    if (pTmpMenuMng == NULL) { return 0; }

    if (MngState_DrawExeCheck(&pTmpMenuMng->mng_state) != 1) { return 1; }

    lpPacket = lpMdlPacketMem;






    if (pTmpMenuMng->DrawState) {

        if (pTmpMenuMng->draw_up_rate < 1.0f) { pTmpMenuMng->draw_up_rate += 0.15f; }
        if (pTmpMenuMng->draw_up_rate > 1.0f)
            pTmpMenuMng->draw_up_rate = 1.0f; } else {


        if (pTmpMenuMng->draw_up_rate > 0.0f) { pTmpMenuMng->draw_up_rate -= 0.15f; }
        if (pTmpMenuMng->draw_up_rate < 0.0f) pTmpMenuMng->draw_up_rate = 0.0f;
    }

    if (pTmpMenuMng->DrawState || pTmpMenuMng->draw_up_rate > 0.0f) {




        sceVu0IVECTOR col = {0, 0, 0, 127}; float start_x = -256.0f;
        float start_y = -224.0f;
        float size_d = 448 * 0.15f * pTmpMenuMng->draw_up_rate;




        SetSprite(&SpTest, start_x, (int)start_y - 6, 512, (int)(448 * 0.1f * pTmpMenuMng->draw_up_rate) + 6, col, 0, 0);
        lpPacket = MakeSpritePacketUseSpr(&SpTest, lpPacket);


        lpPacket = MakeSpritePacketUseSpr(&SpTest, lpPacket);

        SetSprite(&SpTest, start_x, 224.0f - size_d, 512, 1.0f + size_d, col, 0, 0);
        lpPacket = MakeSpritePacketUseSpr(&SpTest, lpPacket);

        lpMdlPacketMem = lpPacket;
    }
    return 1;

}














































int TmpMenuMng_SetUDBlackDraw(struct _TMP_MENU_MNG_ST *pTmpMenuMng,
                              enum _TMP_MENU__UDDRAW_ORDER_EN order)
{




    if (MngState_UpdateExeCheck(&pTmpMenuMng->mng_state) != 1) return 0;
    if (pTmpMenuMng == NULL) { return 0; }




    switch (order) {

    case TMP_MENU__UDDRAW_ORDER__OFF_FORCE:
        pTmpMenuMng->DrawState = 0;


        break;

    case TMP_MENU__UDDRAW_ORDER__ON:
        if (pTmpMenuMng->DrawState < 256) {
            pTmpMenuMng->DrawState++;
        }
        break;
    case TMP_MENU__UDDRAW_ORDER__OFF:

        if (pTmpMenuMng->DrawState > 0) {
            pTmpMenuMng->DrawState--;
        }
        break;
    }
    return 1;

}


int TmpMenuMng_CheckDraw(struct _TMP_MENU_MNG_ST *pTmpMenuMng)
{
    return pTmpMenuMng->draw_up_rate != 0.0f;

}
