#include "Anim.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "Script.h"
#include "sce/libvu0.h"

static void InitS0041Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0041Event000(EVENT_MNG_ST *lpEvent);



































void SetEventFuncS0041(void)
{
    EventMngSt[0].InitFunc = InitS0041Event000;
    EventMngSt[0].PlayFunc = PlayS0041Event000;
}






static void InitS0041Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 8);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 7);
    lpEvent->lpMdl[1] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 9);
    lpEvent->lpMdl[2] = &lpObj[ObjIndex];

    if (GameSt.PlayerId || CheckEventFlag(1352)) {

        ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);
        SetAnimLastFrame(lpEvent->lpMdl[0]);

        FreeMdlMng(lpEvent->lpMdl[1]);
        lpEvent->State[0] = 0;
    } else {


        lpEvent->lpMdl[0]->bErase = 1;

        lpEvent->lpMdl[2]->Pos[1] = 10.0f;
        lpEvent->State[0] = 1;
    }
#ifdef VERSION_PAL
    FreeMdlMng(&MdlMng[GetMdlMngIndexByCtrlId(PARTS_ITEM, 1) + MDLMNG_ITEM]);
#endif
}






static void PlayS0041Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    switch (lpEvent->State[0]) {
    case 1: {

        sceVu0FVECTOR Range = {-25.7f, -42.8f, -23.6f, -41.6f};

        if (CheckSquareRange(lpMy->Pos, Range) && CheckMyControlOff(lpMy)) {
            sceVu0FVECTOR FallPos = {-24.58f, -0.486f, -42.489f, 1.0f};


            lpEvent->lpMdl[0]->bErase = 0;
            ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);

            FreeMdlMng(lpEvent->lpMdl[1]);

            lpEvent->lpMdl[2]->Pos[1] = 0.0f;

            SetMyFall(lpMy, 0.0f, FallPos);
            SetEventFlag(1352);
            ResetEventFlag(1330);
            lpEvent->State[0] = 2;
        }
    } break;
    }

}
