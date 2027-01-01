#include "Anim.h"
#include "Camera.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "My.h"
#include "Script.h"

static void InitS0085Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0085Event000(EVENT_MNG_ST *lpEvent);





























void SetEventFuncS0085(void)
{
    EventMngSt[0].InitFunc = InitS0085Event000;
    EventMngSt[0].PlayFunc = PlayS0085Event000;
}






static void InitS0085Event000(EVENT_MNG_ST *lpEvent)
{



    if (GameSt.PlayerId == 2 && !CheckEventFlag(1752))
    {

        lpEvent->State[0] = 0;
        lpEvent->State[1] = 0;

        lpEvent->lpMdl[0] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 1) + MDLMNG_OBJ];
        ChangeAnimParam(lpEvent->lpMdl[0], 30, 0.0f);
    }
    else
        lpEvent->State[0] = 3;
}






static void PlayS0085Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];


    switch (lpEvent->State[0])
    {
    case 0:

        if (CheckMyControlOff(lpMy) && GetCurCamID() == 2)
        {


            SetMyActFreeFlag(1);
            SetMyControlOff();

            ChangeAnimParam(lpMy, 5, 0.0f);
            lpEvent->State[0] = 1;

            lpMy->Pos[0] = -184.0f;
            lpMy->MapHitOff = 1;
        }
        else
        {
            lpEvent->State[0] = 3;
            ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
        }

        break;


    case 1:
        lpMy->Pos[1] = -0.001f;

        if (CheckAnimEndFrame(lpMy->lpAnimCtrl))
        {
            if (++lpEvent->State[1] > 1)
            {
                lpMy->MapHitOff = 0;

                ChangeAnimParam(lpMy, 0, 0.0f);
                lpEvent->State[0] = 2;
                lpEvent->State[1] = 0;

                ChangeAnimParam(lpEvent->lpMdl[0], 32, 0.0f);
            }
        }

        break;
    case 2:
        if (CheckAnimEndFrame(lpEvent->lpMdl[0]->lpAnimCtrl))
        {

            SetMyActFreeFlag(0);
            SetMyControlOn();

            SetEventFlag(1752);

            lpEvent->State[0] = 3;
            ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
        }
        break;
    }

}
