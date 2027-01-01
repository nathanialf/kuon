#include "Anim.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "Riddle.h"
#include "Script.h"
#include "sce/libvu0.h"

static void InitS0031Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0031Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0031Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0031Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0031Event001(EVENT_MNG_ST *lpEvent);
static void ActiS0031Event001(EVENT_MNG_ST *lpEvent, unsigned int Id);















































void SetEventFuncS0031(void)
{
    EventMngSt[0].InitFunc = InitS0031Event000;
    EventMngSt[0].PlayFunc = PlayS0031Event000;
    EventMngSt[0].ActiFunc = ActiS0031Event000;
    EventMngSt[1].InitFunc = InitS0031Event001;
    EventMngSt[1].PlayFunc = PlayS0031Event001;
    EventMngSt[1].ActiFunc = ActiS0031Event001;
}









#ifdef VERSION_PAL
static void InitS0031Event000(EVENT_MNG_ST *lpEvent)
{
    SetEventFlag(1360);
    SetEventFlag(1026);
}
#else
static void InitS0031Event000(EVENT_MNG_ST *lpEvent) {}
#endif






static void PlayS0031Event000(EVENT_MNG_ST *lpEvent)
{
    switch (lpEvent->State[0]) {
    case 1:
        if (KnMsgMng_CheckMsgNone()) {
            if (!KnMsgMng_GetSelectNum()) {
                SetMyControlOff();
                SetMyDizzy(0);
                SetRiddleMode(1);
                lpEvent->State[0] = 2;
            }
            else {
                lpEvent->State[0] = 0;
            }
        }
        break;

    case 2: {
        int Result = GetRiddleResult();
        if (Result != -1) {
            if (Result) {
                SetEventFlag(1360);
                SetEventFlag(1026);
                ResetEventFlag(1027);
                ResetEventFlag(1549);
                ChangeAnimParam(EventMngSt[1].lpMdl[0], 0, 0.0f);
                EventMngSt[1].State[1] = 3;
                KnMsgMng_SendMsgEx(430070, 1, 0);
            }
            SetMyControlOn();
            SetMyDizzy(1);
            lpEvent->State[0] = 0;
        }
        break;
    }
    }
}






static void ActiS0031Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{

    if (!lpEvent->State[0]) {


        if (GameSt.PlayerId != 2) {
            if (!CheckEventFlag(1360)) {
                KnMsgMng_SendMsgEx(430046, 1, KUON_MSG__USER_DATA__PLAYER_RESTART_OFF);
                KnMsgMng_SendMsgEx(430047, 1, 0);
                lpEvent->State[0] = 1;
            }
            else {
                KnMsgMng_SendMsgEx(430071, 1, 0);
            }
        }
        else
            KnMsgMng_SendMsgEx(430048, 1, 0);
    }
}







static void InitS0031Event001(EVENT_MNG_ST *lpEvent)
{
    lpEvent->lpMdl[0] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 10) + MDLMNG_OBJ];
    lpEvent->lpMdl[3] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 2) + MDLMNG_OBJ];
    lpEvent->lpMdl[3]->HitOff = 1;

    if (GameSt.PlayerId != 2) {
        if (!CheckEventFlag(1360)) {

            SetEventFlag(1027);
            lpEvent->State[1] = 1;
        }

        else if (!CheckEventFlag(1361)) {

            ResetEventFlag(1027);
            lpEvent->State[1] = 3;
        }

        else {
            SetEventFlag(1027);
            lpEvent->State[1] = 7;
            ChangeAnimParam(lpEvent->lpMdl[0], 31, 0.0f);
            lpEvent->lpMdl[0]->HitOff = 1;
            lpEvent->lpMdl[3]->HitOff = 0;

            if (!CheckEventFlag(1362)) {
                EasyEneAppear(1);
                lpEvent->lpMdl[1] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 1) + MDLMNG_ENE];
            }
            if (!CheckEventFlag(1363)) {
                EasyEneAppear(2);
                lpEvent->lpMdl[2] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 2) + MDLMNG_ENE];
            }
        }













    } else {
        struct _mdlmng *lpItem;

        lpItem = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ITEM, 1) + MDLMNG_ITEM];
        FreeMdlMng(lpItem);
        lpItem = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ITEM, 3) + MDLMNG_ITEM];
        FreeMdlMng(lpItem);


        SetEventFlag(1027);
        lpEvent->State[1] = 7;
        ChangeAnimParam(lpEvent->lpMdl[0], 30, 0.0f);
        lpEvent->lpMdl[0]->HitOff = 1;
        lpEvent->lpMdl[3]->HitOff = 0;
    }
}






static void PlayS0031Event001(EVENT_MNG_ST *lpEvent)
{
    switch (lpEvent->State[0]) {
    case 1:
        if (KnMsgMng_CheckMsgNone())
            lpEvent->State[0] = 0;
        break;
    }


    switch (lpEvent->State[1]) {
    case 1:
        if (Math_GetDist2(lpEvent->lpMdl[0]->Pos, MdlMng[MDLMNG_MY].Pos) < 3.0f * 3.0f) {
            ChangeAnimParam(lpEvent->lpMdl[0], 40, 0.0f);
            lpEvent->State[1] = 2;
        }
        break;
    case 2:
        if (Math_GetDist2(lpEvent->lpMdl[0]->Pos, MdlMng[MDLMNG_MY].Pos) > 3.2f * 3.2f) {
            ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
            lpEvent->State[1] = 1;
        }
        break;
    case 3:
        if (CheckSquareRange(MdlMng[MDLMNG_MY].Pos, (sceVu0FVECTOR){-29.0f, -14.0f, -26.0f, -9.0f})) {
            lpEvent->State[1] = 4;

            if (!CheckEventFlag(1362)) {
                EasyEneAppear(1);
                lpEvent->lpMdl[1] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 1) + MDLMNG_ENE];
            }
            if (!CheckEventFlag(1363)) {
                EasyEneAppear(2);
                lpEvent->lpMdl[2] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 2) + MDLMNG_ENE];
            }
        }

        break;
    case 4:
        if (MdlMng[MDLMNG_MY].Pos[0] < -29.0f) {
            lpEvent->State[1] = 5;
        }
        break;
    case 5:
        if (CheckSquareRange(MdlMng[MDLMNG_MY].Pos, (sceVu0FVECTOR){-29.0f, -14.0f, -26.0f, -9.0f})) {
            lpEvent->State[1] = 4;
        }
        else if (Math_GetDist2(lpEvent->lpMdl[0]->Pos, MdlMng[MDLMNG_MY].Pos) > 3.0f * 3.0f) {
            int i;

            lpEvent->State[1] = 7;
            for (i = 1; i <= 2; i++) {
                if (lpEvent->lpMdl[i] && !CheckEneDead(lpEvent->lpMdl[i]) &&
                    !CheckEneFlick(lpEvent->lpMdl[i])) {
                    ENECTRL *lpCtrl = lpEvent->lpMdl[i]->lpCtrlSt;
                    lpCtrl->func.SetActFunc[ENEACT_FREE](lpEvent->lpMdl[i], lpCtrl, 98);
                    lpEvent->lpMdl[i]->Pos[0] = -28.5f;
                    lpEvent->lpMdl[i]->Pos[1] = -0.752f;
                    lpEvent->lpMdl[i]->Pos[2] = -10.5f;
                    lpEvent->lpMdl[i]->Ang[1] = PI / 2.0f;
                    ChangeAnimParam(lpEvent->lpMdl[i], 98, 0.0f);
                    lpEvent->lpMdl[0]->HitOff = 1;
                    lpEvent->lpMdl[3]->HitOff = 0;
                    ChangeAnimParam(lpEvent->lpMdl[0], 30, 0.0f);
                    lpEvent->State[1] = 6;
                    lpEvent->State[2] = i;
                    SetEventFlag(1027);
                    SetEventFlag(1361);
                    break;
                }
            }
        }
        break;


    case 6:
        if (CheckAnimEndFrame(lpEvent->lpMdl[lpEvent->State[2]]->lpAnimCtrl)) {

            ((ENECTRL *)lpEvent->lpMdl[lpEvent->State[2]]->lpCtrlSt)->func.freeEnd = 1;
            lpEvent->State[1] = 7;
        }

        break;
    }


    if (lpEvent->lpMdl[1] && CheckEneDead(lpEvent->lpMdl[1]))
        SetEventFlag(1362);
    if (lpEvent->lpMdl[2] && CheckEneDead(lpEvent->lpMdl[2]))
        SetEventFlag(1363);
}






static void ActiS0031Event001(EVENT_MNG_ST *lpEvent, unsigned int Id)
{

    if (!lpEvent->State[0]) {


        KnMsgMng_SendMsgEx(430049, 1, KUON_MSG__USER_DATA__PLAYER_RESTART_OFF);
        KnMsgMng_SendMsgEx(430050, 1, 0);
        lpEvent->State[0] = 1; }
}
