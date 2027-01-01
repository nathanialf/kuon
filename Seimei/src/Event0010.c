#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "MyDamage.h"
#include "Script.h"
#include "Sound/SndVoice.h"
#include "sfx/Sfx.h"
#include "sce/libvu0.h"

static void InitS0010Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0010Event000(EVENT_MNG_ST *lpEvent);
static void InitS0010Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0010Event001(EVENT_MNG_ST *lpEvent);
static void ActiS0010Event001(EVENT_MNG_ST *lpEvent, unsigned int Id);
static void InitS0010Event002(EVENT_MNG_ST *lpEvent);
static void PlayS0010Event002(EVENT_MNG_ST *lpEvent);
static void InitS0010Event003(EVENT_MNG_ST *lpEvent);
static void PlayS0010Event003(EVENT_MNG_ST *lpEvent);
static void InitS0010Event004(EVENT_MNG_ST *lpEvent);
static void PlayS0010Event004(EVENT_MNG_ST *lpEvent);
































































































void SetEventFuncS0010(void)
{
    EventMngSt[0].InitFunc = InitS0010Event000;
    EventMngSt[0].PlayFunc = PlayS0010Event000;

    EventMngSt[1].InitFunc = InitS0010Event001;
    EventMngSt[1].PlayFunc = PlayS0010Event001;
    EventMngSt[1].ActiFunc = ActiS0010Event001;

    EventMngSt[2].InitFunc = InitS0010Event002;
    EventMngSt[2].PlayFunc = PlayS0010Event002;

    EventMngSt[3].InitFunc = InitS0010Event003;
    EventMngSt[3].PlayFunc = PlayS0010Event003;

    EventMngSt[4].InitFunc = InitS0010Event004;
    EventMngSt[4].PlayFunc = PlayS0010Event004;
}






static void InitS0010Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;


    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 43);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 44);
    lpEvent->lpMdl[1] = &lpObj[ObjIndex];

    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 45);
    lpEvent->lpMdl[2] = &lpObj[ObjIndex];

    if (GameSt.PlayerId != 1 || CheckEventFlag(1350))
    {
        ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);
        SetAnimLastFrame(lpEvent->lpMdl[0]);

        FreeMdlMng(lpEvent->lpMdl[1]);
        lpEvent->State[0] = 0;
    }
    else
    {
        lpEvent->lpMdl[0]->bErase = 1;

        lpEvent->lpMdl[2]->Pos[1] = 10.0f;
        lpEvent->State[0] = 1;
    }
#ifdef VERSION_PAL
    FreeMdlMng(&MdlMng[GetMdlMngIndexByCtrlId(PARTS_ITEM, 4) + MDLMNG_ITEM]);
#endif
}






static void PlayS0010Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    switch (lpEvent->State[0]) {
    case 1:
        if (CheckEventFlag(1002))
        {
            lpEvent->State[0] = 2; }
        break;
    case 2:
    {
        sceVu0FVECTOR Range = {49.2f, 10.0f, 51.3f, 10.8f};

        if (CheckSquareRange(lpMy->Pos, Range) && CheckMyControlOff(lpMy)) {
            sceVu0FVECTOR FallPos = {50.2f, -0.035f, 9.9f, 1.0f};


            lpEvent->lpMdl[0]->bErase = 0;
            ChangeAnimParam(lpEvent->lpMdl[0], 1, 0.0f);

            FreeMdlMng(lpEvent->lpMdl[1]);

            lpEvent->lpMdl[2]->Pos[1] = 0.0f;

            SetMyFall(lpMy, 0.0f, FallPos);
            SetEventFlag(1350);
            ResetEventFlag(1334);

            SetE044RandomAppear(lpMy->Pos, 3, 100, 2.0f);
            lpEvent->State[0] = 3;
        }
        break;
    }
    }
}







static void InitS0010Event001(EVENT_MNG_ST *lpEvent)
{

    lpEvent->State[9] = 0;
    if (GameSt.PlayerId || CheckEventFlag(1731))
    {
        lpEvent->State[1] = 3;
    }

}







static void PlayS0010Event001(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    struct _mdlmng *lpObj = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 43) + MDLMNG_OBJ];

    switch (lpEvent->State[1])
    {
    case 1:
        if (++lpEvent->State[9] == 30)
        {
            sceVu0FVECTOR PosTmp;
            PosTmp[0] = lpObj->Pos[0];
            PosTmp[1] = lpObj->Pos[1] - 1.0f;
            PosTmp[2] = lpObj->Pos[2];
            PosTmp[3] = lpObj->Pos[3];

            lpEvent->State[9] = 0;
            lpEvent->State[1] = 2;

            SFX_Create_OnAng(475, PosTmp, V0);
        }
        break;
    case 2:
        if (++lpEvent->State[9] == 60)
        {
            sceVu0FVECTOR PosTmp;
            PosTmp[0] = lpObj->Pos[0];
            PosTmp[1] = lpMy->Pos[1];
            PosTmp[2] = lpObj->Pos[2];
            PosTmp[3] = lpObj->Pos[3];

            lpEvent->State[9] = 0;
            lpEvent->State[1] = 3;


            SetMyActFreeFlag(0);
            SetMyControlOn();


            SetBlast(0.3f, 120.0f, PosTmp, lpMy->Pos, 40);
            SetEventFlag(1731);
        }
        break;
    }
}







static void ActiS0010Event001(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (!lpEvent->State[1])
        {
            if (!CheckEventFlag(1730))
            {
                KnMsgMng_SendMsg(410065);
                SetEventFlag(1730);

            }
            else if (!CheckEventFlag(1731))
            {
                struct _mdlmng *lpObj = &MdlMng[GetMdlMngIndexByCtrlId(PARTS_OBJ, 43) + MDLMNG_OBJ];
                SND_Play3D(2124, 64, 0, &lpObj->Pos, 100.0f);

                lpEvent->State[9] = 0;
                lpEvent->State[1] = 1;


                SetMyActFreeFlag(1);
                SetMyControlOff();
            }
            else
            {
                KnMsgMng_SendMsg(410066);
            }
        }
        else
        {
            if (GameSt.PlayerId == 0)
                KnMsgMng_SendMsg(410066);

            else if (GameSt.PlayerId == 2 || CheckEventFlag(1350))
                KnMsgMng_SendMsg(410067);
        }


        break;
    }
}







static void InitS0010Event002(EVENT_MNG_ST *lpEvent)
{

    if (GameSt.PlayerId || CheckEventFlag(1734) || !CheckEventFlag(1740))
    {


        lpEvent->State[2] = 4;
    }
    else if (CheckEventFlag(1733))
    {
        lpEvent->State[2] = 4;

        EasyEneAppear(5);
        EasyEneAppear(6);
        EasyEneAppear(7);

        SetEventFlag(1734);
    }
}








static void PlayS0010Event002(EVENT_MNG_ST *lpEvent)
{


    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    int EventMdlMngIndex;
    struct _mdlmng *lpEne;



    sceVu0FVECTOR ComeInPos = {46.0f, -1.0f, -7.2f};

    switch (lpEvent->State[2])
    {
    case 0:
    {
        sceVu0FVECTOR Range = {34.0f, -4.0f, 36.5f, -3.4f};
        if (CheckSquareRange(lpMy->Pos, Range))
        {
            lpEvent->State[2] = 1;
        }

        break; }
    case 1:
    {
        sceVu0FVECTOR Range = {34.0f, -2.4f, 36.5f, -1.7f};
        if (CheckSquareRange(lpMy->Pos, Range))
        {
            float xx, zz, Angle;
            lpEvent->State[2] = 2;


            EasyEneAppearEx(4, 11, 1);

            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 4);
            lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];


            xx = ComeInPos[0] - lpEne->Pos[0];
            zz = ComeInPos[2] - lpEne->Pos[2];
            Angle = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEne->Ang[1] = NORMALIZE_ANGLE(Angle);

            SetEventFlag(1733);
        }

        break; }
    case 2:

        EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 4);
        lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];



        EventEneHitCheck(lpEne);

        if (Math_GetDistXZ(ComeInPos, lpEne->Pos) < 1.0f)
        {
            lpEvent->State[2] = 3;
        }

        break;

    case 3:
        EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 4);
        lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];



        EventEneHitCheck(lpEne);
        lpEne->Alpha -= 0.05f;

        if (lpEne->Alpha <= 0.0f)
        {

            FreeMdlMng(lpEne);
            lpEvent->State[2] = 4;
        }

        break;
    }
}







static void InitS0010Event003(EVENT_MNG_ST *lpEvent)
{

    if (GameSt.PlayerId || CheckEventFlag(1742))
    {
        lpEvent->State[0] = 2;
    }
}








static void PlayS0010Event003(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpEne;
    ENECTRL *lpEneCtrl;





    sceVu0FVECTOR AwayPos = {44.3f, -1.6f, -6.76f}; float Dist; int EventMdlMngIndex;
    float xx, zz, Angle;
    switch (lpEvent->State[0])
    {
    case 0:

        if (CheckEventFlag(999) && GetCurCamID() == 1)
        {

            lpEvent->State[0] = 1;
            lpEvent->State[1] = 0;
            lpEvent->State[2] = 0;

            EasyEneAppearEx(8, 0, 1);

            SetEventFlag(1742);
        }
        break;
    case 1:


        EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 8);
        lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
        lpEneCtrl = lpEne->lpCtrlSt;

        switch (lpEvent->State[1])
        {
        case 0:
            if (++lpEvent->State[2] > 480)
            {
                lpEvent->State[1] = 1;
                lpEvent->State[2] = 0;
            }
            break;




        case 1:
            xx = AwayPos[0] - lpEne->Pos[0];
            zz = AwayPos[2] - lpEne->Pos[2];
            Angle = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEne->Ang[1] -= DEG2RAD(0.8f);

            if (ABS(Math_GetAngleDist(lpEne->Ang[1], Angle)) < DEG2RAD(0.8f))
            {
                lpEvent->State[1] = 2;
                lpEne->Ang[1] = NORMALIZE_ANGLE(Angle);

                ChangeAnimParam(lpEne, 10, 0.0f);

                lpEvent->State[2] = 0;
            }
            break;
        case 2:
            if (++lpEvent->State[2] > 240) {
                lpEne->Alpha -= 0.02f;
            }
            if (lpEne->Alpha <= 0.0f)
            {

                FreeMdlMng(lpEne);
                lpEvent->State[0] = 2;
                lpEvent->State[2] = 0;
                return;
            }
            break;
        }


        EventEneHitCheck(lpEne);

        /* The character's record itself is passed where its position was meant. */
        Dist = Math_GetDist2((float *)lpEne, MdlMng[MDLMNG_MY].Pos);

        if (Dist <= 6.0f)
        {

            if (Dist < 3.0f || CheckMyDash(&MdlMng[MDLMNG_MY]) ||
                (MdlMng[MDLMNG_MY].IndexAnim >= 41 && MdlMng[MDLMNG_MY].IndexAnim <= 43))
            {

                if (lpEne->Alpha >= 1.0f)
                {
                    lpEneCtrl->func.freeEnd = 1;
                    lpEvent->State[0] = 3;
                }
            }
        }
        break;
    }
}








static void InitS0010Event004(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    lpEvent->State[0] = 1;
    if (GameSt.PlayerId == 1 && !CheckEventFlag(981))
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 52);
        FreeMdlMng(&lpObj[ObjIndex]);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 53);
        FreeMdlMng(&lpObj[ObjIndex]);
    }
    else if (!GameSt.PlayerId && !CheckEventFlag(1114))
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 52);
        SetEventModelDrawAndHit(&lpObj[ObjIndex], 1);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 53);
        SetEventModelDrawAndHit(&lpObj[ObjIndex], 1);

        lpEvent->State[0] = 0;
    }
}








static void PlayS0010Event004(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    if (!lpEvent->State[0])
    {
        if (CheckEventFlag(1114))
        {
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 52);
            SetEventModelDrawAndHit(&lpObj[ObjIndex], 0);
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 53);
            SetEventModelDrawAndHit(&lpObj[ObjIndex], 0);

            lpEvent->State[0] = 1;
        }
    }
}
