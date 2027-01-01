#include "Anim.h"
#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "Script.h"
#include "sce/libvu0.h"

static void InitS0051Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0051Event000(EVENT_MNG_ST *lpEvent);
static void ActiS0051Event000(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0051Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0051Event001(EVENT_MNG_ST *lpEvent);
static void ActiS0051Event001(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0051Event002(EVENT_MNG_ST *lpEvent);
static void PlayS0051Event002(EVENT_MNG_ST *lpEvent);













































































void SetEventFuncS0051(void)
{
    EventMngSt[0].InitFunc = InitS0051Event000;
    EventMngSt[0].PlayFunc = PlayS0051Event000;
    EventMngSt[0].ActiFunc = ActiS0051Event000;
    EventMngSt[1].InitFunc = InitS0051Event001;
    EventMngSt[1].PlayFunc = PlayS0051Event001;
    EventMngSt[1].ActiFunc = ActiS0051Event001;
    EventMngSt[2].InitFunc = InitS0051Event002;
    EventMngSt[2].PlayFunc = PlayS0051Event002;


    if (CheckEventFlag(1349)) {
        SetEventFlag(1353);
    }
}






static void InitS0051Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 19);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 10);
    lpEvent->lpMdl[1] = &lpObj[ObjIndex];

    lpEvent->lpMdl[0]->bErase = 1;
    lpEvent->lpMdl[1]->bErase = 1;

    if (GameSt.PlayerId) {
        FreeMdlMng(lpEvent->lpMdl[0]);
        FreeMdlMng(lpEvent->lpMdl[1]);
        lpEvent->State[0] = 4;
    }
    else {
        if (CheckEventFlag(1344))
        {
            lpEvent->lpMdl[0]->bErase = 0;
            lpEvent->lpMdl[0]->Pos[0] = -13.9f;
            lpEvent->lpMdl[0]->Pos[1] = 0.0f;
            lpEvent->lpMdl[0]->Pos[2] = -131.0f;
            ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);
            lpEvent->State[0] = 2;
        }
        if (CheckEventFlag(1345))
        {
            lpEvent->lpMdl[1]->bErase = 0;
            ChangeAnimParam(lpEvent->lpMdl[1], 2, 0.0f);
            lpEvent->State[0] = 4;
        }
        if (CheckEventFlag(1346))
        {
            FreeMdlMng(lpEvent->lpMdl[0]);
        }
    }
}






static void PlayS0051Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    sceVu0FVECTOR Range;

    switch (lpEvent->State[0]) {
    case 0:

        Range = (sceVu0FVECTOR){-16.9f, -129.8f, -14.7f, -128.9f};
        if (CheckSquareRange(lpMy->Pos, Range) && CheckMyControlOff(lpMy))
        {
            SetMyControlOff();

            lpEvent->lpMdl[0]->bErase = 0;
            ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);
            lpEvent->State[0] = 1;
        }

        break;
    case 1:


        if (CheckAnimEndFrame(lpEvent->lpMdl[0]->lpAnimCtrl))
        {
            SetMyControlOn();

            ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);
            lpEvent->State[0] = 2;
            SetEventFlag(1344);
        }

        break;
    case 2:

        Range = (sceVu0FVECTOR){-15.3f, -131.8f, -14.5f, -129.7f};
        if (CheckSquareRange(lpMy->Pos, Range) && CheckMyControlOff(lpMy))
        {
            SetMyControlOff();

            lpEvent->lpMdl[1]->bErase = 0;
            ChangeAnimParam(lpEvent->lpMdl[1], 1, 0.0f);
            lpEvent->State[0] = 3;
        }

        break;
    case 3:


        if (CheckAnimEndFrame(lpEvent->lpMdl[1]->lpAnimCtrl))
        {
            SetMyControlOn();

            ChangeAnimParam(lpEvent->lpMdl[1], 2, 0.0f);
            lpEvent->State[0] = 4;
            SetEventFlag(1345);
        }

        break;
    }
}






static void ActiS0051Event000(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (lpEvent->lpMdl[1]->bUse && !lpEvent->lpMdl[1]->bErase) {
            if (lpEvent->State[0] == 4)
                if (!CheckEventFlag(1368))
                {
                    SetEventFlag(1368);
                    KnMsgMng_SendMsg(450095);
                    KnMsgMng_SendMsg(450096);
                }

                else
                    KnMsgMng_SendMsg(450097);
        }
        break;
    }
}






static void InitS0051Event001(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 20);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];





    if (CheckEventFlag(98) && !CheckEventFlag(1747) && GameSt.PlayerId == 1)
    {


        lpEvent->State[0] = 2;
    }
    else if (CheckEventFlag(1747) || CheckEventFlag(1350) || GameSt.PlayerId)
    {


        ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);
        SetHokanFrame(lpEvent->lpMdl[0], 0.0f);
        lpEvent->State[0] = 5;
    }
}






static void PlayS0051Event001(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    struct _animCtrl *lpAnimCtrl0;
    switch (lpEvent->State[0]) {
    case 2:
        if (GetCurCamID() == 4)
        {
            if (!lpEvent->State[5])
            {
                ChangeAnimParam(lpEvent->lpMdl[0], 4, 0.0f);
                SetHokanFrame(lpEvent->lpMdl[0], 0.0f);
                lpEvent->State[5]++;
            }

            else
            {
                if (CheckAnimEndFrame(lpEvent->lpMdl[0]->lpAnimCtrl))
                {
                    ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);
                    lpEvent->State[5] = 0;
                    lpEvent->State[0] = 3;
                    SetEventFlag(1747);
                }
            }
        }
        else
        {
            ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);
            SetHokanFrame(lpEvent->lpMdl[0], 0.0f);
            lpEvent->State[5] = 0;
        }
        break;
    case 0:
        if (GetCamInfo()->nowIndex == 4 && CheckMyControlOff(lpMy))
        {
            SetMyActFreeFlag(1);

            SetMyControlOff();

            ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);
            SetEventFlag(1350);
            lpEvent->State[0] = 1;
        }

        break;
    case 1:

        lpAnimCtrl0 = lpEvent->lpMdl[0]->lpAnimCtrl;
        if (CheckAnimEndFrame(lpAnimCtrl0))
        {
            SetMyActFreeFlag(0);

            SetMyControlOn();

            ChangeAnimParam(lpEvent->lpMdl[0], 2, 0.0f);
            lpEvent->State[0] = 5;
        }


        if (CheckAnimNumFrame(lpAnimCtrl0, 20.0f)) {
            ChangeAnimParam(lpMy, 64, 0.0f);
        }


        if (CheckAnimEndFrame(lpMy->lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 0, 0.0f);
        }
        break;
    case 4:
        if (++lpEvent->State[1] > 120)
        {

            SetMyActFreeFlag(0);

            SetMyControlOn();

            lpEvent->State[0] = 5;
            lpEvent->State[1] = 0;
        }
        break;
    }
}






static void ActiS0051Event001(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (GetCurCamID() == 4 && lpEvent->State[0] == 3)
        {

            EasyEneAppearEx(4, 95, 0);
            SetEventFlag(1747);


            SetMyActFreeFlag(1);

            SetMyControlOff();


            lpEvent->State[0] = 4;
            lpEvent->State[1] = 0;
            break;
        }

        if (lpEvent->lpMdl[0]->bUse && !lpEvent->lpMdl[0]->bErase) {
            if (lpEvent->State[0] == 5)
                if (GetCamInfo()->nowIndex == 4)
                    if (!CheckEventFlag(1369))
                    {
                        SetEventFlag(1369);
                        KnMsgMng_SendMsg(450098);
                    }

                    else
                        KnMsgMng_SendMsg(450099);
        }
        break;
    }
}









static void InitS0051Event002(EVENT_MNG_ST *lpEvent)
{
    lpEvent->lpMdl[0] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 37) + MDLMNG_OBJ];
    lpEvent->lpMdl[1] = NULL;

    if (GameSt.PlayerId || CheckEventFlag(1739))
    {
        lpEvent->State[0] = 2;
    }
    else if (CheckEventFlag(1738))
    {
        EasyEneAppear(3);
        lpEvent->State[0] = 2;

        lpEvent->lpMdl[1] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 3) + MDLMNG_ENE];
    }
    else
    {
        EasyEneAppearEx(3, 82, 1);
        lpEvent->lpMdl[1] = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_ENE, 3) + MDLMNG_ENE];





        ChangeAnimParam(lpEvent->lpMdl[0], 30, 0.0f);
        lpEvent->State[0] = 0;
    }

}








static void PlayS0051Event002(EVENT_MNG_ST *lpEvent)
{
    float Dist;

    switch (lpEvent->State[0])
    {
    case 0:
        Dist = Math_GetDist2(lpEvent->lpMdl[1]->Pos, MdlMng[MDLMNG_MY].Pos);

        if (Dist <= 10.0f)
        {

            if (Dist < 4.0f || CheckMyDash(&MdlMng[MDLMNG_MY]) ||
                (MdlMng[MDLMNG_MY].IndexAnim >= 41 && MdlMng[MDLMNG_MY].IndexAnim <= 43))
            {

                ChangeAnimParam(lpEvent->lpMdl[0], 0, 0.0f);
                ChangeAnimParam(lpEvent->lpMdl[1], 83, 0.0f);
                lpEvent->State[0] = 1;
                SetEventFlag(1738);
            }
        }
        break;


    case 1:
        if (CheckAnimEndFrame(lpEvent->lpMdl[1]->lpAnimCtrl))
        {
            ((ENECTRL *)lpEvent->lpMdl[1]->lpCtrlSt)->func.freeEnd = 1;
            lpEvent->State[0] = 2;
        }
        break;
    }


    if (lpEvent->lpMdl[1] && CheckEneDead(lpEvent->lpMdl[1]))
        SetEventFlag(1739);
}
