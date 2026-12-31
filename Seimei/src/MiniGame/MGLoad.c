#include "MGLoad.h"
#ifdef VERSION_PAL
#include "Main.h"
#endif
#include "Memory.h"
#include "MiniGame.h"
#include "Model.h"
#include "Tex.h"
#include "FileType.h"
/* The picture of each sprite, in the order of MG_SPRITE_DRAW's table. */
static char szTexFileName[TEX_NUM][255] = {
#include "MGLoad/szTexFileName.inc"
};

static void *lpMiniTexList;




























































void MGLoadTexture(void)
{
#ifdef VERSION_PAL
    switch (GameSt.TextLanguage) {
    case TEXT_FRENCH:
        ReadTexList("mini/mini2_F.tex", &lpMiniTexList, FILETYPE_TEX_LIST, 0);
        break;
    case TEXT_GERMAN:
        ReadTexList("mini/mini2_G.tex", &lpMiniTexList, FILETYPE_TEX_LIST, 0);
        break;
    default:
        ReadTexList("mini/mini2.tex", &lpMiniTexList, FILETYPE_TEX_LIST, 0);
        break;
    }
#else
    ReadTexList("mini/mini2.tex", &lpMiniTexList, FILETYPE_TEX_LIST, 0);
#endif
}






void MGLoadSetTexId(void *lpSpriteDraw)
{
    MG_SPRITE_DRAW *lpSprite;
    TEX_MNG *lpTexMng;
    int i;

    lpSprite = lpSpriteDraw;








    for (i = 0; i < TEX_NUM; i++) {
        lpTexMng = GetTexMngByName(0, szTexFileName[i]);
        lpSprite->a_sprite[i].id = lpTexMng->id;
    }


}






void MGFreeTexture(void)
{

    FreeTexList(lpMiniTexList);


    MemFree(lpMiniTexList);
    lpMiniTexList = 0;
}






void MGLoadModel(void)
{
    ReadMdlBndFile("mini/sai.bnd", 0, 0);
    ReadMdlBndFile("mini/koma_b.bnd", 1, 0);
    ReadMdlBndFile("mini/koma_w.bnd", 2, 0);
    ReadMdlBndFile("mini/koma_r.bnd", 3, 0);
    ReadMdlBndFile("mini/ougi_w.bnd", 4, 0);
    ReadMdlBndFile("mini/ougi_l.bnd", 5, 0);
    ReadMdlBndFile("mini/komakage.bnd", 6, 0);
    ReadMdlBndFile("mini/ita.bnd", 76, 0);
}






void MGFreeModel(void)
{
    FreeMdlData(&MdlData[0], 1);
    FreeMdlData(&MdlData[1], 1);
    FreeMdlData(&MdlData[2], 1);
    FreeMdlData(&MdlData[3], 1);
    FreeMdlData(&MdlData[4], 1);
    FreeMdlData(&MdlData[5], 1);
    FreeMdlData(&MdlData[6], 1);
    FreeMdlData(&MdlData[76], 1);
}
