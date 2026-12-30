#include "fslibhit.h"
#include "hit_info.h"

int fsHit_GetHitPolygonLine(struct __fshit_polygon_st *pPo, struct __fshit_line_st *pL,
                            struct __fshit_hit_line_st *pHL)
{
    float tt;

    if (GetHitLinePolygon(pL->P, pL->V, pPo->P1, pPo->V12, pPo->V13, &tt)) {
        if (pHL) {
            pHL->t1 = tt;
            pHL->t2 = tt;
        }

        return 1;
    }

    return 0;
}
