#include "Ene.h"
#include "Event.h"
#include "Hmd.h"
#include "Main.h"
#include "Map.h"
#include "Model.h"
#include "menu/MenuTD.h"
#include "sce/string.h"

EVENT_MNG_ST EventMngSt[50];

void SetEventFunc(void)
{
    memset(EventMngSt, 0, sizeof(EventMngSt));

    switch (GameSt.sceneNo) {
    case 1:
        SetEventFuncS0001();
        break;
    case 2:
        SetEventFuncS0002();
        break;
    case 6:
        SetEventFuncS0006();
        break;
    case 8:
        SetEventFuncS0008();
        break;
    case 9:
        SetEventFuncS0009();
        break;
    case 10:
        SetEventFuncS0010();
        break;
    case 31:
        SetEventFuncS0031();
        break;
    case 32:
        SetEventFuncS0032();
        break;
    case 33:
        SetEventFuncS0033();
        break;
    case 34:
        SetEventFuncS0034();
        break;
    case 35:
        SetEventFuncS0035();
        break;
    case 40:
        SetEventFuncS0040();
        break;
    case 41:
        SetEventFuncS0041();
        break;
    case 51:
        SetEventFuncS0051();
        break;
    case 83:
        SetEventFuncS0083();
        break;
    case 85:
        SetEventFuncS0085();
        break;
    }
}

void InitEventFunc(void)
{
    EVENT_MNG_ST *lpEvent;

    for (lpEvent = EventMngSt; lpEvent != &EventMngSt[50]; lpEvent++) {
        if (lpEvent->InitFunc) {
            lpEvent->InitFunc(lpEvent);
        }
    }
}

void PlayEventFunc(void)
{
    EVENT_MNG_ST *lpEvent;

    if (GameSt.GameMode) {
        return;
    }
    if (GameSt.Pause) {
        return;
    }
    if (Menu_TD_IsPlay()) {
        return;
    }

    for (lpEvent = EventMngSt; lpEvent != &EventMngSt[50]; lpEvent++) {
        if (lpEvent->PlayFunc) {
            lpEvent->PlayFunc(lpEvent);
        }
    }
}

void ActiEventFunc(unsigned int EventNo, unsigned int Id)
{
    EVENT_MNG_ST *lpEvent = &EventMngSt[EventNo];

    if (lpEvent->ActiFunc) {
        lpEvent->ActiFunc(lpEvent, Id);
    }
}

int CheckSquareRange(float *Pos, float *Range)
{
    if (Pos[0] < Range[0] || Pos[0] > Range[2] || Pos[2] < Range[1] || Pos[2] > Range[3]) {
        return 0;
    }
    return 1;
}

void EasyEneAppear(int CtrlId)
{
    MAP_PARTS_INFO *lpParts = GetMapPartsInfoByCtrlId(2, CtrlId);
    int MdlMngIndex = GetMdlMngIndexByCtrlId(2, CtrlId);
    struct _mdlmng *lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];
    int EneDataIndex;
    int EneNo = lpParts->MdlKindId;

    EneDataIndex = GetMdlDataIndexFromMapMdlInfo(2, EneNo);

    if (lpParts && EneDataIndex != -1) {
        EneAppear(EneNo, EneDataIndex, lpMdlMng, lpParts->Pos, lpParts->Ang[1], lpParts->Scl, 1,
                  65535, 0, NULL, NULL);
    }
}

void EasyEneAppearEx(int CtrlId, unsigned short AnimId, unsigned char bLogicFree)
{
    MAP_PARTS_INFO *lpParts = GetMapPartsInfoByCtrlId(2, CtrlId);
    int MdlMngIndex = GetMdlMngIndexByCtrlId(2, CtrlId);
    struct _mdlmng *lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];
    int EneDataIndex;
    int EneNo = lpParts->MdlKindId;

    EneDataIndex = GetMdlDataIndexFromMapMdlInfo(2, EneNo);

    if (lpParts && EneDataIndex != -1) {
        EneAppear(EneNo, EneDataIndex, lpMdlMng, lpParts->Pos, lpParts->Ang[1], lpParts->Scl, 1,
                  AnimId, bLogicFree, NULL, NULL);
    }
}

void EventEneHitCheck(struct _mdlmng *lpEne)
{
    if (!lpEne->GravOff) {
        lpEne->Pos[1] += 0.1f;
    }
    if (!lpEne->MapHitOff) {
        lpEne->HitFlag = CheckHitMapGetMdlMng(lpEne, lpEne->lpHitMap);
    }
}

void SetEventModelDrawAndHit(struct _mdlmng *lpMdl, unsigned char OnOff)
{
    lpMdl->bErase = OnOff;
    lpMdl->HitOff = OnOff;
}
