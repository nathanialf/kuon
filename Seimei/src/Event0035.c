#include "Anim.h"
#include "Camera.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "Script.h"
#include "sfx/Sfx.h"

static void InitS0035Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0035Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0035Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0035Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0035Event001(EVENT_MNG_ST *lpEvent);
static void ActiS0035Event001(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0035Event005(EVENT_MNG_ST *lpEvent);
static void PlayS0035Event005(EVENT_MNG_ST *lpEvent);









































































void SetEventFuncS0035(void)
{
    EventMngSt[0].InitFunc = InitS0035Event000;
    EventMngSt[0].PlayFunc = PlayS0035Event000;
    EventMngSt[0].ActiFunc = ActiS0035Event000;
    EventMngSt[1].InitFunc = InitS0035Event001;
    EventMngSt[1].PlayFunc = PlayS0035Event001;
    EventMngSt[1].ActiFunc = ActiS0035Event001;
    EventMngSt[5].InitFunc = InitS0035Event005;
    EventMngSt[5].PlayFunc = PlayS0035Event005;
}






static void InitS0035Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    struct _mdlmng *lpItem = &MdlMng[MDLMNG_ITEM];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 17);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 19);
    lpEvent->lpMdl[1] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, 1);
    lpEvent->lpMdl[2] = &lpItem[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 20);
    lpEvent->lpMdl[3] = &lpObj[ObjIndex];

    if (GameSt.PlayerId) {

        FreeMdlMng(lpEvent->lpMdl[0]);
        FreeMdlMng(lpEvent->lpMdl[1]);
        FreeMdlMng(lpEvent->lpMdl[2]);
        lpEvent->State[0] = 0;
    }
    else if (!CheckEventFlag(1347)) {

        FreeMdlMng(lpEvent->lpMdl[0]);
        FreeMdlMng(lpEvent->lpMdl[1]);
        FreeMdlMng(lpEvent->lpMdl[2]);
        FreeMdlMng(lpEvent->lpMdl[3]);
        lpEvent->State[0] = 0;
    }
    else if (CheckEventFlag(1348)) {

        SFX_Create_OnAng(712, lpEvent->lpMdl[0]->Pos, V0);

        FreeMdlMng(lpEvent->lpMdl[0]);

        if (CheckEventFlag(1349)) {

            FreeMdlMng(lpEvent->lpMdl[1]);
        }
    }

    else {
        SFX_Create_OnAng(712, lpEvent->lpMdl[0]->Pos, V0);

        lpEvent->lpMdl[1]->bErase = 1;

        lpEvent->lpMdl[3]->bErase = 1;
        lpEvent->State[0] = 1;
    }
}






static void PlayS0035Event000(EVENT_MNG_ST *lpEvent)
{
    int CamIndex;

    switch (lpEvent->State[0]) {
    case 1:
        if (GetCamInfo()->nowIndex == 0) {
            lpEvent->State[0] = 2;
        }
        break;
    case 2:

        CamIndex = GetCamInfo()->nowIndex;
        if (CamIndex == 1 || CamIndex == 3 || CamIndex == 7) {

            FreeMdlMng(lpEvent->lpMdl[0]);

            lpEvent->lpMdl[1]->bErase = 0;

            lpEvent->lpMdl[3]->bErase = 0;
            SetEventFlag(1348);
            lpEvent->State[0] = 3;
        }
        break;

    case 3:
        break;
    }
}






static void ActiS0035Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (lpEvent->lpMdl[0]->bUse && !lpEvent->lpMdl[0]->bErase)
            if (!CheckEventFlag(1356)) {

                SetEventFlag(1356);
                KnMsgMng_SendMsg(430075);
            }

            else {
                KnMsgMng_SendMsg(430083);
                KnMsgMng_SendMsg(430084);
            }
        break;
    case 2:
        if (lpEvent->lpMdl[1]->bUse && !lpEvent->lpMdl[1]->bErase)
            if (!CheckEventFlag(1357)) {

                SetEventFlag(1357);
                KnMsgMng_SendMsg(430085);
            }

            else {
                KnMsgMng_SendMsg(430086);
                KnMsgMng_SendMsg(430087);
            }
        break;
    }
}






static void InitS0035Event001(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 21);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 24);
    lpEvent->lpMdl[1] = &lpObj[ObjIndex];

    if (!GameSt.PlayerId) {
        FreeMdlMng(lpEvent->lpMdl[0]);
        FreeMdlMng(lpEvent->lpMdl[1]);
    }
}






static void PlayS0035Event001(EVENT_MNG_ST *lpEvent)
{


    switch (lpEvent->State[0]) {
    case 1:
        if (++lpEvent->State[1] == 60) {
            lpEvent->State[0] = 2;
        }
        break;
    case 2:

        KnMsgMng_SendMsg(430089);
        lpEvent->State[0] = 0;
        break;
    }
}






static void ActiS0035Event001(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (lpEvent->lpMdl[0]->bUse && !lpEvent->lpMdl[0]->bErase) {
            if (!CheckEventFlag(1370)) {






                lpEvent->State[0] = 2;

                SetMyControlOff();
                SetEventFlag(1370);
            }

            else
                KnMsgMng_SendMsg(430090);
        }
        break;
    }
}






static void InitS0035Event005(EVENT_MNG_ST *lpEvent)
{
    if (!GameSt.PlayerId) {


        lpEvent->lpMdl[0] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 2) + MDLMNG_OBJ];

        if (!CheckEventFlag(1039))
            lpEvent->State[1] = 1;
    }
}






static void PlayS0035Event005(EVENT_MNG_ST *lpEvent)
{
    if (!GameSt.PlayerId) {



        switch (lpEvent->State[1]) {
        case 1:
            if (CheckEventFlag(1039) == 1) {
                lpEvent->State[1] = 0;
                break;
            }
            if (Math_GetDist2(lpEvent->lpMdl[0]->Pos, MdlMng[MDLMNG_MY].Pos) < 3.0f * 3.0f) {
                ChangeAnimParam(lpEvent->lpMdl[0], 30, 0.0f);
                lpEvent->State[1] = 2;
            }
            break;
        case 2:
            if (Math_GetDist2(lpEvent->lpMdl[0]->Pos, MdlMng[MDLMNG_MY].Pos) > 3.2f * 3.2f) {
                ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
                lpEvent->State[1] = 1; }
            break;
        }
    }
}
