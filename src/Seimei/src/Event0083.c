#include "Event.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "Script.h"
#include "TexEffect.h"

static void InitS0083Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0083Event000(EVENT_MNG_ST *lpEvent);











































void SetEventFuncS0083(void)
{
    EventMngSt[0].InitFunc = InitS0083Event000;
    EventMngSt[0].PlayFunc = PlayS0083Event000;
}






















static void InitS0083Event000(EVENT_MNG_ST *lpEvent)
{
    SetBloodDripScroll(0, 5);
}






static void PlayS0083Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpMyCtrl = lpMy->lpCtrlSt;

    if (CheckEventFlag(1366)) {
        if (!lpEvent->State[1]) {
            float Scale, x, z;








            if (lpEvent->State[0] < 14400)
                lpEvent->State[0]++;

            Scale = lpEvent->State[0] / 14400.0f;


            SetBloodPoolScale(Scale);

            if (Scale > 0.1f) {
                x = lpMy->Pos[0] - (-245.0f);
                z = lpMy->Pos[2] - (-223.5f);

                Scale *= 0.9f;
                if (Scale > 0.5f)
                    Scale = 0.5f;
                if ((x * x) / 25.0f + (z * z) / 9.0f < Scale * Scale) {


                    if (!lpMyCtrl->ClingedDisable && !lpMyCtrl->bControlOff) {
                        SetMyPullIn(lpMy);
                        lpEvent->State[1] = 1;
                    }
                }
            }








        } else {


            if (lpMyCtrl->func.actID != 13) {
                lpEvent->State[1] = 0;
            }
        }

        if (!lpEvent->State[2]) {
            SetBloodDripScroll(1, 5);
            lpEvent->State[2] = 1;
        }
    }
}
