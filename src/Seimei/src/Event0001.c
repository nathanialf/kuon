#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Model.h"
#include "sce/libvu0.h"

static void InitS0001Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0001Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0001Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);

void SetEventFuncS0001(void)
{
    EventMngSt[0].InitFunc = InitS0001Event000;
    EventMngSt[0].PlayFunc = PlayS0001Event000;
    EventMngSt[0].ActiFunc = ActiS0001Event000;
}

static void InitS0001Event000(EVENT_MNG_ST *lpEvent)
{
    if (GameSt.PlayerId || CheckEventFlag(1750)) {
        SetEventFlag(1750);
        lpEvent->State[0] = 2;
    } else {
        if (!CheckEventFlag(122)) {
            lpEvent->State[0] = 2;
        } else {
            lpEvent->State[0] = 0;
        }
    }
}

static void PlayS0001Event000(EVENT_MNG_ST *lpEvent)
{
    if (lpEvent->State[0] == 1) {
        if (++lpEvent->State[1] >= 60) {
            lpEvent->State[0] = 2;
            lpEvent->State[1] = 0;
            SetEventFlag(1750);
            SetCamCtrlMode(0);
        }
    }
}

static void ActiS0001Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (!lpEvent->State[0]) {
            EasyEneAppear(1);
            lpEvent->State[0] = 1;
            lpEvent->State[1] = 0;
            SetCamCtrlMode(1);
            {
                sceVu0FVECTOR pos = {-11.7f, -2.8f, 9.7f, 1.0f};
                SetCameraPos(pos);
            }
            {
                sceVu0FVECTOR ang = {DEG2RAD(-15.0f), DEG2RAD(-5.0f), 0.0f, 0.0f};
                SetCameraAng(ang);
            }
        } else {
            KnMsgMng_SendMsg(400077);
        }
        break;
    }
}
