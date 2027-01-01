#include "Anim.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "MovePath.h"
#include "Object.h"
#include "Script.h"
#include "sce/libvu0.h"
#include "sce/math.h"

static void InitS0033Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0033Event000(EVENT_MNG_ST *lpEvent);







































void SetEventFuncS0033(void)
{
    EventMngSt[0].InitFunc = InitS0033Event000;
    EventMngSt[0].PlayFunc = PlayS0033Event000;
}






static void InitS0033Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;



    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 22);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];


    if (GameSt.PlayerId || CheckEventFlag(1347)) {
        FreeMdlMng(lpEvent->lpMdl[0]);
        lpEvent->State[0] = 3;
    }
    else {
        ChangeAnimParam(lpEvent->lpMdl[0], 5, 0.0f);
        lpEvent->lpMdl[0]->HitSize = 0.5f;
        lpEvent->lpMdl[0]->Pos[0] = 3.2f;
        lpEvent->lpMdl[0]->Pos[2] = -30.8f;
    }
}






static void PlayS0033Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    sceVu0FVECTOR Center = {4.1f, 0.0f, -28.0f, 1.0f};

    switch (lpEvent->State[0]) {
    case 0:
        if (++lpEvent->State[1] == 40) {
            lpEvent->State[0] = 1;
            lpEvent->State[1] = 0;
        }
        else {
            float xx, zz, Ang;

            xx = lpEvent->lpMdl[0]->Pos[0] - Center[0];
            zz = lpEvent->lpMdl[0]->Pos[2] - Center[2];
            Ang = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEvent->lpMdl[0]->Ang[1] = NORMALIZE_ANGLE(Ang + PI);
        }
        break;
    case 1:
        if (lpMy->Pos[0] < 8.6f && lpMy->Pos[2] < -23.0f) {
            float xx, zz, Ang, MyAng, AngDist;


            xx = Center[0] - lpMy->Pos[0];
            zz = Center[2] - lpMy->Pos[2];
            MyAng = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            xx = sinf(MyAng);
            zz = cosf(MyAng);

            xx = lpEvent->lpMdl[0]->Pos[0] - Center[0];
            zz = lpEvent->lpMdl[0]->Pos[2] - Center[2];
            Ang = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEvent->lpMdl[0]->Ang[1] = NORMALIZE_ANGLE(Ang + PI);

            AngDist = Math_GetAngleDist(Ang, MyAng);


            if (lpEvent->lpMdl[0]->IndexAnim == 5) {
                if (AngDist > DEG2RAD(20.0f)) {
                    ChangeAnimParam(lpEvent->lpMdl[0], 8, 0.0f);
                }
                else if (AngDist < DEG2RAD(-20.0f)) {
                    ChangeAnimParam(lpEvent->lpMdl[0], 7, 0.0f);
                }
            }
            else {
                if (DEG2RAD(-20.0f) <= AngDist && AngDist <= DEG2RAD(20.0f)) {

                    ChangeAnimParam(lpEvent->lpMdl[0], 5, 0.0f);
                }
            }


            if (DEG2RAD(153.0f) < Ang || DEG2RAD(-150.0f) > Ang) {


                SetObjMovePath(lpEvent->lpMdl[0], 1, 2, 5);

                ((PATH_MNG *)lpEvent->lpMdl[0]->lpPathMng)->AngCorrect = 3.0f;
                lpEvent->State[0] = 2;
            }
        }
        else {
            if (lpEvent->lpMdl[0]->IndexAnim != 5) {
                ChangeAnimParam(lpEvent->lpMdl[0], 5, 0.0f);
            }
        }
        break;

    case 2:
        if (lpMy->Pos[2] >= -23.0f || !lpEvent->lpMdl[0]->lpPathMng) {
            FreeMdlMng(lpEvent->lpMdl[0]);
            SetEventFlag(1347);
            lpEvent->State[0] = 3;
        }
        break;
    }
}
