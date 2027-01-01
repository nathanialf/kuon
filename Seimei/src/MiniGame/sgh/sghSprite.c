#include "sghSprite.h"
#include "../../Model.h"
#include "../MGSprite.h"
#include "../MiniGame.h"
#include "sgh.h"
#include "sghPad.h"
#include "sghTime.h"

#define SPRITE_NONE 255 /* derived name */



































































void sghSprite_BackGround(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();


    sghDrawSprite(2, 0);


    if (pGmInfo->ctrlID != SGH_CTRL_PAUSE)
    {

        switch (pGmInfo->modeID)
        {
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 12:
        case 13:
        case 14:
        case 15:
        case 18:
        case 23:
            sghDrawSprite(3, 0);
            break;


        case 24:
            sghDrawSprite(5, 1);
            break;

        case 25:
            sghDrawSprite(5, 0);



            break;
        }
    }
}











void sghSprite_Frontend(void)
{
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
    SGHINFO *pGmInfo = sghGetGameInfo();

    unsigned int aWinBgSprite[2][2] = {{6, 7}, {8, 9}};

    unsigned int aWinFeSprite[2][2] = {{10, 11}, {12, 13}};

    unsigned int aWinBlSprite[2][2] = {{SPRITE_NONE, SPRITE_NONE}, {SPRITE_NONE, 14}};




    if (pGmInfo->ctrlID == SGH_CTRL_PAUSE)
    {
        sghDrawSprite(4, 0);
        return;
    }


    switch (pGmInfo->modeID)
    {
    case 3:
    case 4:
    case 5:
    case 6:


        sghDrawSprite(15, 0);
        sghDrawSprite(16, 0);
        break;



    case 24:
        sghDrawSprite(aWinBgSprite[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 1);
        sghDrawSprite(aWinFeSprite[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 1);
        sghDrawSprite(aWinBlSprite[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 1);
        break;
    case 25:
        sghDrawSprite(aWinBgSprite[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 0);
        sghDrawSprite(aWinFeSprite[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 0);
        sghDrawSprite(aWinBlSprite[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 0);




        break;
    }


}












void sghSprite_Tutorial(void)
{
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo();
    SGHINFO *pGmInfo = sghGetGameInfo();

    if (pGmInfo->modeID > 26)
    {
#ifdef VERSION_PAL
        sghDrawSprite(pPadInfo->tutorialID + 109, 0);
#elif defined(VERSION_JPN)
        sghDrawSprite(pPadInfo->tutorialID + 75, 0);
#else
        sghDrawSprite(pPadInfo->tutorialID + 101, 0);
#endif
    }

}













void sghDrawSprite(unsigned int spriteID_, int fadeID_)
{
    SPRITE SpPkt;
    MG_SPRITE_DRAW *pSt = GetSpriteDraw();
    MG_SPRITE_INFO *pSPInfo;
    TEX_MNG *lpTexMng;
    unsigned int *lpPacket = lpMdlPacketMem;
    sceVu0IVECTOR col;
    int time = sghTime_GetWait();


    if (spriteID_ == SPRITE_NONE)
    {
        return;
    }
    pSPInfo = &pSt->a_sprite[spriteID_];

    col[0] = pSPInfo->col[0];
    col[1] = pSPInfo->col[1];
    col[2] = pSPInfo->col[2];


    switch (fadeID_)
    {
    case 1:

        col[3] = 128 - time;
        break;


    case 0:
        col[3] = pSPInfo->col[3];
        break;


    case 2:
        col[3] = time;





        break;
    }


    MGSetSprite(&SpPkt, pSPInfo->pos_x, pSPInfo->pos_y, pSPInfo->width, pSPInfo->height, col,
                pSPInfo->id, 0, pSPInfo->tex_x, pSPInfo->tex_y, pSPInfo->tex_w, pSPInfo->tex_h,
                pSPInfo->alpha);













    lpTexMng = GetTexMngByID(SpPkt.texID);
    lpPacket = MakeTexPacket(lpPacket, lpTexMng);
    lpPacket = MakeSpritePacketUseSpr(&SpPkt, lpPacket);


    lpMdlPacketMem = lpPacket;
}
