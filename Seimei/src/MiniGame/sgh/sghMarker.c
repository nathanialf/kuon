#include "sghMarker.h"
#include "../../Model.h"
#include "../MiniGame.h"
#include "sghEneThk.h"
#include "sghKoma.h"
#include "sghMap.h"




































void sghMarker_SetTgtPos(unsigned char komaID_, unsigned char tgtID_, unsigned char playerID_)
{
    struct _mdlmng *lpMdlMng;
    SGHMAP *pMap = sghMap_GetMainTblMap();
    sceVu0FVECTOR *paPosList = pMap->kposlist;
    float *pPos = 0;
    unsigned int knum = 0;
    int h = 0;
    int d = 0;


    lpMdlMng = &MdlMng[MARKER_MDLMNG_TOP + komaID_];


    knum = pMap->knumlist.map[playerID_].knum[tgtID_];
    h = knum / KOMA_STACK;
    d = knum % KOMA_STACK;





    pPos = paPosList[playerID_ == 0 ? tgtID_ : MAP_NUM - tgtID_];


    lpMdlMng->Pos[0] = pPos[0];
    lpMdlMng->Pos[1] = pPos[1] - KOMA_HIGH * h;
    lpMdlMng->Pos[2] = pPos[2] - KOMA_WIDTH * d;
    lpMdlMng->Pos[3] = pPos[3];


    lpMdlMng->bErase = 0;

}












void sghMarker_SetActPossible(unsigned char mkrID_, unsigned char komaID_, unsigned char dice_,
                              unsigned char playerID_)
{

    SGHPOSLIST tmplist = {0};



    tmplist.pos[0] = komaID_;
    tmplist.pos[1] = POS_END;
    tmplist = sghEneThk_GetActIsPossible(&tmplist, dice_);

    if (tmplist.pos[0] != POS_END)
    {
        sghMarker_SetTgtPos(mkrID_, komaID_ + dice_, playerID_);
    }

}

int sghMarker_GetTgtPosNum(void)
{
    int tgt_num = 0;












    if (MdlMng[MARKER_MDLMNG_TOP].bErase == 0)
    {
        tgt_num++;
    }
    if (MdlMng[MARKER_MDLMNG_TOP + 1].bErase == 0)
    {
        tgt_num++;
    }

    return tgt_num;
}













void sghMarker_MarkerClear(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[MARKER_MDLMNG_TOP];
    lpMdlMng[0].bErase = 1;

    lpMdlMng[1].bErase = 1;
}
