#include "Anim.h"
#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "sce/libvu0.h"

static void InitS0006Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0006Event000(EVENT_MNG_ST *lpEvent);
static void InitS0006Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0006Event001(EVENT_MNG_ST *lpEvent);
static void InitS0006Event002(EVENT_MNG_ST *lpEvent);
static void PlayS0006Event002(EVENT_MNG_ST *lpEvent);

/* Whether the player stands up in the picture of camera 9. Derived name: expanded where it is called. */
static unsigned char CheckMyFound(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpMyCtrl = lpMy->lpCtrlSt;

    if (!lpMyCtrl->bCrouch && GetCurCamID() == 9)
    {
        return 1;
    }
    return 0;
}
























































void SetEventFuncS0006(void)
{
    EventMngSt[0].InitFunc = InitS0006Event000;
    EventMngSt[0].PlayFunc = PlayS0006Event000;

    EventMngSt[1].InitFunc = InitS0006Event001;
    EventMngSt[1].PlayFunc = PlayS0006Event001;

    EventMngSt[2].InitFunc = InitS0006Event002;
    EventMngSt[2].PlayFunc = PlayS0006Event002;
}






static void InitS0006Event000(EVENT_MNG_ST *lpEvent)
{



    if (GameSt.PlayerId != 1 || CheckEventFlag(968))
    {


        lpEvent->State[0] = 2;
    }






}






static void PlayS0006Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    MY_CTRL *lpMyCtrl = lpMy->lpCtrlSt;
    int EventMdlMngIndex;
    struct _mdlmng *lpEne;
    ENECTRL *lpEneCtrl;
    float xx, zz, Angle;







    sceVu0FVECTOR aWanderPos[6] = {
        {37.0f, 0.0f, 0.5f}, {36.5f, 0.0f, 1.0f},  {36.0f, 0.0f, 1.1f},
        {35.6f, 0.0f, 0.6f}, {35.4f, 0.0f, -2.8f}, {0.0f, 0.0f, 0.0f},
    };





    switch (lpEvent->State[0]) {
    case 0:
        if (CheckEventFlag(968) && lpMyCtrl->bCrouch)
        {

            EasyEneAppearEx(3, 10, 1);

            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 3);
            lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
            lpEvent->lpMdl[0] = lpEne;


            xx = aWanderPos[1][0] - lpEne->Pos[0];
            zz = aWanderPos[1][2] - lpEne->Pos[2];
            Angle = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEne->Ang[1] = NORMALIZE_ANGLE(Angle);

            lpEvent->State[0] = 1;

            lpEvent->State[1] = 0;
            lpEvent->State[2] = 0;
        }
        break;

    case 1:
        EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 3);
        lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
        lpEneCtrl = lpEne->lpCtrlSt;

        switch (lpEvent->State[1])
        {
        case 0:
            if (Math_GetDistXZ(aWanderPos[lpEvent->State[2] + 1], lpEne->Pos) < 0.04f)
            {
                lpEvent->State[1] = 1;
                ChangeAnimParam(lpEne, 0, 0.0f);
                lpEvent->State[2]++;


                if (lpEvent->State[2] == 2 || lpEvent->State[2] == 1)
                    lpEvent->State[3] = 1;
            }
            break;
        case 1:

            if ((lpEvent->State[2] == 2 || lpEvent->State[2] == 1) && lpEvent->State[3] > 0)
            {
                if (++lpEvent->State[3] <= 180) break;
                lpEvent->State[3] = 0;
            }



            if (lpEvent->State[2] >= 4)
            {

                FreeMdlMng(lpEne);
                lpEvent->State[0] = 2;
                return;
            }

            xx = aWanderPos[lpEvent->State[2] + 1][0] - aWanderPos[lpEvent->State[2]][0];
            zz = aWanderPos[lpEvent->State[2] + 1][2] - aWanderPos[lpEvent->State[2]][2];
            Angle = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEne->Ang[1] -= DEG2RAD(0.8f);

            if (ABS(Math_GetAngleDist(lpEne->Ang[1], Angle)) < DEG2RAD(0.8f))
            {
                lpEvent->State[1] = 0;
                lpEne->Ang[1] = NORMALIZE_ANGLE(Angle);

                ChangeAnimParam(lpEne, 10, 0.0f);
            }
            break;
        }



        EventEneHitCheck(lpEne);


        if (CheckMyFound())
        {
            lpEneCtrl->func.freeEnd = 1;
            lpEvent->State[0] = 2;
        }
        break;






    case 2:
        break;
    }

}







static void InitS0006Event001(EVENT_MNG_ST *lpEvent)
{
    if (GameSt.PlayerId || CheckEventFlag(1740))
    {

        lpEvent->State[0] = 3;
    }
}







static void PlayS0006Event001(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpMyCtrl = lpMy->lpCtrlSt;
    int EventMdlMngIndex;
    struct _mdlmng *lpEne;
    ENECTRL *lpEneCtrl;
    float xx, zz, Angle;
    const float RotSpeed = DEG2RAD(1.0f); /* derived name */







    sceVu0FVECTOR aWanderPos[5] = {
        {38.0f, -1.33f, 4.0f}, {36.2f, -1.33f, 4.1f}, {34.3f, -1.37f, 3.4f},
        {33.5f, -1.28f, 4.2f}, {32.0f, -1.35f, 3.6f},
    };





    switch (lpEvent->State[0])
    {
    case 0:


        if (!lpMyCtrl->bCrouch && GetCurCamID() == 8)
        {
            lpEvent->State[0] = 1;
        }

        break;
    case 1:
    {
        sceVu0FVECTOR Range = {34.0f, 6.0f, 36.0f, 6.3f};
        if (CheckSquareRange(lpMy->Pos, Range))
        {

            EasyEneAppearEx(4, 10, 1);

            EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 4);
            lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];


            xx = aWanderPos[1][0] - lpEne->Pos[0];
            zz = aWanderPos[1][2] - lpEne->Pos[2];
            Angle = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            lpEne->Ang[1] = NORMALIZE_ANGLE(Angle);

            lpEvent->State[0] = 2;

            lpEvent->State[1] = 0;
            lpEvent->State[2] = 0;

            SetEventFlag(1740);
        }

        break;
    }
    case 2:
        EventMdlMngIndex = GetMdlMngIndexByCtrlId(PARTS_ENE, 4);
        lpEne = &MdlMng[EventMdlMngIndex + MDLMNG_ENE];
        lpEneCtrl = lpEne->lpCtrlSt;

        switch (lpEvent->State[1])
        {
        case 0:

            if (lpEne->Pos[0] - aWanderPos[lpEvent->State[2] + 1][0] < 0.1f)
            {
                lpEvent->State[1] = 1;
                ChangeAnimParam(lpEne, 0, 0.0f);
                lpEvent->State[2]++;
            }
            break;
        case 1:

            if (lpEvent->State[2] >= 4)
            {

                FreeMdlMng(lpEne);
                lpEvent->State[1] = 3;
                break;
            }

            xx = aWanderPos[lpEvent->State[2] + 1][0] - aWanderPos[lpEvent->State[2]][0];
            zz = aWanderPos[lpEvent->State[2] + 1][2] - aWanderPos[lpEvent->State[2]][2];
            Angle = NORMALIZE_ANGLE(Math_VectorToAngle(-xx, -zz));

            if (lpEvent->State[2] % 2 == 0)
                lpEne->Ang[1] += RotSpeed;
            else
                lpEne->Ang[1] -= RotSpeed;

            if (ABS(Math_GetAngleDist(lpEne->Ang[1], Angle)) < RotSpeed)
            {
                lpEvent->State[1] = 0;
                lpEne->Ang[1] = NORMALIZE_ANGLE(Angle);

                ChangeAnimParam(lpEne, 10, 0.0f);
            }
            break;
        }




        EventEneHitCheck(lpEne);


        if (CheckMyFound() && lpEvent->State[1] < 3)
        {
            lpEneCtrl->func.freeEnd = 1;
            lpEvent->State[0] = 3;
        }
        break;


    case 3:
        break;
    }
}




















static void InitS0006Event002(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    lpEvent->State[0] = 1;
    if (GameSt.PlayerId == 1 && !CheckEventFlag(981))
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 23);
        SetEventModelDrawAndHit(&lpObj[ObjIndex], 1);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 24);
        SetEventModelDrawAndHit(&lpObj[ObjIndex], 1);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 25);
        SetEventModelDrawAndHit(&lpObj[ObjIndex], 1);

        lpEvent->State[0] = 0;
    }
    else if (!GameSt.PlayerId && !CheckEventFlag(1114))
    {
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 23);
        FreeMdlMng(&lpObj[ObjIndex]);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 24);
        FreeMdlMng(&lpObj[ObjIndex]);
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 25);
        FreeMdlMng(&lpObj[ObjIndex]);
    }
}








static void PlayS0006Event002(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;

    if (!lpEvent->State[0])
    {
        if (CheckEventFlag(981))
        {
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 23);
            SetEventModelDrawAndHit(&lpObj[ObjIndex], 0);
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 24);
            SetEventModelDrawAndHit(&lpObj[ObjIndex], 0);
            ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 25);
            SetEventModelDrawAndHit(&lpObj[ObjIndex], 0);

            lpEvent->State[0] = 1;
        }
    }
}
