#include "sghMarker.h"
#include "../../Model.h"
#include "sghEneThk.h"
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


    lpMdlMng = &MdlMng[191 + komaID_];


    knum = pMap->knumlist.map[playerID_].knum[tgtID_];
    h = knum / 4;
    d = knum % 4;





    pPos = paPosList[playerID_ == 0 ? tgtID_ : 25 - tgtID_];


    lpMdlMng->Pos[0] = pPos[0];
    lpMdlMng->Pos[1] = pPos[1] - 0.027f * h;
    lpMdlMng->Pos[2] = pPos[2] - 0.1f * d;
    lpMdlMng->Pos[3] = pPos[3];


    lpMdlMng->bErase = 0;

}












void sghMarker_SetActPossible(unsigned char mkrID_, unsigned char komaID_, unsigned char dice_,
                              unsigned char playerID_)
{

    SGHPOSLIST tmplist = {0};



    tmplist.pos[0] = komaID_;
    tmplist.pos[1] = 0xFF;
    tmplist = sghEneThk_GetActIsPossible(&tmplist, dice_);

    if (tmplist.pos[0] != 0xFF)
    {
        sghMarker_SetTgtPos(mkrID_, komaID_ + dice_, playerID_);
    }

}

int sghMarker_GetTgtPosNum(void)
{
    int tgt_num = 0;












    if (MdlMng[191].bErase == 0)
    {
        tgt_num++;
    }
    if (MdlMng[192].bErase == 0)
    {
        tgt_num++;
    }

    return tgt_num;
}













void sghMarker_MarkerClear(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[191];
    lpMdlMng[0].bErase = 1;

    lpMdlMng[1].bErase = 1;
}
