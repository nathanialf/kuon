#include "Anim.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "Script.h"

static void InitS0034Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0034Event000(EVENT_MNG_ST *lpEvent);





























void SetEventFuncS0034(void)
{
    EventMngSt[0].InitFunc = InitS0034Event000;
    EventMngSt[0].PlayFunc = PlayS0034Event000;
}






static void InitS0034Event000(EVENT_MNG_ST *lpEvent)
{


    if (GameSt.PlayerId == 1) {


        struct _mdlmng *lpObj = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 10) + MDLMNG_OBJ];
        FreeMdlMng(lpObj);

        lpEvent->lpMdl[0] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 2) + MDLMNG_OBJ];

        if (!CheckEventFlag(1365)) {
            EasyEneAppear(4);
            lpEvent->lpMdl[1] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 4) + MDLMNG_ENE];
        }

        if (!CheckEventFlag(1364)) {
            if (lpEvent->lpMdl[1] && !CheckEneDead(lpEvent->lpMdl[1])) {
                ENECTRL *lpCtrl = lpEvent->lpMdl[1]->lpCtrlSt;
                lpCtrl->func.SetActFunc[ENEACT_FREE](lpEvent->lpMdl[1], lpCtrl, 82);
                lpCtrl->FreeDamage = 1;
                ChangeAnimParam(lpEvent->lpMdl[1], 82, 0.0f);
            }
            ChangeAnimParam(lpEvent->lpMdl[0], 30, 0.0f);
            lpEvent->State[1] = 1;
        }

        else if (lpEvent->lpMdl[1] && !CheckEneDead(lpEvent->lpMdl[1]) &&
                 !CheckEneFlick(lpEvent->lpMdl[1])) {
            lpEvent->lpMdl[1]->Pos[0] = 32.6f;
            lpEvent->lpMdl[1]->Pos[1] = 0.0f;
            lpEvent->lpMdl[1]->Pos[2] = -29.2f;
            lpEvent->lpMdl[1]->Ang[1] = DEG2RAD(15.9f);
        }
    }
}






static void PlayS0034Event000(EVENT_MNG_ST *lpEvent)
{
    if (GameSt.PlayerId == 1) {



        switch (lpEvent->State[1]) {
        case 1: {

            ENECTRL *lpCtrl = lpEvent->lpMdl[1]->lpCtrlSt;
            float Dist = CheckMyDash(&MdlMng[MDLMNG_MY]) ? 9.0f : 4.0f;
            if (lpCtrl->func.actID == ENEACT_DAMAGE) {
                ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
                lpEvent->State[1] = 3;
                SetEventFlag(1364);
                break;
            }


#ifndef VERSION_JPN
            if (lpCtrl->func.actID == ENEACT_DEAD) {
                ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
                lpEvent->State[1] = 0;
                SetEventFlag(1364);
                break;
            }
#endif

            if (Math_GetDist2(lpEvent->lpMdl[0]->Pos, MdlMng[MDLMNG_MY].Pos) < Dist) {








                ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
                ChangeAnimParam(lpEvent->lpMdl[1], 83, 0.0f);
                lpEvent->State[1] = 2;

                SetEventFlag(1364);
                break;
            }

            if (lpEvent->State[2] != lpEvent->lpMdl[0]->bEraseByMapDraw && lpEvent->State[2]) {



                SetAnimFrame(lpEvent->lpMdl[0]->lpAnimCtrl, ((struct _animCtrl *)lpEvent->lpMdl[1]->lpAnimCtrl)->NumFrame);
            }
            lpEvent->State[2] = lpEvent->lpMdl[0]->bEraseByMapDraw;

        } break;


        case 2:
            if (CheckAnimEndFrame(lpEvent->lpMdl[1]->lpAnimCtrl)) {

                ((ENECTRL *)lpEvent->lpMdl[1]->lpCtrlSt)->func.freeEnd = 1;
                lpEvent->State[1] = 0;
            }

            break;
        case 3: {

            ENECTRL *lpCtrl = lpEvent->lpMdl[1]->lpCtrlSt;
            if (lpCtrl->func.actID != ENEACT_DAMAGE) {
                lpCtrl->func.SetActFunc[ENEACT_FREE](lpEvent->lpMdl[1], lpCtrl, 83);
                lpCtrl->FreeDamage = 0;
                ChangeAnimParam(lpEvent->lpMdl[1], 83, 0.0f);
                lpEvent->State[1] = 2;
            }
        } break;
        }



        if (lpEvent->lpMdl[1] && CheckEneDead(lpEvent->lpMdl[1])) {
            SetEventFlag(1365); } }
}
