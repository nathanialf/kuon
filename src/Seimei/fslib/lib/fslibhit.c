#include "fslibhit.h"
#include "hit_info.h"

/*
 * The link removed the functions of the other shapes: nothing calls them and the image has no code
 * of them. .debug keeps the shapes and their hits, which no function left uses; 247 lines are free
 * here. The names follow the function below; how many there were and what the members were used for
 * is not known.
 */
void fsHit_GetHitPolygonSphere(struct __fshit_sphere_st *pSp,
                               struct __fshit_hit_sphere_st *pH) /* derived name */
{
    pH->depth = pSp->R;
}

void fsHit_GetHitPolygonCylinder(struct __fshit_cylinder_st *pCy,
                                 struct __fshit_hit_cylinder_st *pH) /* derived name */
{
    pH->depth = pCy->R;
}

void fsHit_GetHitPolygonYCylinder(struct __fshit_ycylinder_st *pYc,
                                  struct __fshit_hit_ycylinder_st *pH) /* derived name */
{
    pH->depth = pYc->R;
}

void fsHit_GetHitPolygonCapsule(struct __fshit_capsule_st *pCa,
                                struct __fshit_hit_capsule_st *pH) /* derived name */
{
    pH->depth = pCa->R;
}





















































































































































































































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
