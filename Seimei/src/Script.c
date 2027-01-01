#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "ClothSimulator.h"
#include "Ene.h"
#include "EtcEvent.h"
#include "Fade.h"
#include "File.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Map.h"
#include "Memory.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "Object.h"
#include "Pad.h"
#include "Peep.h"
#include "PointLight.h"
#include "Riddle.h"
#include "Scene.h"
#include "Script.h"
#include "Sound/SndVoice.h"
#include "Sound/VagStm.h"
#include "menu/KuonMenu.h"
#include "menu/MenuTD.h"
#include "sfx/Sfx.h"
#include "sfx/SfxPLight.h"
#include "sfx/SfxPostEffect.h"
#include "sfx/SfxScriptIF.h"
#include "fslibscr.h"
#include "sce/eestruct.h"
#include "sce/libpkt.h"
#include "sce/libvu0.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* Defined in sources whose headers are not in the tree yet. */
extern sceVu0FVECTOR V0;
void SetLightDizzy(int Mode);          /* Dizzy.c */
void FECard_Enable_Draw(int bEnable_); /* FrontEnd/FrontEnd_Card.c */
int Msg_GetDizzyOffFlag(void);         /* msg_util.c */

/* What stands in the first element of the table of MdlMng a kind of model owns, with Event.h's. */
#define MDLMNG_MAP 0       /* derived name */
#define MDLMNG_OBJ 48      /* derived name */
#define MDLMNG_ITEM 144    /* derived name */
#define MDLMNG_MY 160      /* derived name */
#define MDLMNG_ENE 161     /* derived name */
#define MDLMNG_ENE_END 211 /* derived name */
#define MDLMNG_RIDDLE 219  /* derived name */

/* A script function's argument n as a float: the script keeps the bits. */
#define SCR_ARG_F(ss, n) (*(float *)&(ss)->arg[n].val) /* derived name */

/* A fade's color, copied as one quadword. */
typedef struct {
    int col[4];
} __attribute__((aligned(16))) FADE_COLOR; /* derived name */

unsigned char GameEventFlag[256];

static unsigned char *gpScrBuf;

static struct _mdlmng *GetScriptMdlMng(int MdlType, int CtrlId, int bCheck);
static void SetScriptFunction(void);
static void SCR_GetEventFlag(SCR_FIFO *ss);
static void SCR_SetEventFlag(SCR_FIFO *ss);
static void SCR_GetEventFlag8(SCR_FIFO *ss);
static void SCR_SetEventFlag8(SCR_FIFO *ss);
static void SCR_SetGoToTitle(SCR_FIFO *ss);
static void SCR_SetGoToEnding(SCR_FIFO *ss);
static void SCR_CheckEnterCircle(SCR_FIFO *ss);
static void SCR_CheckEnterRectangle(SCR_FIFO *ss);
static void SCR_CheckEnterRectangleByCtrlId(SCR_FIFO *ss);
static void SCR_ChangeAnimation(SCR_FIFO *ss);
static void SCR_SetAnimLastFrame(SCR_FIFO *ss);
static void SCR_DeleteModel(SCR_FIFO *ss);
static void SCR_SetModelHitOff(SCR_FIFO *ss);
static void SCR_SetModelErase(SCR_FIFO *ss);
static void SCR_SetModelFade(SCR_FIFO *ss);
static void SCR_SetModelPlace(SCR_FIFO *ss);
static void SCR_GetModelPos(SCR_FIFO *ss);
static void SCR_CheckModelUse(SCR_FIFO *ss);
static void SCR_StabilizeModelCloth(SCR_FIFO *ss);
static void SCR_EneAppear(SCR_FIFO *ss);
static void SCR_CheckEneDead(SCR_FIFO *ss);
static void SCR_EneAppearOutLogic(SCR_FIFO *ss);
static void SCR_SetEneInLogic(SCR_FIFO *ss);
static void SCR_SetEneOutLogic(SCR_FIFO *ss);
static void SCR_SetEneStop(SCR_FIFO *ss);
static void SCR_SetEneDisableSearch(SCR_FIFO *ss);
static void SCR_SetEneHpRate(SCR_FIFO *ss);
static void SCR_SetEneRebirthTimes(SCR_FIFO *ss);
static void SCR_CheckEneRebirth(SCR_FIFO *ss);
static void SCR_MyControlOff(SCR_FIFO *ss);
static void SCR_MyControlOn(SCR_FIFO *ss);
static void SCR_SetMyPlace(SCR_FIFO *ss);
static void SCR_AddMySpiritNum(SCR_FIFO *ss);
static void SCR_SetMyEquip(SCR_FIFO *ss);
static void SCR_SetMyCrouch(SCR_FIFO *ss);
static void SCR_SetMyTotter(SCR_FIFO *ss);
static void SCR_SetMyMukade(SCR_FIFO *ss);
static void SCR_SetMyNormalMode(SCR_FIFO *ss);
static void SCR_SendMessage(SCR_FIFO *ss);
static void SCR_CheckMessage(SCR_FIFO *ss);
static void SCR_GetMessageSelectId(SCR_FIFO *ss);
static void SCR_SendMessageWithMdlAnim(SCR_FIFO *ss);
static void SCR_SendMessageVoice(SCR_FIFO *ss);
static void SCR_SendMessageVoiceWithMdlAnim(SCR_FIFO *ss);
static void SCR_StartDrama(SCR_FIFO *ss);
static void SCR_CheckDrama(SCR_FIFO *ss);
static void SCR_SetCamModePath(SCR_FIFO *ss);
static void SCR_SetCamModeFree(SCR_FIFO *ss);
static void SCR_GetNowCamIndex(SCR_FIFO *ss);
static void SCR_SetCamModeFreeTarget(SCR_FIFO *ss);
static void SCR_SetCamPathDirect(SCR_FIFO *ss);
static void SCR_SetLoadCamReserve(SCR_FIFO *ss);
static void SCR_SetPhantomBlast(SCR_FIFO *ss);
static void SCR_SetScreenSway(SCR_FIFO *ss);
static void SCR_SetScreenDizzy(SCR_FIFO *ss);
static void SCR_SetPeepCamera(SCR_FIFO *ss);
static void SCR_StopPeepCamera(SCR_FIFO *ss);
static void SCR_CheckPeepManual(SCR_FIFO *ss);
static void SCR_GetItem(SCR_FIFO *ss);
static void SCR_GetItem2(SCR_FIFO *ss);
static void SCR_GetItemNum(SCR_FIFO *ss);
static void SCR_AddItemNum(SCR_FIFO *ss);
static void SCR_SetMapSfxErase(SCR_FIFO *ss);
static void SCR_GenerateSfx(SCR_FIFO *ss);
static void SCR_GenerateBugs(SCR_FIFO *ss);
static void SCR_SetBugColor(SCR_FIFO *ss);
static void SCR_SfxIdol(SCR_FIFO *ss);
static void SCR_PlayVagStm(SCR_FIFO *ss);
static void SCR_StopVagStm(SCR_FIFO *ss);
static void SCR_FadeOutVagStm(SCR_FIFO *ss);
static void SCR_CheckPlayVagStm(SCR_FIFO *ss);
static void SCR_FadeInScreen(SCR_FIFO *ss);
static void SCR_FadeOutScreen(SCR_FIFO *ss);
static void SCR_FadeOutInScreen(SCR_FIFO *ss);
static void SCR_FadeOutSceneLoad(SCR_FIFO *ss);
static void SCR_SetObjPointLightOn(SCR_FIFO *ss);
static void SCR_SetObjPointLightOff(SCR_FIFO *ss);
static void SCR_SetObjMovePathDirect(SCR_FIFO *ss);
static void SCR_FreeObjMovePath(SCR_FIFO *ss);
static void SCR_CheckObjMovePath(SCR_FIFO *ss);
static void SCR_SetObjTalkStart(SCR_FIFO *ss);
static void SCR_SetObjTalkStart2(SCR_FIFO *ss);
static void SCR_SetObjTalkEnd(SCR_FIFO *ss);
static void SCR_SetCaveFaceStart(SCR_FIFO *ss);
static void SCR_SetObjFollowMe(SCR_FIFO *ss);
static void SCR_FreeObjFollowMode(SCR_FIFO *ss);
static void SCR_SetObjPointLightOn_Ex(SCR_FIFO *ss);
static void SCR_SetObjPointLightOff_Ex(SCR_FIFO *ss);
static void SCR_SetSe2D(SCR_FIFO *ss);
static void SCR_SetSe3DUsePoint(SCR_FIFO *ss);
static void SCR_SetSe3DUseModel(SCR_FIFO *ss);
static void SCR_StopSe(SCR_FIFO *ss);
static void SCR_SetEventMassSpiderStartRoom(SCR_FIFO *ss);
static void SCR_SetEventMassSpiderStartCorpse(SCR_FIFO *ss);
static void SCR_SetEventMassSpiderEnd(SCR_FIFO *ss);
static void SCR_SetRiddle(SCR_FIFO *ss);
static void SCR_GetRiddleResult(SCR_FIFO *ss);
static void SCR_SetSugorokuFlag(SCR_FIFO *ss);
static void SCR_SetSceneLoad(SCR_FIFO *ss);
static void SCR_SetFrontEndDraw(SCR_FIFO *ss);
static void SCR_SetMovieLoad(SCR_FIFO *ss);
static void SCR_SetScriptHeartBeat(SCR_FIFO *ss);
static void SCR_SetMenuTD(SCR_FIFO *ss);
static void SCR_GetGameLevel(SCR_FIFO *ss);
static void SCR_CheckItemMenuOpen(SCR_FIFO *ss);
static void SCR_SetPadVib(SCR_FIFO *ss);
static void SCR_CheckMenuTD(SCR_FIFO *ss);
static void SCR_DebugPrint(SCR_FIFO *ss);




































int InitScript(unsigned char *FileName)
{
    GameSt.ScriptMode = 0;

    FileRead((char *)FileName, -1, &gpScrBuf, 0, -1, FILETYPE_SCRIPT, 0);

    return 1;
}






int SetScript(int size, void *lpScrBuf)
{

    if (fsScr_ScriptInit(lpScrBuf, size) == 0)
        return 0;



    SetScriptFunction();

    if (fsScr_ScriptStart(32767) <= 0)
        return 0;


    GameSt.ScriptMode = 1;
    return 1;
}






void FreeScript(void)
{
    GameSt.ScriptMode = 0;

    if (gpScrBuf != NULL) {
        MemFree(gpScrBuf);
        gpScrBuf = NULL;
    }
}






void ScriptProc(void)
{
    if (GameSt.Pause == 0) {
        if (GameSt.ScriptMode != 0) {
            fsScr_ScriptProc();
        }
    }
}






static void SetScriptFunction(void)
{

    fsScr_SetScrFunc(10, SCR_GetEventFlag);
    fsScr_SetScrFunc(11, SCR_SetEventFlag);
    fsScr_SetScrFunc(12, SCR_GetEventFlag8);
    fsScr_SetScrFunc(13, SCR_SetEventFlag8);

    fsScr_SetScrFunc(15, SCR_SetGoToTitle);
    fsScr_SetScrFunc(16, SCR_SetGoToEnding);

    fsScr_SetScrFunc(20, SCR_CheckEnterCircle);
    fsScr_SetScrFunc(21, SCR_CheckEnterRectangle);
    fsScr_SetScrFunc(22, SCR_CheckEnterRectangleByCtrlId);

    fsScr_SetScrFunc(30, SCR_ChangeAnimation);
    fsScr_SetScrFunc(31, SCR_SetAnimLastFrame);

    fsScr_SetScrFunc(40, SCR_DeleteModel);
    fsScr_SetScrFunc(41, SCR_SetModelHitOff);
    fsScr_SetScrFunc(42, SCR_SetModelErase);
    fsScr_SetScrFunc(43, SCR_SetModelFade);
    fsScr_SetScrFunc(44, SCR_SetModelPlace);
    fsScr_SetScrFunc(45, SCR_GetModelPos);
    fsScr_SetScrFunc(46, SCR_CheckModelUse);
    fsScr_SetScrFunc(47, SCR_StabilizeModelCloth);

    fsScr_SetScrFunc(50, SCR_EneAppear);
    fsScr_SetScrFunc(51, SCR_CheckEneDead);
    fsScr_SetScrFunc(52, SCR_EneAppearOutLogic);
    fsScr_SetScrFunc(53, SCR_SetEneInLogic);
    fsScr_SetScrFunc(54, SCR_SetEneStop);
    fsScr_SetScrFunc(55, SCR_SetEneDisableSearch);
    fsScr_SetScrFunc(56, SCR_SetEneOutLogic);
    fsScr_SetScrFunc(57, SCR_SetEneHpRate);
    fsScr_SetScrFunc(58, SCR_SetEneRebirthTimes);
    fsScr_SetScrFunc(59, SCR_CheckEneRebirth);

    fsScr_SetScrFunc(70, SCR_MyControlOff);
    fsScr_SetScrFunc(71, SCR_MyControlOn);
    fsScr_SetScrFunc(72, SCR_SetMyPlace);
    fsScr_SetScrFunc(73, SCR_AddMySpiritNum);
    fsScr_SetScrFunc(74, SCR_SetMyEquip);
    fsScr_SetScrFunc(75, SCR_SetMyCrouch);
    fsScr_SetScrFunc(76, SCR_SetMyTotter);
    fsScr_SetScrFunc(77, SCR_SetMyMukade);
    fsScr_SetScrFunc(78, SCR_SetMyNormalMode);

    fsScr_SetScrFunc(100, SCR_SendMessage);
    fsScr_SetScrFunc(101, SCR_CheckMessage);
    fsScr_SetScrFunc(102, SCR_GetMessageSelectId);
    fsScr_SetScrFunc(103, SCR_SendMessageWithMdlAnim);
    fsScr_SetScrFunc(104, SCR_SendMessageVoice);
    fsScr_SetScrFunc(105, SCR_SendMessageVoiceWithMdlAnim);

    fsScr_SetScrFunc(110, SCR_StartDrama);
    fsScr_SetScrFunc(111, SCR_CheckDrama);

    fsScr_SetScrFunc(150, SCR_SetCamModePath);
    fsScr_SetScrFunc(151, SCR_SetCamModeFree);
    fsScr_SetScrFunc(152, SCR_GetNowCamIndex);
    fsScr_SetScrFunc(153, SCR_SetCamModeFreeTarget);
    fsScr_SetScrFunc(154, SCR_SetCamPathDirect);
    fsScr_SetScrFunc(155, SCR_SetLoadCamReserve);

    fsScr_SetScrFunc(160, SCR_SetPhantomBlast);
    fsScr_SetScrFunc(161, SCR_SetScreenSway);
    fsScr_SetScrFunc(162, SCR_SetScreenDizzy);

    fsScr_SetScrFunc(170, SCR_SetPeepCamera);
    fsScr_SetScrFunc(171, SCR_StopPeepCamera);
    fsScr_SetScrFunc(172, SCR_CheckPeepManual);

    fsScr_SetScrFunc(180, SCR_GetItem);
    fsScr_SetScrFunc(181, SCR_GetItemNum);
    fsScr_SetScrFunc(182, SCR_AddItemNum);
    fsScr_SetScrFunc(183, SCR_GetItem2);

    fsScr_SetScrFunc(190, SCR_SetMapSfxErase);
    fsScr_SetScrFunc(191, SCR_GenerateSfx);
    fsScr_SetScrFunc(192, SCR_GenerateBugs);
    fsScr_SetScrFunc(193, SCR_SetBugColor);
    fsScr_SetScrFunc(194, SCR_SfxIdol);

    fsScr_SetScrFunc(200, SCR_PlayVagStm);
    fsScr_SetScrFunc(201, SCR_StopVagStm);
    fsScr_SetScrFunc(202, SCR_FadeOutVagStm);
    fsScr_SetScrFunc(203, SCR_CheckPlayVagStm);

    fsScr_SetScrFunc(210, SCR_FadeInScreen);
    fsScr_SetScrFunc(211, SCR_FadeOutScreen);
    fsScr_SetScrFunc(212, SCR_FadeOutInScreen);
    fsScr_SetScrFunc(213, SCR_FadeOutSceneLoad);

    fsScr_SetScrFunc(250, SCR_SetObjPointLightOn);
    fsScr_SetScrFunc(251, SCR_SetObjPointLightOff);
    fsScr_SetScrFunc(252, SCR_SetObjMovePathDirect);
    fsScr_SetScrFunc(253, SCR_CheckObjMovePath);
    fsScr_SetScrFunc(254, SCR_SetObjTalkStart);
    fsScr_SetScrFunc(255, SCR_SetObjTalkEnd);
    fsScr_SetScrFunc(256, SCR_SetCaveFaceStart);
    fsScr_SetScrFunc(257, SCR_FreeObjMovePath);
    fsScr_SetScrFunc(258, SCR_SetObjFollowMe);
    fsScr_SetScrFunc(259, SCR_FreeObjFollowMode);
    fsScr_SetScrFunc(260, SCR_SetObjPointLightOn_Ex);
    fsScr_SetScrFunc(261, SCR_SetObjPointLightOff_Ex);
    fsScr_SetScrFunc(262, SCR_SetObjTalkStart2);

    fsScr_SetScrFunc(290, SCR_SetSe2D);
    fsScr_SetScrFunc(291, SCR_SetSe3DUsePoint);
    fsScr_SetScrFunc(292, SCR_SetSe3DUseModel);
    fsScr_SetScrFunc(293, SCR_StopSe);

    fsScr_SetScrFunc(300, SCR_SetEventMassSpiderStartRoom);
    fsScr_SetScrFunc(301, SCR_SetEventMassSpiderStartCorpse);
    fsScr_SetScrFunc(302, SCR_SetEventMassSpiderEnd);

    fsScr_SetScrFunc(350, SCR_SetRiddle);
    fsScr_SetScrFunc(351, SCR_GetRiddleResult);

    fsScr_SetScrFunc(380, SCR_SetSugorokuFlag);

    fsScr_SetScrFunc(390, SCR_SetSceneLoad);
    fsScr_SetScrFunc(391, SCR_SetFrontEndDraw);
    fsScr_SetScrFunc(392, SCR_SetMovieLoad);
    fsScr_SetScrFunc(393, SCR_SetScriptHeartBeat);
    fsScr_SetScrFunc(394, SCR_SetMenuTD);
    fsScr_SetScrFunc(395, SCR_GetGameLevel);
    fsScr_SetScrFunc(396, SCR_CheckItemMenuOpen);
    fsScr_SetScrFunc(397, SCR_SetPadVib);
    fsScr_SetScrFunc(398, SCR_CheckMenuTD);

    fsScr_SetScrFunc(399, SCR_DebugPrint);


    fsScr_SetGameVal(0, &GameSt);
    fsScr_SetGameVal(1, GameEventFlag);
}
















static void SCR_GetEventFlag(SCR_FIFO *ss)
{
    int Flag;
    int Index;
    Flag = ss->arg[0].val;
    Index = Flag / 8;
    Flag = 1 << (Flag % 8);

    fsScr_SetPointerData(&ss->arg[1], (GameEventFlag[Index] & Flag) ? 1 : 0);

    ss->kind = 0;
}

static void SCR_SetEventFlag(SCR_FIFO *ss)
{
    int Flag;
    int Index;






    Flag = ss->arg[0].val;
    Index = Flag / 8;
    Flag = 1 << (Flag % 8);


    if (ss->arg[1].val) { GameEventFlag[Index] |= Flag; } else {

        GameEventFlag[Index] &= ~Flag;
    }
    ss->kind = 0;
}







static void SCR_GetEventFlag8(SCR_FIFO *ss)
{






    fsScr_SetPointerData(&ss->arg[1], GameEventFlag[ss->arg[0].val / 8]);

    ss->kind = 0;
}















static void SCR_SetEventFlag8(SCR_FIFO *ss)
{
    GameEventFlag[ss->arg[0].val / 8] = ss->arg[1].val;

    ss->kind = 0;
}









static void SCR_SetGoToTitle(SCR_FIFO *ss)
{
    SetGoToTitleFade();

    ss->kind = 0;
}







static void SCR_SetGoToEnding(SCR_FIFO *ss)
{
    SetGoToEndingFade();

    ss->kind = 0;
}










static void SCR_CheckEnterCircle(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng; struct _mdlmng *lpStart; struct _mdlmng *lpEnd; float CircleX; float CircleZ; float CircleR; float x; float z;
    float r;
    CircleX = SCR_ARG_F(ss, 1);
    CircleZ = SCR_ARG_F(ss, 2);
    CircleR = SCR_ARG_F(ss, 3);


    switch (ss->arg[0].val) { case 0:
        lpStart = &MdlMng[MDLMNG_MY]; lpEnd = &MdlMng[MDLMNG_MY + 1]; break;
    case 1: lpStart = &MdlMng[MDLMNG_ENE]; lpEnd = &MdlMng[MDLMNG_ENE_END]; break;
    case 2: lpStart = &MdlMng[MDLMNG_ENE_END]; lpEnd = &MdlMng[MDLMNG_RIDDLE]; break;
    case 4: lpStart = &MdlMng[MDLMNG_OBJ]; lpEnd = &MdlMng[MDLMNG_ITEM]; break;
    case 10: lpStart = &MdlMng[MDLMNG_ITEM]; lpEnd = &MdlMng[MDLMNG_MY]; break;



    default:

        fsScr_SetPointerData(&ss->arg[4], -1);
        ss->kind = 0;
        return;
    }






















    for (lpMdlMng = lpStart; lpMdlMng < lpEnd; lpMdlMng++) {
        if (lpMdlMng->bUse) {

            x = lpMdlMng->Pos[0] - CircleX;
            z = lpMdlMng->Pos[2] - CircleZ;
            r = lpMdlMng->HitSize + CircleR;

            if (x * x + z * z < r * r) {

                fsScr_SetPointerData(&ss->arg[4], lpMdlMng - lpStart);
                ss->kind = 0;
                return; }
        }
    }

    fsScr_SetPointerData(&ss->arg[4], -1);
    ss->kind = 0;
}







static void SCR_CheckEnterRectangle(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng; struct _mdlmng *lpStart; struct _mdlmng *lpEnd; float MinX; float MinZ; float MaxX;
    float MaxZ;
    MinX = SCR_ARG_F(ss, 1);
    MinZ = SCR_ARG_F(ss, 2);
    MaxX = SCR_ARG_F(ss, 3);
    MaxZ = SCR_ARG_F(ss, 4);


    if (MinX > MaxX) {
        MinX = SCR_ARG_F(ss, 3);
        MaxX = SCR_ARG_F(ss, 1);
    }
    if (MinZ > MaxZ) {
        MinZ = SCR_ARG_F(ss, 4);
        MaxZ = SCR_ARG_F(ss, 2);
    }

    switch (ss->arg[0].val) {
    case 0: lpStart = &MdlMng[MDLMNG_MY]; lpEnd = &MdlMng[MDLMNG_MY + 1]; break;
    case 1: lpStart = &MdlMng[MDLMNG_ENE]; lpEnd = &MdlMng[MDLMNG_ENE_END]; break;
    case 2: lpStart = &MdlMng[MDLMNG_ENE_END]; lpEnd = &MdlMng[MDLMNG_RIDDLE]; break;
    case 4: lpStart = &MdlMng[MDLMNG_OBJ]; lpEnd = &MdlMng[MDLMNG_ITEM]; break;
    case 10: lpStart = &MdlMng[MDLMNG_ITEM]; lpEnd = &MdlMng[MDLMNG_MY]; break;



    default:

        fsScr_SetPointerData(&ss->arg[5], -1);
        ss->kind = 0;
        return;
    }






















    for (lpMdlMng = lpStart; lpMdlMng < lpEnd; lpMdlMng++) {
        if (lpMdlMng->bUse)

            if (lpMdlMng->Pos[0] >= MinX && lpMdlMng->Pos[0] <= MaxX && lpMdlMng->Pos[2] >= MinZ &&
                lpMdlMng->Pos[2] <= MaxZ) {

                fsScr_SetPointerData(&ss->arg[5], lpMdlMng - lpStart);
                ss->kind = 0;
                return;
            }
    }

    fsScr_SetPointerData(&ss->arg[5], -1);
    ss->kind = 0;
}







static void SCR_CheckEnterRectangleByCtrlId(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng; float MinX; float MinZ; float MaxX;
    float MaxZ;
    MinX = SCR_ARG_F(ss, 1);
    MinZ = SCR_ARG_F(ss, 2);
    MaxX = SCR_ARG_F(ss, 3);
    MaxZ = SCR_ARG_F(ss, 4);


    if (MinX > MaxX) {
        MinX = SCR_ARG_F(ss, 3);
        MaxX = SCR_ARG_F(ss, 1);
    }
    if (MinZ > MaxZ) {
        MinZ = SCR_ARG_F(ss, 4);
        MaxZ = SCR_ARG_F(ss, 2);
    }

    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[5].val, 1);
    if (lpMdlMng == NULL) {
        fsScr_SetPointerData(&ss->arg[6], -1);
        ss->kind = 0;
        return;
    }






















    if (lpMdlMng->Pos[0] >= MinX && lpMdlMng->Pos[0] <= MaxX && lpMdlMng->Pos[2] >= MinZ &&
        lpMdlMng->Pos[2] <= MaxZ) {
        fsScr_SetPointerData(&ss->arg[6], 0);
        ss->kind = 0;
        return;
    }

    fsScr_SetPointerData(&ss->arg[6], -1);
    ss->kind = 0;
}










static void SCR_ChangeAnimation(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    ChangeAnimParam(lpMdlMng, ss->arg[2].val, SCR_ARG_F(ss, 3));

    ss->kind = 0;
}







static void SCR_SetAnimLastFrame(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }
    SetAnimLastFrame(lpMdlMng);

    ss->kind = 0;
}











static void SCR_DeleteModel(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    FreeMdlMng(lpMdlMng);

    ss->kind = 0;
}







static void SCR_SetModelHitOff(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    lpMdlMng->HitOff = ss->arg[2].val;

    ss->kind = 0;
}







static void SCR_SetModelErase(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    lpMdlMng->bErase = ss->arg[2].val;

    ss->kind = 0;
}







static void SCR_SetModelFade(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    SetMdlFade(lpMdlMng, ss->arg[2].val, 0.01f);
    if (lpMdlMng->FadeType == 1) lpMdlMng->Alpha = 0.0f;

    ss->kind = 0;
}







static void SCR_SetModelPlace(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    lpMdlMng->Pos[0] = SCR_ARG_F(ss, 2);
    lpMdlMng->Pos[1] = SCR_ARG_F(ss, 3);
    lpMdlMng->Pos[2] = SCR_ARG_F(ss, 4);
    lpMdlMng->Ang[1] = NORMALIZE_ANGLE(DEG2RAD(SCR_ARG_F(ss, 5)));


    UpdateWorldMatrixInAnim(lpMdlMng);

    ss->kind = 0;
}







static void SCR_GetModelPos(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        fsScr_SetPointerDataF(&ss->arg[2], 0.0f);
        fsScr_SetPointerDataF(&ss->arg[3], 0.0f);
        fsScr_SetPointerDataF(&ss->arg[4], 0.0f);
        ss->kind = 0;
        return;
    }

    fsScr_SetPointerDataF(&ss->arg[2], lpMdlMng->Pos[0]);
    fsScr_SetPointerDataF(&ss->arg[3], lpMdlMng->Pos[1]);
    fsScr_SetPointerDataF(&ss->arg[4], lpMdlMng->Pos[2]);
    ss->kind = 0;
}







static void SCR_CheckModelUse(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 0);

    if (lpMdlMng != NULL) fsScr_SetPointerData(&ss->arg[0], 1);
    else fsScr_SetPointerData(&ss->arg[0], 0);

    ss->kind = 0;
}







static void SCR_StabilizeModelCloth(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[0].val, ss->arg[1].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    if (GetClothDataId(lpMdlMng) > 0) {
        ReCalcMi3Matrix(lpMdlMng);
        UpdateWorldMatrixInAnim(lpMdlMng);
        CsMngStabilize((unsigned int)lpMdlMng, ss->arg[2].val);
    }



    ss->kind = 0;
}














static void SCR_EneAppear(SCR_FIFO *ss)
{ MAP_PARTS_INFO *lpParts; int MdlMngIndex; struct _mdlmng *lpMdlMng; int EneDataIndex; int EneNo;
    lpParts = GetMapPartsInfoByCtrlId(2, ss->arg[1].val);
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[1].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];


    EneNo = ss->arg[0].val;

    EneDataIndex = GetMdlDataIndexFromMapMdlInfo(2, EneNo);

    if (lpParts != NULL && EneDataIndex != -1) {
        EneAppear(EneNo, EneDataIndex, lpMdlMng, lpParts->Pos, lpParts->Ang[1], V1, 1,
                  ss->arg[2].val, 0, NULL, NULL);
    }

    ss->kind = 0;
}







static void SCR_CheckEneDead(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);


    if (CheckEneDead(&MdlMng[MdlMngIndex + MDLMNG_ENE])) fsScr_SetPointerData(&ss->arg[1], 1);
    else fsScr_SetPointerData(&ss->arg[1], 0);

    ss->kind = 0;
}







static void SCR_EneAppearOutLogic(SCR_FIFO *ss)
{ MAP_PARTS_INFO *lpParts; int MdlMngIndex; struct _mdlmng *lpMdlMng; int EneDataIndex; int EneNo;
    lpParts = GetMapPartsInfoByCtrlId(2, ss->arg[1].val);
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[1].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];


    EneNo = ss->arg[0].val;

    EneDataIndex = GetMdlDataIndexFromMapMdlInfo(2, EneNo);

    if (lpParts != NULL && EneDataIndex != -1) {
        EneAppear(EneNo, EneDataIndex, lpMdlMng, lpParts->Pos, lpParts->Ang[1], lpParts->Scl, 1,
                  ss->arg[2].val, 1, NULL, NULL);
    }

    ss->kind = 0;
}







static void SCR_SetEneInLogic(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng; ENECTRL *lpCtrl;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];
    lpCtrl = lpMdlMng->lpCtrlSt;



    lpCtrl->func.freeEnd = 1;

    ss->kind = 0;
}







static void SCR_SetEneOutLogic(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng; ENECTRL *lpCtrl;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];
    lpCtrl = lpMdlMng->lpCtrlSt;



    lpCtrl->func.SetActFunc[ENEACT_FREE](lpMdlMng, lpCtrl, (unsigned short)ss->arg[1].val);

    ss->kind = 0;
}







static void SCR_SetEneStop(SCR_FIFO *ss)
{
    GameSt.EnePause = ss->arg[0].val;
    ss->kind = 0;
}







static void SCR_SetEneDisableSearch(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng; ENECTRL *lpCtrl;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];
    lpCtrl = lpMdlMng->lpCtrlSt;



    lpCtrl->DisableSearch = ss->arg[1].val;

    ss->kind = 0;
}







static void SCR_SetEneHpRate(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];



    lpMdlMng->Hp = lpMdlMng->Hp * SCR_ARG_F(ss, 1);

    ss->kind = 0;
}







static void SCR_SetEneRebirthTimes(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng; ENECTRL *lpCtrl;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_ENE];
    lpCtrl = lpMdlMng->lpCtrlSt;



    lpCtrl->Rebirth = ss->arg[1].val;

    ss->kind = 0;
}







static void SCR_CheckEneRebirth(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(2, ss->arg[0].val);


    if (CheckEneRebirth(&MdlMng[MdlMngIndex + MDLMNG_ENE])) fsScr_SetPointerData(&ss->arg[1], 1);
    else fsScr_SetPointerData(&ss->arg[1], 0);

    ss->kind = 0;
}










static void SCR_MyControlOff(SCR_FIFO *ss)
{


    if (CheckMyControlOff(&MdlMng[MDLMNG_MY])) {
        SetMyControlOff();
        fsScr_SetPointerData(&ss->arg[0], 1);
    } else {

        fsScr_SetPointerData(&ss->arg[0], 0);
    }

    ss->kind = 0;
}







static void SCR_MyControlOn(SCR_FIFO *ss)
{

    SetMyControlOn();


    if (Msg_GetDizzyOffFlag()) SetMyDizzy(1);

    ss->kind = 0;
}







static void SCR_SetMyPlace(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = &MdlMng[MDLMNG_MY];

    lpMdlMng->Pos[0] = SCR_ARG_F(ss, 0);
    lpMdlMng->Pos[1] = SCR_ARG_F(ss, 1);
    lpMdlMng->Pos[2] = SCR_ARG_F(ss, 2);
    lpMdlMng->Ang[1] = NORMALIZE_ANGLE(DEG2RAD(SCR_ARG_F(ss, 3)));


    StabilizeMyCloth();

    ss->kind = 0;
}











static void SCR_AddMySpiritNum(SCR_FIFO *ss)
{
    ss->kind = 0;
}







static void SCR_SetMyEquip(SCR_FIFO *ss)
{


    SetMyEquip(&MdlMng[MDLMNG_MY], ss->arg[0].val, ss->arg[1].val, ss->arg[2].val, 1);
    ChangeMyEquipSound();
    ss->kind = 0;
}







static void SCR_SetMyCrouch(SCR_FIFO *ss)
{


    SetMyCrouch(&MdlMng[MDLMNG_MY]);
    ss->kind = 0;
}







static void SCR_SetMyTotter(SCR_FIFO *ss)
{
    SetMyTotterMode(0);
    ss->kind = 0;
}







static void SCR_SetMyMukade(SCR_FIFO *ss)
{
    SetMyMukadeMode(ss->arg[0].val);
    ss->kind = 0;
}







static void SCR_SetMyNormalMode(SCR_FIFO *ss)
{
    SetMyNormalMode();
    ss->kind = 0;
}










static void SCR_SendMessage(SCR_FIFO *ss)
{

    if (GetCamCtrlMode() != 2) {
        KnMsgMng_SendMsgEx(ss->arg[0].val, 1, !ss->arg[1].val);
    }

    ss->kind = 0;
}







static void SCR_CheckMessage(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], !KnMsgMng_CheckMsgNone());
    ss->kind = 0;
}







static void SCR_GetMessageSelectId(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], KnMsgMng_GetSelectNum());

    ss->kind = 0;
}







static void SCR_SendMessageWithMdlAnim(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[2].val, ss->arg[3].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }


    if (GetCamCtrlMode() != 2)

        KnMsgMng_SendMsgEx_SetMdlId_AnimId(ss->arg[0].val, 1, !ss->arg[1].val, lpMdlMng - MdlMng,
                                           ss->arg[4].val);

    ss->kind = 0;
}







static void SCR_SendMessageVoice(SCR_FIFO *ss)
{

    if (GetCamCtrlMode() != 2) {



        KnMsgMng_SendMsgEx(ss->arg[0].val, 1, (enum _KUON_MSG__USER_DATA_EN) !ss->arg[1].val | KUON_MSG__USER_DATA__VOICE_ON);
    }

    ss->kind = 0;
}







static void SCR_SendMessageVoiceWithMdlAnim(SCR_FIFO *ss)
{ struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[2].val, ss->arg[3].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }


    if (GetCamCtrlMode() != 2)




        KnMsgMng_SendMsgEx_SetMdlId_AnimId(ss->arg[0].val, 1, (enum _KUON_MSG__USER_DATA_EN) !ss->arg[1].val |
                                                              KUON_MSG__USER_DATA__VOICE_ON,
                                           lpMdlMng - MdlMng, ss->arg[4].val);
    ss->kind = 0;
}










static void SCR_StartDrama(SCR_FIFO *ss)
{
    SetFadeMng(3, (int[4]){0, 0, 0, 0}, 40, NULL, NULL, 0, 0);
    SetFadeDrama(ss->arg[1].val);

    ss->kind = 0;
}







static void SCR_CheckDrama(SCR_FIFO *ss)
{
    if (GetDramaReadFlag() || GetFadeDrama() != -1) fsScr_SetPointerData(&ss->arg[0], 1);
    else fsScr_SetPointerData(&ss->arg[0], 0);

    ss->kind = 0;
}











static void SCR_SetCamModePath(SCR_FIFO *ss)
{
    SetCamCtrlMode(0);

    ss->kind = 0;
}







static void SCR_SetCamModeFree(SCR_FIFO *ss)
{
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR Ang;
    SetCamCtrlMode(1);

    Pos[0] = SCR_ARG_F(ss, 0);
    Pos[1] = SCR_ARG_F(ss, 1);
    Pos[2] = SCR_ARG_F(ss, 2);

    Ang[0] = NORMALIZE_ANGLE(DEG2RAD(SCR_ARG_F(ss, 3)));
    Ang[1] = NORMALIZE_ANGLE(DEG2RAD(SCR_ARG_F(ss, 4)));
    Ang[2] = NORMALIZE_ANGLE(DEG2RAD(SCR_ARG_F(ss, 5)));

    SetCameraPos(Pos);
    SetCameraAng(Ang);

    ss->kind = 0;
}







static void SCR_GetNowCamIndex(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], GetGameCamInfo()->nowIndex);

    ss->kind = 0;
}







static void SCR_SetCamModeFreeTarget(SCR_FIFO *ss)
{
    SetTargetFreeCamera(ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_SetCamPathDirect(SCR_FIFO *ss)
{
    SetCamPathDirect(ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_SetLoadCamReserve(SCR_FIFO *ss)
{
    SetLoadCamReserve(ss->arg[0].val);
    ss->kind = 0;
}












static void SCR_SetPhantomBlast(SCR_FIFO *ss)
{
    struct _mdlmng *lpMdlMng = &MdlMng[MDLMNG_MY];
    sceVu0FVECTOR BlastPos;


    BlastPos[0] = SCR_ARG_F(ss, 1);
    BlastPos[1] = SCR_ARG_F(ss, 2);
    BlastPos[2] = SCR_ARG_F(ss, 3);

    /* The selector and the case are derived: a switch emptied of its work leaves no bytes. */
    switch (ss->arg[0].val) {
    case 0:
        break;
    }




    SetBlast(0.03f, 120.0f, BlastPos, lpMdlMng->Pos, ss->arg[4].val);

    ss->kind = 0;
}








static void SCR_SetScreenSway(SCR_FIFO *ss)
{ struct SFXPOSTEFFECT_FLICKER_ST_ prm;
    if (ss->arg[0].val == 1) {


        prm.amplitude = SCR_ARG_F(ss, 1);
        prm.speed = SCR_ARG_F(ss, 2);
        prm.transparency = SCR_ARG_F(ss, 3);
        SfxPostEffect_SetFlickerParam(&prm);
        SfxPostEffect_SetEnable(0, 1);
    } else {


        SfxPostEffect_SetEnable(0, 0);
    }

    ss->kind = 0;
}







static void SCR_SetScreenDizzy(SCR_FIFO *ss)
{
    SetLightDizzy(ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_SetPeepCamera(SCR_FIFO *ss)
{
    SetPeepCamera(ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_StopPeepCamera(SCR_FIFO *ss)
{
    StopPeepCamera();

    ss->kind = 0;
}







static void SCR_CheckPeepManual(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], CheckPeepManual());

    ss->kind = 0;
}








static void SCR_GetItem(SCR_FIFO *ss)
{
    ItemMng_GetItemProc(ss->arg[0].val, ss->arg[1].val, 1, ss->arg[2].val, ss->arg[3].val);
    ss->kind = 0;
}







static void SCR_GetItem2(SCR_FIFO *ss)
{
#ifdef VERSION_PAL
    if (ss->arg[0].val != 20045)
#endif
    ItemMng_GetItemProc(ss->arg[0].val, ss->arg[1].val, 7, ss->arg[2].val, ss->arg[3].val);
    ss->kind = 0;
}








static void SCR_GetItemNum(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[1], ItemMng_GetItemNum_Direct(ss->arg[0].val));
    ss->kind = 0;
}







static void SCR_AddItemNum(SCR_FIFO *ss)
{
    ItemMng_Add_Direct(ss->arg[0].val, ss->arg[1].val);
    ss->kind = 0;
}












static void SCR_SetMapSfxErase(SCR_FIFO *ss)
{ int MapSfxHdl;
    MapSfxHdl = GetMapSfxHdl(ss->arg[0].val);

    SFX_EnableDraw(MapSfxHdl, !ss->arg[1].val, 0);
    SFX_EnableAction(MapSfxHdl, !ss->arg[1].val, 0);

    ss->kind = 0;
}








static void SCR_GenerateSfx(SCR_FIFO *ss)
{
    int SfxIdx = ss->arg[0].val;
    sceVu0FVECTOR Pos = {SCR_ARG_F(ss, 1), SCR_ARG_F(ss, 2), SCR_ARG_F(ss, 3), 1.0f};
    sceVu0FVECTOR Ang = {SCR_ARG_F(ss, 4), SCR_ARG_F(ss, 5)};
    SFX_Create_OnAng(SfxIdx, Pos, Ang);

    ss->kind = 0;
}








static void SCR_GenerateBugs(SCR_FIFO *ss)
{
    SfxScriptIF_GenerateBugs(SCR_ARG_F(ss, 0), SCR_ARG_F(ss, 1), SCR_ARG_F(ss, 2), SCR_ARG_F(ss, 3), ss->arg[4].val, SCR_ARG_F(ss, 5), SCR_ARG_F(ss, 6), SCR_ARG_F(ss, 7),
                             SCR_ARG_F(ss, 8), ss->arg[9].val, ss->arg[10].val);
    ss->kind = 0;
}







static void SCR_SetBugColor(SCR_FIFO *ss)
{
    SfxScriptIF_SetBugColor((unsigned char)ss->arg[0].val, (unsigned char)ss->arg[1].val,
                            (unsigned char)ss->arg[2].val, (unsigned char)ss->arg[3].val);
    ss->kind = 0;
}







static void SCR_SfxIdol(SCR_FIFO *ss)
{
    SFX_Idle((unsigned char)ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_PlayVagStm(SCR_FIFO *ss)
{

    struct _mdlmng *lpMdlMng = NULL;
    int TrackNo;




    if (ss->arg[3].val == 2 || ss->arg[3].val == 4) {
        lpMdlMng = GetScriptMdlMng(ss->arg[5].val, ss->arg[6].val, 1);
        if (lpMdlMng == NULL) {
            ss->kind = 0;
            return;
        }
    }


    switch (ss->arg[0].val) {
    case VAGSTM_TRACK_BGM:

        StopVagStm(ss->arg[0].val);
        PlayBgmVagStm(ss->arg[1].val, ss->arg[2].val);
        TrackNo = ss->arg[0].val;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        TrackNo = PlayVoiceVagStm(ss->arg[1].val);
        break;

    case VAGSTM_TRACK_GENERAL:
        StopVagStm(ss->arg[0].val);
        PlayGeneralVagStm(ss->arg[1].val);
        TrackNo = ss->arg[0].val;
        break;
    }









    if (lpMdlMng != NULL)
        SetVagStm3D(TrackNo, V0, SCR_ARG_F(ss, 7), lpMdlMng);




    ss->kind = 0;
}







static void SCR_StopVagStm(SCR_FIFO *ss)
{


    StopVagStm(ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_FadeOutVagStm(SCR_FIFO *ss)
{


    SetVagStmFade(ss->arg[0].val, VAGSTM_FADE_STOP, ss->arg[1].val);

    ss->kind = 0;
}







static void SCR_CheckPlayVagStm(SCR_FIFO *ss)
{
    int ret;

    ret = CheckVagStmState(ss->arg[0].val) != 0;

    fsScr_SetPointerData(&ss->arg[1], ret);
    ss->kind = 0;
}










static void SCR_FadeInScreen(SCR_FIFO *ss)
{
    sceVu0IVECTOR Color = {0, 0, 0, 0};

    if (ss->arg[1].val == 1) *(FADE_COLOR *)Color = *(FADE_COLOR *)(int[4]){255, 255, 255, 0};
    SetFadeMng(0, Color, ss->arg[0].val, NULL, NULL, 0, 0);

    ss->kind = 0;
}







static void SCR_FadeOutScreen(SCR_FIFO *ss)
{
    sceVu0IVECTOR Color = {0, 0, 0, 0};

    if (ss->arg[1].val == 1) *(FADE_COLOR *)Color = *(FADE_COLOR *)(int[4]){255, 255, 255, 0};
    SetFadeMng(1, Color, ss->arg[0].val, NULL, NULL, 0, 0);

    ss->kind = 0;
}







static void SCR_FadeOutInScreen(SCR_FIFO *ss)
{
    sceVu0IVECTOR Color = {0, 0, 0, 0};

    if (ss->arg[1].val == 3) *(FADE_COLOR *)Color = *(FADE_COLOR *)(int[4]){255, 255, 255, 0};
    SetFadeMng(2, Color, ss->arg[0].val, NULL, NULL, ss->arg[1].val,
               ss->arg[0].val - ss->arg[2].val);
    ss->kind = 0;
}







static void SCR_FadeOutSceneLoad(SCR_FIFO *ss)
{
    sceVu0IVECTOR Color = {0, 0, 0, 0};

    if (ss->arg[2].val == 1) *(FADE_COLOR *)Color = *(FADE_COLOR *)(int[4]){255, 255, 255, 0};
    SetFadeMng(6, Color, ss->arg[0].val, NULL, NULL, ss->arg[1].val, 0);
    SetFadeSceneLoad(ss->arg[3].val, ss->arg[4].val);

    ss->kind = 0;
}










static void SCR_SetObjPointLightOn(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];

    lpMdlMng->PLightIndex = GetFreePointLightIndex();
    SetPointLightOn(lpMdlMng->PLightIndex, (float[4]){SCR_ARG_F(ss, 1), SCR_ARG_F(ss, 2), SCR_ARG_F(ss, 3)},
                    SCR_ARG_F(ss, 4));
    ss->kind = 0;
}







static void SCR_SetObjPointLightOff(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];

    if (lpMdlMng->PLightIndex > 1) SetPointLightOff(lpMdlMng->PLightIndex);
    lpMdlMng->PLightIndex = 0;

    ss->kind = 0;
}







static void SCR_SetObjMovePathDirect(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    SetObjMovePath(&MdlMng[MdlMngIndex + MDLMNG_OBJ], ss->arg[1].val, ss->arg[2].val, ss->arg[3].val);
    ss->kind = 0;
}







static void SCR_FreeObjMovePath(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    FreeObjMovePath(&MdlMng[MdlMngIndex + MDLMNG_OBJ]);
    ss->kind = 0;
}







static void SCR_CheckObjMovePath(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng; int Ret;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];
    Ret = 0;

    if (lpMdlMng->lpPathMng != NULL) Ret = 1;

    fsScr_SetPointerData(&ss->arg[1], Ret);
    ss->kind = 0;
}







static void SCR_SetObjTalkStart(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    SetObjTalkStart(&MdlMng[MdlMngIndex + MDLMNG_OBJ], ss->arg[1].val, ss->arg[2].val, 0);
    ss->kind = 0;
}







static void SCR_SetObjTalkStart2(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    SetObjTalkStart(&MdlMng[MdlMngIndex + MDLMNG_OBJ], ss->arg[1].val, ss->arg[2].val, ss->arg[3].val);
    ss->kind = 0;
}







static void SCR_SetObjTalkEnd(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    SetObjTalkEnd(&MdlMng[MdlMngIndex + MDLMNG_OBJ]);
    ss->kind = 0;
}







static void SCR_SetCaveFaceStart(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    SetObjCaveFaceStart(&MdlMng[MdlMngIndex + MDLMNG_OBJ]);
    ss->kind = 0;
}







static void SCR_SetObjFollowMe(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    SetObjFollowTarget(&MdlMng[MdlMngIndex + MDLMNG_OBJ], ss->arg[1].val, ss->arg[2].val, &MdlMng[MDLMNG_MY]);
    ss->kind = 0;
}







static void SCR_FreeObjFollowMode(SCR_FIFO *ss)
{ int MdlMngIndex;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);


    FreeObjFollowTarget(&MdlMng[MdlMngIndex + MDLMNG_OBJ]);
    ss->kind = 0;
}







static void SCR_SetObjPointLightOn_Ex(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];

    lpMdlMng->hSfxPLight = SfxPLight_Create(ss->arg[7].val * 0.0166666f);
    if (lpMdlMng->hSfxPLight != 0xffff) {
        SfxPLight_SetRadius(lpMdlMng->hSfxPLight, SCR_ARG_F(ss, 4));
        SfxPLight_SetColor(lpMdlMng->hSfxPLight, (float[4]){SCR_ARG_F(ss, 1), SCR_ARG_F(ss, 2), SCR_ARG_F(ss, 3), 1.0f});
        SfxPLight_SetBlink(lpMdlMng->hSfxPLight, SCR_ARG_F(ss, 5), SCR_ARG_F(ss, 6));
    }

    ss->kind = 0;
}







static void SCR_SetObjPointLightOff_Ex(SCR_FIFO *ss)
{ int MdlMngIndex; struct _mdlmng *lpMdlMng;
    MdlMngIndex = GetMdlMngIndexByCtrlId(1, ss->arg[0].val);
    lpMdlMng = &MdlMng[MdlMngIndex + MDLMNG_OBJ];

    if (lpMdlMng->hSfxPLight != 0xffff) {
        SfxPLight_Delete(lpMdlMng->hSfxPLight, ss->arg[1].val * 0.0166666f);
    }

    lpMdlMng->hSfxPLight = 0xffff;

    ss->kind = 0;
}










































static void SCR_SetSe2D(SCR_FIFO *ss)
{
    int SndHdl;

    SndHdl = SND_Play2D(ss->arg[0].val, ss->arg[1].val, ss->arg[2].val);
    fsScr_SetPointerData(&ss->arg[4], SndHdl);
    ss->kind = 0;
}







static void SCR_SetSe3DUsePoint(SCR_FIFO *ss)
{
    int SndHdl;
    sceVu0FVECTOR Pos;

    Pos[0] = SCR_ARG_F(ss, 4);
    Pos[1] = SCR_ARG_F(ss, 5);
    Pos[2] = SCR_ARG_F(ss, 6);
    Pos[3] = 1.0f;


    if (ss->arg[7].val) {
        SndHdl = SND_Play3D(ss->arg[0].val, ss->arg[1].val, ss->arg[2].val, &Pos, SCR_ARG_F(ss, 3));
    } else {
        SndHdl = SND_Play3DPoint(ss->arg[0].val, ss->arg[1].val, ss->arg[2].val, Pos, SCR_ARG_F(ss, 3));
    }
    fsScr_SetPointerData(&ss->arg[8], SndHdl);
    ss->kind = 0;
}







static void SCR_SetSe3DUseModel(SCR_FIFO *ss)
{ int SndHdl;
    struct _mdlmng *lpMdlMng;
    lpMdlMng = GetScriptMdlMng(ss->arg[4].val, ss->arg[5].val, 1);

    if (lpMdlMng == NULL) {
        ss->kind = 0;
        return;
    }

    if (ss->arg[6].val) {
        SndHdl = SND_Play3D(ss->arg[0].val, ss->arg[1].val, ss->arg[2].val, &lpMdlMng->Pos,
                            SCR_ARG_F(ss, 3));
    } else {
        SndHdl = SND_Play3DPoint(ss->arg[0].val, ss->arg[1].val, ss->arg[2].val, lpMdlMng->Pos, SCR_ARG_F(ss, 3));
    }
    fsScr_SetPointerData(&ss->arg[7], SndHdl);
    ss->kind = 0;
}







static void SCR_StopSe(SCR_FIFO *ss)
{
    SND_Stop(ss->arg[0].val);
    ss->kind = 0;
}











static void SCR_SetEventMassSpiderStartRoom(SCR_FIFO *ss)
{
    EtcEventMng_EneExtGeneEvent_Start_Room(&g_EtcEventMng);
    ss->kind = 0;
}







static void SCR_SetEventMassSpiderStartCorpse(SCR_FIFO *ss)
{
    EtcEventMng_EneExtGeneEvent_Start_Corpse(&g_EtcEventMng);
    ss->kind = 0;
}







static void SCR_SetEventMassSpiderEnd(SCR_FIFO *ss)
{
    EtcEventMng_EneExtGeneEvent_End(&g_EtcEventMng);
    ss->kind = 0;
}










static void SCR_SetRiddle(SCR_FIFO *ss)
{
    SetRiddleMode(ss->arg[0].val);

    ss->kind = 0;
}







static void SCR_GetRiddleResult(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], GetRiddleResult());

    ss->kind = 0;
}








static void SCR_SetSugorokuFlag(SCR_FIFO *ss)
{
    GameSt.Sugoroku |= ss->arg[0].val & 3;

    ss->kind = 0;
}







static void SCR_SetSceneLoad(SCR_FIFO *ss)
{
    SetSceneLoad(ss->arg[0].val, ss->arg[1].val);
    ss->kind = 0;
}







static void SCR_SetFrontEndDraw(SCR_FIFO *ss)
{
    FECard_Enable_Draw(ss->arg[0].val);
    ss->kind = 0;
}







static void SCR_SetMovieLoad(SCR_FIFO *ss)
{
    SetFadeMng(7, (int[4]){0, 0, 0, 0}, 30, NULL, NULL, 0, 0);
    SetFadeMovieLoad(ss->arg[0].val, ss->arg[1].val, ss->arg[2].val);
    ss->kind = 0;
}







static void SCR_SetScriptHeartBeat(SCR_FIFO *ss)
{
    SetScriptHeartBeat(ss->arg[0].val);
    ss->kind = 0;
}







static void SCR_SetMenuTD(SCR_FIFO *ss)
{
    Menu_TD_CallOrder(ss->arg[0].val, ss->arg[1].val, 0);
    ss->kind = 0;
}







static void SCR_GetGameLevel(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], GameSt.GameLevel);
    ss->kind = 0;
}







static void SCR_CheckItemMenuOpen(SCR_FIFO *ss)
{ int bOpen;
    bOpen = KnMenuMng_GetPlayMenu(7);

    if (bOpen == 0) fsScr_SetPointerData(&ss->arg[0], 0);
    else fsScr_SetPointerData(&ss->arg[0], 1);
    ss->kind = 0;
}







static void SCR_SetPadVib(SCR_FIFO *ss)
{
    switch (ss->arg[0].val) {
    case 0:
        PadSetVib(GameSt.padport, ss->arg[1].val, ss->arg[2].val, 0, 0, 0);
        break;
    case 1:
        PadSetVib(GameSt.padport, ss->arg[1].val, ss->arg[2].val, 1, 0, 0);
        break;
    case 2:
        PadSetVib(GameSt.padport, ss->arg[1].val, 1.0f, 0, 1, 0);
        break;
    }



    ss->kind = 0;
}







static void SCR_CheckMenuTD(SCR_FIFO *ss)
{
    fsScr_SetPointerData(&ss->arg[0], Menu_TD_IsPlay());
    ss->kind = 0;
}


















static void SCR_DebugPrint(SCR_FIFO *ss)
{
    ss->kind = 0;
}

















int CheckEventFlag(int EventFlag)
{
    return (GameEventFlag[EventFlag / 8] & (1 << (EventFlag % 8))) ? 1 : 0;
}










void SetEventFlag(int EventFlag)
{
    GameEventFlag[EventFlag / 8] |= 1 << (EventFlag % 8);
}










void ResetEventFlag(int EventFlag)
{
    GameEventFlag[EventFlag / 8] &= ~(1 << (EventFlag % 8));
}








unsigned char CheckEventFlag8(int EventFlag)
{
    return GameEventFlag[EventFlag / 8];
}








void SetEventFlag8(int EventFlag, unsigned char Flag)
{
    GameEventFlag[EventFlag / 8] = Flag;
}






void ClearEventFlag(void)
{
    memset(GameEventFlag, 0, sizeof(GameEventFlag));
}







void SetScriptDirect(unsigned int ScripdId)
{
    fsScr_ScriptStart(ScripdId);
}






/* The model a script means: its kind and its number.  The last parameter has no use in the body: its
 * name is derived. */
static struct _mdlmng *GetScriptMdlMng(int MdlType, int CtrlId, int bCheck)
{
    struct _mdlmng *lpMdlMng;
    int MdlMngIndex;

    switch (MdlType) {
    case 0:
        lpMdlMng = &MdlMng[MDLMNG_MY];
        MdlMngIndex = 0;
        break;
    case 1:
        lpMdlMng = &MdlMng[MDLMNG_ENE];
        MdlMngIndex = GetMdlMngIndexByCtrlId(2, CtrlId);
        break;
    case 3:
        lpMdlMng = &MdlMng[MDLMNG_MAP];
        MdlMngIndex = GetMdlMngIndexByCtrlId(0, CtrlId);
        break;
    case 4:
        lpMdlMng = &MdlMng[MDLMNG_OBJ];
        MdlMngIndex = GetMdlMngIndexByCtrlId(1, CtrlId);
        break;
    case 10:
        lpMdlMng = &MdlMng[MDLMNG_ITEM];
        MdlMngIndex = GetMdlMngIndexByCtrlId(7, CtrlId);
        break;

    default:
        return NULL;
    }

    if (MdlMngIndex < 0) return NULL;

    lpMdlMng += MdlMngIndex;




    return lpMdlMng->bUse ? lpMdlMng : NULL;


}
