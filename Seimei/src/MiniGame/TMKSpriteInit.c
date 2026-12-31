#include "TMKSpriteInit.h"
#ifdef VERSION_PAL
#include "../Main.h"
#endif
#include "MGInit.h"
#include "MiniGame.h"



static void MGInitSpriteForTopMenu(void);
static void MGInitSpriteForTMKMenu(void);
































static void MGSetSpriteZPos(unsigned int id)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;

    switch (id)
    {
    case 0:
    {

        unsigned char before_sw[SPRITE_NUM] = {
            0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
#ifdef VERSION_PAL
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1};
#else
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0};
#endif





























































































































        for (i = 0; i < SPRITE_NUM; i++)
        {
            lpSprite->a_sprite[i].before_sw = before_sw[i];
        }

        break; }
    case 1:
    {

        unsigned char before_sw[SPRITE_NUM] = {
            0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
#ifdef VERSION_PAL
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1};
#else
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0};
#endif




























































































































        for (i = 0; i < SPRITE_NUM; i++)
        {
            lpSprite->a_sprite[i].before_sw = before_sw[i];
        }
        break;
    }
    }
}







void MGInitTopMenu(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};




































































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);

}


void MGDrawSetMenuHelpWnd(unsigned char flag)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    if (flag == 0)
    {
        lpSprite->a_sprite[3].draw_sw = 0;
    }
    else
    {
        lpSprite->a_sprite[3].draw_sw = 1;
    }
}









void MGInitSGHGameMemu(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





































































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);

}







void MGInitTMKGameMenu(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};




































































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);

}







void MGInitOrderPlay(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};






























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);

}








void MGInitMainPlay(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};






























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);

}








void MGInitComplsion(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};






























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);

}







void MGInitTutorialTextView(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};






























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);
}







void MGInitTutorialView(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
    }


    MGSetSpriteZPos(0);
}







void MGInitSGHMenuFromTopMenuFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7,
        7, 7, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 2, 2, 0, 0, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0,
        2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7,
#ifdef VERSION_PAL
        7, 7, 2, 2, 2, 0, 0, 0, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        7, 7, 2, 2, 2, 0, 0, 0, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0};
#endif





























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);
}







void MGInitTMKMenuFromTopMenuFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7,
        7, 7, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 2, 2, 0, 0, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0,
        2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7,
#ifdef VERSION_PAL
        7, 7, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        7, 7, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0};
#endif





























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);

}








void MGInitTopMenuFromGameMenuFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 2, 0, 2,
        2, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 2, 2, 0, 2, 0, 2,
#ifdef VERSION_PAL
        2, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        2, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0};
#endif





























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);

}









void MGInitTopMenuMainFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0,
#ifdef VERSION_PAL
        0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0};
#endif






























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);
}







void MGInitMovePieceFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 3, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};






























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);
}







void MGInitTopMenuTutorialFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 3, 2, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0,
#ifdef VERSION_PAL
        0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0};
#endif






























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);
}







void MGInitReturnTopMenuMainFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 2, 3, 0, 0, 3, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 2, 2, 0, 0, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0,
        2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
#ifdef VERSION_PAL
        0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0};
#endif






























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);
}







void MGInitResultWinTexAniFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}







void MGInitResultLoseTexAniFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}






void MGInitResultWinTexAniFade2(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 2, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}







void MGInitResultLoseTexAniFade2(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}







void MGInit2PModeResultWinTexAniFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}







void MGInit2PModeResultLoseTexAniFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}






void MGInit2PModeResultWinTexAniFade2(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 2, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}







void MGInit2PModeResultLoseTexAniFade2(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned char WinFlag = GetWinFlag();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 0, 1, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}








void MGInitGoTitleFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7,
        7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7,
        7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};





























































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(1);

}







void MGTopMenuChoise(unsigned int id)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned int i;


    MGInitSpriteForTopMenu();


    switch (id)
    {
    case 0:
    {

        unsigned int SpriteDrawShadowList[2] = {22, 76};








        unsigned int SpriteDrawList[4] = {24, 26, 78, 80};










        unsigned int SpriteUnDrawList[2] = {28, 82};








        for (i = 0; i < 2; i++)
        {
#ifndef VERSION_PAL
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
#endif
            lpSprite->a_sprite[SpriteDrawShadowList[i]].col[3] = 128;
        }


        for (i = 0; i < 4; i++)
        {
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 128;
            lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 4;
        }


        for (i = 0; i < 2; i++)
        {
            lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
        }

        break; }
    case 1:
    {

        unsigned int SpriteDrawShadowList[2] = {21, 75};








        unsigned int SpriteDrawList[4] = {23, 25, 77, 79};










        unsigned int SpriteUnDrawList[2] = {27, 81};








        for (i = 0; i < 2; i++)
        {
#ifndef VERSION_PAL
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
#endif
            lpSprite->a_sprite[SpriteDrawShadowList[i]].col[3] = 128;
        }


        for (i = 0; i < 4; i++)
        {
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 128;
            lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 4;
        }


        for (i = 0; i < 2; i++)
        {
            lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
        }
        break;
    }
    }
}

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information has four unsigned int[3], two [6] and two [14] more than there are variables of
 * those types, one or more functions'. Lines 4418 to 4573 and 4841 to 4922 are free. Each of these
 * has the one use that lists it; the form of the uses and the name are derived, and what the
 * function did is not known.
 */
unsigned int MGSGHMenuChoise(unsigned int i) /* derived name */
{
    unsigned int SpriteDrawShadowList0[3] = {0};
    unsigned int SpriteUnDrawList0[3] = {0};
    unsigned int SpriteDrawShadowList1[3] = {0};
    unsigned int SpriteUnDrawList1[3] = {0};
    unsigned int SpriteDrawList0[6] = {0};
    unsigned int SpriteDrawList1[6] = {0};
    unsigned int SpriteDrawListAll[14] = {0};
    unsigned int SpriteUnDrawListAll[14] = {0};

    return SpriteDrawShadowList0[i] + SpriteUnDrawList0[i] + SpriteDrawShadowList1[i] +
           SpriteUnDrawList1[i] + SpriteDrawList0[i] + SpriteDrawList1[i] + SpriteDrawListAll[i] +
           SpriteUnDrawListAll[i];
}




































































































































void MGTMKMenuChoise(unsigned int id)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned int i;
#ifdef VERSION_PAL
    unsigned int Num;
#endif


    MGInitSpriteForTMKMenu();


    switch (id)
    {
    case 0:
    {

#ifdef VERSION_PAL
        unsigned int SpriteDrawShadowList[4] = {34, 35, 90, 101};
#else
        unsigned int SpriteDrawShadowList[3] = {34, 35, 90};
#endif









#ifdef VERSION_PAL
        unsigned int SpriteDrawList[8] = {40, 41, 46, 47, 93, 96, 103, 105};
#else
        unsigned int SpriteDrawList[6] = {40, 41, 46, 47, 93, 96};
#endif












#ifdef VERSION_PAL
        unsigned int SpriteUnDrawList[7] = {52, 53, 99, 107, 101, 103, 105};
#else
        unsigned int SpriteUnDrawList[3] = {52, 53, 99};
#endif









#ifdef VERSION_PAL
        Num = 4;
        if (GameSt.TextLanguage != TEXT_GERMAN)
        {
            Num -= 1;
        }
        for (i = 0; i < Num; i++)
#else
        for (i = 0; i < 3; i++)
#endif
        {
#ifndef VERSION_PAL
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
#endif
            lpSprite->a_sprite[SpriteDrawShadowList[i]].col[3] = 128;
        }


#ifdef VERSION_PAL
        Num = 8;
        if (GameSt.TextLanguage != TEXT_GERMAN)
        {
            Num -= 2;
        }
        for (i = 0; i < Num; i++)
#else
        for (i = 0; i < 6; i++)
#endif
        {
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 128;
            lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 4;
        }


#ifdef VERSION_PAL
        Num = 7;
        if (GameSt.TextLanguage == TEXT_GERMAN)
        {
            Num -= 3;
        }
        for (i = 0; i < Num; i++)
#else
        for (i = 0; i < 3; i++)
#endif
        {
            lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
        }

        break; }
    case 2:
    {

        unsigned int SpriteDrawShadowList[3] = {32, 33, 89};









        unsigned int SpriteDrawList[6] = {38, 39, 44, 45, 92, 95};












        unsigned int SpriteUnDrawList[3] = {50, 51, 98};









        for (i = 0; i < 3; i++)
        {
#ifndef VERSION_PAL
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
#endif
            lpSprite->a_sprite[SpriteDrawShadowList[i]].col[3] = 128;
        }


        for (i = 0; i < 6; i++)
        {
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 128;
            lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 4;
        }


        for (i = 0; i < 3; i++)
        {
            lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
        }

        break; }
    case 1:
    {

#ifdef VERSION_PAL
        unsigned int SpriteDrawShadowList[4] = {36, 37, 91, 102};
#else
        unsigned int SpriteDrawShadowList[3] = {36, 37, 91};
#endif









#ifdef VERSION_PAL
        unsigned int SpriteDrawList[8] = {42, 43, 48, 49, 94, 97, 104, 106};
#else
        unsigned int SpriteDrawList[6] = {42, 43, 48, 49, 94, 97};
#endif












#ifdef VERSION_PAL
        unsigned int SpriteUnDrawList[7] = {54, 55, 100, 108, 102, 104, 106};
#else
        unsigned int SpriteUnDrawList[3] = {54, 55, 100};
#endif









#ifdef VERSION_PAL
        Num = 4;
        if (GameSt.TextLanguage != TEXT_GERMAN)
        {
            Num -= 1;
        }
        for (i = 0; i < Num; i++)
#else
        for (i = 0; i < 3; i++)
#endif
        {
#ifndef VERSION_PAL
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
#endif
            lpSprite->a_sprite[SpriteDrawShadowList[i]].col[3] = 128;
        }


#ifdef VERSION_PAL
        Num = 8;
        if (GameSt.TextLanguage != TEXT_GERMAN)
        {
            Num -= 2;
        }
        for (i = 0; i < Num; i++)
#else
        for (i = 0; i < 6; i++)
#endif
        {
            lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y - 4;
            lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height + 8;
            lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 128;
            lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 4;
        }


#ifdef VERSION_PAL
        Num = 7;
        if (GameSt.TextLanguage == TEXT_GERMAN)
        {
            Num -= 3;
        }
        for (i = 0; i < Num; i++)
#else
        for (i = 0; i < 3; i++)
#endif
        {
            lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
        }

        break;
    }
    }
}









static void MGInitSpriteForTopMenu(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned int i;


    unsigned int SpriteDrawList[8] = {21, 22, 27, 28, 75, 76, 81, 82};














    unsigned int SpriteUnDrawList[8] = {23, 24, 25, 26, 77, 78, 79, 80};














    for (i = 0; i < 8; i++)
    {
        lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x;
        lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y;
        lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width;
        lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height;
        lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 1;
        lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 64;
    }


    for (i = 0; i < 8; i++)
    {
#ifdef VERSION_PAL
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_x = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_pos_x;
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_y = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_pos_y;
        lpSprite->a_sprite[SpriteUnDrawList[i]].width = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_width;
        lpSprite->a_sprite[SpriteUnDrawList[i]].height = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_height;
#else
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x;
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y;
        lpSprite->a_sprite[SpriteUnDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width;
        lpSprite->a_sprite[SpriteUnDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height;
#endif
        lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
    }
}

















































































static void MGInitSpriteForTMKMenu(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    unsigned int i;
#ifdef VERSION_PAL
    unsigned int Num;
#endif


#ifdef VERSION_PAL
    unsigned int SpriteDrawList[22] = {32, 33, 34, 35, 36, 37, 50, 51, 52, 53, 54,
                                       55, 89, 90, 91, 98, 99, 100, 101, 102, 107, 108};
#else
    unsigned int SpriteDrawList[18] = {32, 33, 34, 35, 36, 37, 50, 51, 52,
                                       53, 54, 55, 89, 90, 91, 98, 99, 100};
#endif























#ifdef VERSION_PAL
    unsigned int SpriteUnDrawList[26] = {38, 39, 40, 41, 42, 43, 44, 45, 46,
                                         47, 48, 49, 92, 93, 94, 95, 96, 97,
                                         103, 104, 105, 106, 101, 102, 107, 108};
#else
    unsigned int SpriteUnDrawList[18] = {38, 39, 40, 41, 42, 43, 44, 45, 46,
                                         47, 48, 49, 92, 93, 94, 95, 96, 97};
#endif























#ifdef VERSION_PAL
    Num = 22;
    if (GameSt.TextLanguage != TEXT_GERMAN)
    {
        Num -= 4;
    }
    for (i = 0; i < Num; i++)
#else
    for (i = 0; i < 18; i++)
#endif
    {
        lpSprite->a_sprite[SpriteDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x;
        lpSprite->a_sprite[SpriteDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y;
        lpSprite->a_sprite[SpriteDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width;
        lpSprite->a_sprite[SpriteDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height;
        lpSprite->a_sprite[SpriteDrawList[i]].draw_sw = 1;
        lpSprite->a_sprite[SpriteDrawList[i]].col[3] = 64;
    }


#ifdef VERSION_PAL
    Num = 26;
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        Num -= 4;
    }
    for (i = 0; i < Num; i++)
#else
    for (i = 0; i < 18; i++)
#endif
    {
#ifdef VERSION_PAL
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_x = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_pos_x;
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_y = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_pos_y;
        lpSprite->a_sprite[SpriteUnDrawList[i]].width = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_width;
        lpSprite->a_sprite[SpriteUnDrawList[i]].height = lpSprite->a_sprite[SpriteUnDrawList[i]].bk_height;
#else
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_x = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_x;
        lpSprite->a_sprite[SpriteUnDrawList[i]].pos_y = lpSprite->a_sprite[SpriteDrawList[i]].bk_pos_y;
        lpSprite->a_sprite[SpriteUnDrawList[i]].width = lpSprite->a_sprite[SpriteDrawList[i]].bk_width;
        lpSprite->a_sprite[SpriteUnDrawList[i]].height = lpSprite->a_sprite[SpriteDrawList[i]].bk_height;
#endif
        lpSprite->a_sprite[SpriteUnDrawList[i]].draw_sw = 0;
    }
}








void MGInitReturnSGHMenuFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    unsigned char draw_sw[SPRITE_NUM] = {
        0, 2, 3, 0, 0, 3, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 2, 2, 0, 0, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0,
        2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
#ifdef VERSION_PAL
        0, 0, 2, 2, 2, 0, 0, 0, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0};
#else
        0, 0, 2, 2, 2, 0, 0, 0, 2, 2, 2, 0, 2, 0, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0};
#endif






























































































































#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        draw_sw[101] = draw_sw[90];
        draw_sw[102] = draw_sw[91];
        draw_sw[103] = draw_sw[93];
        draw_sw[104] = draw_sw[94];
        draw_sw[105] = draw_sw[96];
        draw_sw[106] = draw_sw[97];
        draw_sw[107] = draw_sw[99];
        draw_sw[108] = draw_sw[100];
    }
#endif
    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (draw_sw[i] == 7)
        {
            if (lpSprite->a_sprite[i].draw_sw == 1 || lpSprite->a_sprite[i].draw_sw == 4)
            {
                draw_sw[i] = 3;
            }
            else
            {
                draw_sw[i] = 0;
            }
        }

        if (draw_sw[i] == 5)
        {
            continue;
        }

        lpSprite->a_sprite[i].draw_sw = draw_sw[i];
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            lpSprite->a_sprite[i].anime_col[3] = lpSprite->a_sprite[i].col[3];
            if (lpSprite->a_sprite[i].anime_col[3] > 127) lpSprite->a_sprite[i].anime_col[3] = 127;
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            lpSprite->a_sprite[i].anime_col[3] = 0;
        }
    }


    MGSetSpriteZPos(0);
}
