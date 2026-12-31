#include "Anim.h"
#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "My.h"
#include "Script.h"
#include "sce/libvu0.h"

static void InitS0032Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0032Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0032Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);






























void SetEventFuncS0032(void)
{
    EventMngSt[0].InitFunc = InitS0032Event000;
    EventMngSt[0].PlayFunc = PlayS0032Event000;
    EventMngSt[0].ActiFunc = ActiS0032Event000;
}









static void InitS0032Event000(EVENT_MNG_ST *lpEvent)
{
    if (GameSt.PlayerId != 1 || CheckEventFlag(1742))
    {
        FreeMdlMng(&MdlMng[GetMdlMngIndexByCtrlId(1, 17) + MDLMNG_OBJ]);
        FreeMdlMng(&MdlMng[GetMdlMngIndexByCtrlId(1, 18) + MDLMNG_OBJ]);
        lpEvent->State[0] = 3;
        SetEventFlag(1742);
    }
    else
    {
        lpEvent->lpMdl[0] = &MdlMng[GetMdlMngIndexByCtrlId(1, 18) + MDLMNG_OBJ];

        lpEvent->lpMdl[0]->bErase = 1;
        lpEvent->State[0] = 0;
    }
}








static void PlayS0032Event000(EVENT_MNG_ST *lpEvent)
{
    switch (lpEvent->State[0])
    {
    case 0:
        if (CheckEventFlag(1743))
        {
            lpEvent->State[0] = 1;
            lpEvent->lpMdl[0]->bErase = 0;
            ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);

            FreeMdlMng(&MdlMng[GetMdlMngIndexByCtrlId(1, 17) + MDLMNG_OBJ]);

            SetCamCtrlMode(1);

            SetCameraPos((sceVu0FVECTOR){20.9f, -1.8f, -9.3f, 1.0f});
            SetCameraAng((sceVu0FVECTOR){DEG2RAD(-14.0f), DEG2RAD(186.0f), 0.0f, 0.0f});

            SetMyControlOff();
        }
        break;
    case 1:
        if (CheckAnimEndFrame(lpEvent->lpMdl[0]->lpAnimCtrl))
        {
            FreeMdlMng(lpEvent->lpMdl[0]);
            lpEvent->State[0] = 3;

            SetCamCtrlMode(0);
            SetEventFlag(1742);

            SetEventFlag(1328);
            ResetEventFlag(1629);

            SetMyControlOn();
        }
        break;
    case 2:
        if (KnMsgMng_CheckMsgNone())
        {
            SetCamCtrlMode(0);
            lpEvent->State[0] = 0;
        }
        break;
    default:
        break;
    }
}








static void ActiS0032Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    if (!lpEvent->State[0] && Id == 1)
    {
        SetCamCtrlMode(1);

        SetCameraPos((sceVu0FVECTOR){20.9f, -1.8f, -9.3f, 1.0f});
        SetCameraAng((sceVu0FVECTOR){DEG2RAD(-14.0f), DEG2RAD(186.0f), 0.0f, 0.0f});

        KnMsgMng_SendMsg(410072);
        lpEvent->State[0] = 2;
    }
}
