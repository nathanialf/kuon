#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "My.h"
#include "Script.h"
#include "sce/libvu0.h"

static void InitS0002Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0002Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0002Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0002Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0002Event001(EVENT_MNG_ST *lpEvent);


















































void SetEventFuncS0002(void)
{
    EventMngSt[0].InitFunc = InitS0002Event000;
    EventMngSt[0].PlayFunc = PlayS0002Event000;
    EventMngSt[0].ActiFunc = ActiS0002Event000;

    EventMngSt[1].InitFunc = InitS0002Event001;
    EventMngSt[1].PlayFunc = PlayS0002Event001;
}






static void InitS0002Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    if (CheckEventFlag(1737))
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 41);
        FreeMdlMng(&lpObj[ObjIndex]);

        lpEvent->State[0] = 2;
    }
    else
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 42);
        FreeMdlMng(&lpObj[ObjIndex]);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 41);
        lpEvent->lpMdl[0] = &lpObj[ObjIndex];

        lpEvent->State[0] = 0;
    }
}







static void PlayS0002Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    sceVu0FVECTOR GhostAppearPos;


    if (lpEvent->State[0] == 1)
    {


        if (CheckAnimEndFrame(lpEvent->lpMdl[0]->lpAnimCtrl))
        {

            SetMyActFreeFlag(0);
            SetMyControlOn();

            ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);

            SetBlast(0.3f, 120.0f, lpEvent->lpMdl[0]->Pos, lpMy->Pos, 40);


            GhostAppearPos = lpMy->Pos;
            GhostAppearPos[0] += 3.0f;
            SetE044RandomAppear(GhostAppearPos, 2, 100, 2.5f);

            lpEvent->State[0] = 2;

            GetMdlMngIndexByCtrlId(PARTS_OBJ, 42);
        }
    }
}






static void ActiS0002Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    switch (Id) {
    case 1:
        if (!lpEvent->State[0])
        {

            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 41);
            lpEvent->lpMdl[0] = &lpObj[ObjIndex];
            ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);

            lpEvent->State[0] = 1;


            if (!GameSt.PlayerId) {
                ResetEventFlag(1620);
            }
            SetEventFlag(1737);



            SetMyActFreeFlag(1);
            SetMyControlOff();
        }
        else if (lpEvent->State[0] == 2)
        {
            KnMsgMng_SendMsg(400013);
        }
        break;
    }
}







static void InitS0002Event001(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    if (CheckEventFlag(92) && !CheckEventFlag(1745))
    {

        switch (GameSt.PlayerId)
        {
        case 0:
        case 1:
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 49);
            lpEvent->lpMdl[1] = &lpObj[ObjIndex];
            lpEvent->lpMdl[1]->bErase = 1;
            break;
        default:
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 49);
            FreeMdlMng(&lpObj[ObjIndex]);
            lpEvent->State[1] = 3;
            break;
        }
    }
    else
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 49);
        lpObj[ObjIndex].bErase = 1;
        FreeMdlMng(&lpObj[ObjIndex]);
        lpEvent->State[1] = 3;
    }
}







static void PlayS0002Event001(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    switch (lpEvent->State[1])
    {
    case 0:
        if (GetCurCamID() == 3)
        {
            lpEvent->State[1] = 1;
        }
        break;
    case 1:
    {
        sceVu0FVECTOR Range = {4.0f, 1.7f, 5.0f, 2.3f};
        if (CheckSquareRange(lpMy->Pos, Range))
        {
            ChangeAnimParam(lpEvent->lpMdl[1], 1, 0.0f);
            lpEvent->lpMdl[1]->bErase = 0;
            lpEvent->State[1] = 2;

            SetEventFlag(1745);
        }
    }
    break;
    case 2:
    {
        struct _animCtrl *lpAnimCtrl = lpEvent->lpMdl[1]->lpAnimCtrl;

        lpEvent->lpMdl[1]->Pos[1] = -0.4f;

        if (lpAnimCtrl->EndFrame - lpAnimCtrl->NumFrame < 60.0f)
        {
            lpEvent->lpMdl[1]->Alpha -= 1.0f / 60.0f;
        }
        if (CheckAnimEndFrame(lpAnimCtrl))
        {
            FreeMdlMng(lpEvent->lpMdl[1]);
            lpEvent->State[1] = 3;
        }
    }
    break;
    }
}
