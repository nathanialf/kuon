#include "sghEne.h"









































SGHACTLIST sghEneThinking(SGHDICE *dice_)
{
    unsigned int outside_num;
    SGHACTLIST act = {0};


    outside_num = sghEneThk_GetOutSideKomaNum();



    /* The more pieces wait off the board, the more dice go to bringing them on. */
    switch (outside_num)
    {



    case 0:

        act = sghEneThk_ThinkNomal(dice_);

        break;




    case 1:

        act = sghEneThk_ThinkOutSideOnce(dice_);

        break;




    case 2:

        act = sghEneThk_ThinkOutSide(dice_);

        break;





    default:

        act = sghEneThk_ThinkOutSide(dice_);

        break;
    }



    return act;
}
