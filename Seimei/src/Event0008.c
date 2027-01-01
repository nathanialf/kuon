#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "Script.h"
#include "Sound/Snd.h"
#include "Sound/SndVoice.h"
#include "sce/libvu0.h"

static void InitS0008Event000(EVENT_MNG_ST *lpEvent);
static void PlayS0008Event000(EVENT_MNG_ST *lpEvent);
static void InitS0008Event001(EVENT_MNG_ST *lpEvent);
static void PlayS0008Event001(EVENT_MNG_ST *lpEvent);
static void ActiS0008Event001(EVENT_MNG_ST *lpEvent, unsigned int Id);








































void SetEventFuncS0008(void)
{
    EventMngSt[0].InitFunc = InitS0008Event000;
    EventMngSt[0].PlayFunc = PlayS0008Event000;
    EventMngSt[1].InitFunc = InitS0008Event001;
    EventMngSt[1].PlayFunc = PlayS0008Event001;
    EventMngSt[1].ActiFunc = ActiS0008Event001;


    if (GameSt.PlayerId == 1) {
        SetEventFlag(1354);
    }
}






static void InitS0008Event000(EVENT_MNG_ST *lpEvent)
{
    struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
    int ObjIndex;



    ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 14);
    lpEvent->lpMdl[0] = &lpObj[ObjIndex];

    if (GameSt.PlayerId != 1 || CheckEventFlag(1355)) {
        FreeMdlMng(lpEvent->lpMdl[0]);
        lpEvent->State[0] = 2;
    }
    else {
        lpEvent->lpMdl[0]->bErase = 1;
    }
}






static void PlayS0008Event000(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    sceVu0FVECTOR Range;

    switch (lpEvent->State[0]) {
    case 0:
        Range = (sceVu0FVECTOR){49.2f, -38.5f, 51.8f, -37.7f};
        if (CheckSquareRange(lpMy->Pos, Range))
        {
            SetCamCtrlMode(CAM_CTRL_EVENT);
            SetCameraPos((sceVu0FVECTOR){47.0f, -0.2f, -38.1f, 1.0f});
            SetCameraAng((sceVu0FVECTOR){DEG2RAD(21.3f), DEG2RAD(91.5f), 0.0f, 0.0f});
            SetEventFlag(1355);

            lpEvent->lpMdl[0]->bErase = 0;
            lpEvent->State[0] = 1;
            lpEvent->State[1] = 0;
        }
        break;
    case 1:
        if (++lpEvent->State[1] == 30)
        {
            SetCamCtrlMode(CAM_CTRL_PATH);

            lpEvent->lpMdl[0]->bErase = 1;
            lpEvent->State[0] = 2;
        }
        break;
    }
}







static void InitS0008Event001(EVENT_MNG_ST *lpEvent)
{


    if (GameSt.PlayerId != 1 || CheckEventFlag(1728))
    {
        lpEvent->State[2] = 2;
    }


    if (!GameSt.PlayerId) {
        struct _mdlmng *lpObj = &MdlMng[MDLMNG_OBJ];
        int ObjIndex;
        ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, 10);
        FreeMdlMng(&lpObj[ObjIndex]);
    }
}







static void PlayS0008Event001(EVENT_MNG_ST *lpEvent)
{

    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    sceVu0FVECTOR WaterDropSEPos = {45.0f, 0.0f, -28.0f, 0.0f};
    sceVu0FVECTOR Range;

    switch (lpEvent->State[2])
    {
    case 1:
        Range = (sceVu0FVECTOR){48.5f, -28.0f, 49.5f, -25.0f};
        if (CheckSquareRange(lpMy->Pos, Range))
        {
            EasyEneAppear(2);
            SND_Play3D(1104, 64, 0, &WaterDropSEPos, 100.0f);


            SetEventFlag(1728);
            lpEvent->State[2] = 2;
        }



        break;
    }
}






static void ActiS0008Event001(EVENT_MNG_ST *lpEvent, unsigned int Id)
{
    switch (Id) {
    case 1:
        if (lpEvent->State[2] < 2)
        {
            KnMsgMng_SendMsg(400012);
            lpEvent->State[2] = 1;
        }


        break;
    }
}
