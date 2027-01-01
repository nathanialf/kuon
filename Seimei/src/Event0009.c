#include "Anim.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "Script.h"

static void InitS0009Event000(EVENT_MNG_ST *lpEvent);



























void SetEventFuncS0009(void)
{
    EventMngSt[0].InitFunc = InitS0009Event000;
}






static void InitS0009Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;



    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 1);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    if (GameSt.PlayerId != 1 || CheckEventFlag(1354)) {
        SetEventFlag(1354);
    } else {

        ChangeAnimParam(lpEvent->lpMdl[0], 3, 0.0f);
        lpEvent->lpMdl[0]->HitOff = 1;
    }
}
