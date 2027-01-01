#include "Camera.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "Script.h"
#include "sfx/Sfx.h"

static void InitS0040Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0040Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0040Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);






















































void SetEventFuncS0040(void)
{
    EventMngSt[0].InitFunc = InitS0040Event000;
    EventMngSt[0].PlayFunc = PlayS0040Event000;
    EventMngSt[0].ActiFunc = ActiS0040Event000;
}






static void InitS0040Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 6);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 8);
    lpEvent->lpMdl[1] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 13);
    lpEvent->lpMdl[2] = &lpObj[ObjIndex];

    if (GameSt.PlayerId)
    {
        FreeMdlMng(lpEvent->lpMdl[0]);
        FreeMdlMng(lpEvent->lpMdl[1]);
        lpEvent->State[0] = 0;
    }
    else if (!CheckEventFlag(1347))
    {
        FreeMdlMng(lpEvent->lpMdl[0]);
        FreeMdlMng(lpEvent->lpMdl[1]);
        FreeMdlMng(lpEvent->lpMdl[2]);
        lpEvent->State[0] = 0;
    }
    else if (CheckEventFlag(1349))
    {
        SFX_Create_OnAng(712, lpEvent->lpMdl[0]->Pos, V0);

        FreeMdlMng(lpEvent->lpMdl[0]);

        if (CheckEventFlag(1353))
        {
            FreeMdlMng(lpEvent->lpMdl[1]);
        }
    }
    else
    {
        SFX_Create_OnAng(712, lpEvent->lpMdl[0]->Pos, V0);

        lpEvent->lpMdl[1]->bErase = 1;

        lpEvent->lpMdl[2]->bErase = 1;
        lpEvent->State[0] = 1;
    }
}






static void PlayS0040Event000(EVENT_MNG_ST *lpEvent)
{
    int CamIndex;

    switch (lpEvent->State[0]) {
    case 1:
        if (GetCamInfo()->nowIndex == 13)
        {
            lpEvent->State[0] = 2; }
        break;

    case 2:
        CamIndex = GetCamInfo()->nowIndex;
        if (CamIndex == 1 || CamIndex == 3)
        {
            FreeMdlMng(lpEvent->lpMdl[0]);

            lpEvent->lpMdl[1]->bErase = 0;

            lpEvent->lpMdl[2]->bErase = 0;
            SetEventFlag(1349);
            lpEvent->State[0] = 3;
        }
        break;

    case 3:
        break;
    }
}






static void ActiS0040Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (lpEvent->lpMdl[0]->bUse && !lpEvent->lpMdl[0]->bErase)

            KnMsgMng_SendMsg(440050);
        break;

    case 2:
        switch (GameSt.PlayerId) {
        case 0:
            if (CheckEventFlag(1050))
            {
                KnMsgMng_SendMsg(440057);
            }
            else if (CheckEventFlag(1207))
            {
                if (!CheckEventFlag(1359))
                {
                    SetEventFlag(1359);
                    KnMsgMng_SendMsg(440055);
                }
                else
                {
                    KnMsgMng_SendMsg(440056);
                }
            }
            else if (!CheckEventFlag(1347) || !CheckEventFlag(1349))
            {

                if (!CheckEventFlag(1358))
                {
                    SetEventFlag(1358);
                    KnMsgMng_SendMsg(440065);
                }
                else
                {
                    KnMsgMng_SendMsg(440066);
                }
            }
            else
            {
                KnMsgMng_SendMsg(440054);
            }
            break;
        case 1:
            if (CheckEventFlag(1050))
            {
                KnMsgMng_SendMsg(440057);
            }
            else if (CheckEventFlag(1207))
            {
                if (!CheckEventFlag(1359))
                {
                    SetEventFlag(1359);
                    KnMsgMng_SendMsg(440055);
                }
                else
                {
                    KnMsgMng_SendMsg(440056);
                }
            }
            else {
                if (!CheckEventFlag(1358))
                {
                    SetEventFlag(1358);
                    KnMsgMng_SendMsg(440065);
                }
                else
                {
                    KnMsgMng_SendMsg(440066);
                }
            }
            break;
        case 2:
            if (!CheckEventFlag(1358))
            {
                SetEventFlag(1358);
                KnMsgMng_SendMsg(440065);
            }
            else
            {
                KnMsgMng_SendMsg(440066);
            }
            break;
        }
        break;
    case 3:
        if (lpEvent->lpMdl[2]->bUse && !lpEvent->lpMdl[2]->bErase)

            KnMsgMng_SendMsg(440053);
        break;
    }
}
