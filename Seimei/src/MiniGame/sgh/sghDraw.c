#include "sghDraw.h"
#include "../MiniGame.h"
#include "sgh.h"
#include "sghDice.h"
#include "sghKoma.h"
#include "sghSprite.h"

static void __sghDraw_Board(void); /* derived name */
static void __sghDraw_Koma(void);
static void __sghDraw_Etc(void); /* derived name */
static void __sghDraw_Dice(void);

































void sghDraw(void)
{
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
    SGHINFO *pGmInfo = sghGetGameInfo();




    switch (pMGProcsts->sgmodeID)
    {
    case 0:

    case 1:
        sghSprite_BackGround();
        __sghDraw_Board();
        __sghDraw_Koma();
        __sghDraw_Etc();
        __sghDraw_Dice();
        sghSprite_Frontend();
        break;


    case 2:
        sghSprite_Tutorial();
        break;
    }
}

static void __sghDraw_Board(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[48];

    if (lpMdlMng->bUse)
    {
        MasterMove(lpMdlMng);
        PlayMi3(lpMdlMng);
        if (CheckDrawModel(lpMdlMng))
        {
            DrawModel(lpMdlMng);
        }
    }
}




























static void __sghDraw_Koma(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    struct _mdlmng *lpMdlMng;
    unsigned int i;







    for (i = 0, lpMdlMng = &MdlMng[161]; i < 32; i++, lpMdlMng++)
    {
        if (!lpMdlMng->bUse)
        {
            continue; }
        if (pGmInfo->ctrlID == 0)
        {
            MasterMove(lpMdlMng);
            PlayMi3(lpMdlMng);
            sghKoma_AnimeExecute(lpMdlMng);
        }

        if (!CheckDrawModel(lpMdlMng))
            continue;
        DrawModel(lpMdlMng);
        MGDrawShadow(lpMdlMng);


    }

}











static void __sghDraw_Dice(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    struct _mdlmng *lpMdlMng;
    unsigned int i;



    for (i = 0, lpMdlMng = &MdlMng[211]; i < 2; i++, lpMdlMng++)
    {
        if (!lpMdlMng->bUse)
        {
            continue; }
        if (pGmInfo->ctrlID == 0)
        {
            MasterMove(lpMdlMng);
            PlayMi3(lpMdlMng);
            sghDice_AnimeExecute(lpMdlMng);
        }


        if (!CheckDrawModel(lpMdlMng))
            continue;
        DrawModel(lpMdlMng);
        MGDrawShadow(lpMdlMng);

    }
}

static void __sghDraw_Etc(void)
{
    struct _mdlmng *lpMdlMng;
    unsigned int i;

    for (i = 0, lpMdlMng = &MdlMng[213]; i < 2; i++, lpMdlMng++)
    {
        if (!lpMdlMng->bUse)
        {
            continue;
        }
        MasterMove(lpMdlMng);
        PlayMi3(lpMdlMng);
        if (CheckDrawModel(lpMdlMng))
        {
            DrawModel(lpMdlMng);
        }
    }
}
