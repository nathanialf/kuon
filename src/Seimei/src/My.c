#include "My.h"
#include "Anim.h"
#include "Camera.h"
#include "CharHit.h"
#include "ClothSimulator.h"
#include "Dss.h"
#include "Ene.h"
#include "File.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "Hmd.h"
#include "ItemMng.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "MemoryCard.h"
#include "MovePath.h"
#include "MyAct.h"
#include "Param.h"
#include "Sound/Sec.h"
#include "Sound/SndVoice.h"
#include "Spirit.h"
#include "Vmd.h"
#include "menu/MenuTD.h"
#include "sce/math.h"
#include "sce/stdio.h"
#include "sce/stdlib.h"
#include "sce/string.h"
#include "sfx/Sfx.h"
#include "util.h"

/* Dizzy.c's, declared here because Dizzy.h declares a function of FrontEnd_Card.h otherwise. */
void SetDizzy(int Mode);

/* MyThk.c's, declared here because MyThk.h declares MyThkInit without the arguments it is given. */
void MyThkInit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
void MyThkPlay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
void SetMyPadMode(int Mode);

/* The magnitude of x, which is evaluated twice. */
#define ABS_INT(x) (((x) < 0) ? -(x) : (x)) /* derived name */

/* Where the player, what is on the two buttons and the weapons are. */
#define MDLMNG_MY 160    /* derived name */
#define MDLMNG_EQUIP 211 /* derived name */
#define MDLMNG_WEP 751   /* derived name */
#define MDLDATA_EQUIP 20 /* derived name */
#define MDLDATA_WEP 268  /* derived name */

/* The player's control record, from the model that has it. */
#define MY_CTRL_ST ((MY_CTRL *)MdlMng[MDLMNG_MY].lpCtrlSt) /* derived name */

static MY_CTRL MyCtrlSt[1];
static MY_EQUIP MyEquip[1][2];
static unsigned char MySpiritBuf[2][734000];

static unsigned char ScriptHeart = 0;

static void UpdateMyTimer(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyPadUpdate(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static unsigned int CheckMyEquipSet(struct _mdlmng *lpMy, int button, int type, int id);
static void SetMyEquipDirect(struct _mdlmng *lpMy, int button, int type, int id);
static void FreeMyEquip(int button, int bFreeMdlData);
static void ReadMySpirit(MY_EQUIP *lpEquip, int button);
static void UpdateMyHeartBeat(struct _mdlmng *lpMy);
static int CheckMyNearEnemy(struct _mdlmng *lpMy);
static int CheckMyControl(void);
static void UpdateMyWep(void);
static void UpdateMyHead(struct _mdlmng *lpMy, int HeadId, float *TargetPos, int UpdateFlag);
static void UpdateMyWallHit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);








void ReadMyMdl(void)
{
    int i;
    char fname[128];


    sprintf(fname, "player/c%03d.bnd", GameSt.PlayerId + 1);
    ReadMdlBndFile(fname, 0, 0);


    if (GameSt.PlayerId != 2) {
        for (i = 0; i < 3; i++) {
            sprintf(fname, "player/c%03d_w%02d.bnd", GameSt.PlayerId + 1, i + 1);
            ReadMdlBndFile(fname, MDLDATA_WEP + i, 0);
        }
    }
}






void MyAppear(int MyNo, struct _mdlmng *lpMy, float *Pos, float AngY)
{
    MY_CTRL *lpCtrl;
    ENEPARAM *lpPrm;
    SAVE_DATA *lpSaveData;


    if (!SetMdlMng(lpMy, &MdlData[MyNo]))
        return;
    lpMy->Pos[0] = Pos[0];
    lpMy->Pos[1] = Pos[1];
    lpMy->Pos[2] = Pos[2];
    lpMy->Ang[1] = AngY;

    sceVu0CopyVector(lpMy->PosB, lpMy->Pos);
    sceVu0CopyVector(lpMy->AngB, lpMy->Ang);


    lpCtrl = &MyCtrlSt[lpMy - &MdlMng[MDLMNG_MY]];
    memset(lpCtrl, 0, sizeof(MY_CTRL));
    lpMy->lpCtrlSt = lpCtrl;


    switch (GameSt.PlayerId) {
    case 0:
        lpCtrl->WristObjId = 26;
        break;
    case 1:
        lpCtrl->WristObjId = 16;
        break;
    case 2:
        lpCtrl->WristObjId = 17;
        break;
    }


    lpPrm = lpMy->lpMdlData->lpPrm;


    sceVu0ScaleVectorXYZ(lpMy->Scl, lpMy->Scl, lpPrm->scale / 100.0f);

    lpMy->HitSize = lpPrm->hitR / 100.0f * lpMy->Scl[0];
    lpMy->HitHigh = lpPrm->hitH / 100.0f * lpMy->Scl[1];
    if (lpPrm->shadowSize == 0) lpPrm->shadowSize = 100;
    lpMy->ShadowSize = lpPrm->shadowSize / 100.0f * lpMy->Scl[0];
    lpMy->ShadowHigh = lpPrm->shadowHigh / 100.0f * lpMy->Scl[0];


    lpMy->TeamNoBase = 0;
    lpMy->TeamNo = lpMy->TeamNoBase;


    lpMy->Hp = lpPrm->hp;
    lpCtrl->HpRecMax = lpMy->Hp;

    if (GameSt.LoadStart) {
        lpSaveData = GetSaveData();
        lpMy->Hp = lpSaveData->PlayerInfo.Hp;
    }


    SetMyStay(lpMy, lpCtrl, 0);
    PlayMi3(lpMy);

    lpCtrl->sndHeartHdl = -1;
    lpCtrl->sndConcentrateHdl = -1;


    MyThkInit(lpMy, lpCtrl);
    MyActInit(lpMy, lpCtrl);


    if (lpMy->lpMdlData->lpDss) DssPlay4Init(lpMy);
}






void MyReset(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;


    lpCtrl->sfxLumpHdl = -1;
    SetMyLumpOn();

    lpCtrl->bClinged = 0;
    lpCtrl->bControlOff = 0;
    lpCtrl->lpP030 = NULL;

    lpMy->CharHitOutOff = 0;


    SetMyCrouchDisable(0);


    if (lpCtrl->bCrouch) {
        ENEPARAM *lpPrm = lpMy->lpMdlData->lpPrm;

        lpMy->HitHigh = lpPrm->hitH / 100.0f * lpMy->Scl[1];

        FECard_SetFade(2, 1);
        lpCtrl->bCrouch = 0;
    }


    if (lpCtrl->bDead) {
        lpCtrl->bDead = 0;
        lpMy->Hp = lpCtrl->HpRecMax;
    }

    SetScriptHeartBeat(0);



    SetMyPadMode(0);
}






void MyFree(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MDL_DATA *lpMyData = &MdlData[0];
    struct _mdlmng *lpWep = &MdlMng[MDLMNG_WEP];
    MDL_DATA *lpWepData = &MdlData[MDLDATA_WEP];
    int i;

    CsMngFreeRtaData((unsigned int)lpMy);
    StopHeartBeatSnd(lpMy);
    FreeMdlMng(lpMy);
    FreeMdlData(lpMyData, 1);


    for (i = 0; i < 3; i++, lpWep++, lpWepData++) {
        FreeMdlMng(lpWep);
        FreeMdlData(lpWepData, 1);
    }
}






void MyPlay(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    ENEPARAM *lpPrm = lpMy->lpMdlData->lpPrm;
    sceVu0FVECTOR HeadTarget;
    int HeadUpdate;
    if (GameSt.Pause)
        return;
    if (Menu_TD_IsPlay())
        return;
    if (!lpMy->bUse)
        return;

    sceVu0CopyVector(lpMy->PosB, lpMy->Pos);
    sceVu0CopyVector(lpMy->AngB, lpMy->Ang);


    UpdateMyTimer(lpMy, lpCtrl);


    MyPadUpdate(lpMy, lpCtrl);


    if (GetCamCtrlMode() != 2) {
        CheckMapEventData(lpMy);
    }
    CheckAutoEvent(lpMy);

    CheckEneGetItem();

    if (!lpCtrl->func.actFree) {

        MyThkPlay(lpMy, lpCtrl);

        MyActPlay(lpMy, lpCtrl);
    }

    sceVu0CopyVector(lpCtrl->LastPreAnimPos, lpMy->Pos);


    MasterMove(lpMy);






    HeadUpdate = CheckLookAtEvent(lpMy, 3.0f, DEG2RAD(90), &HeadTarget);
    UpdateMyHead(lpMy, lpPrm->headId, HeadTarget, HeadUpdate);



    UpdateMyWep();


    CheckHitChar(lpMy);









    if (!lpMy->GravOff) lpMy->Pos[1] += 0.1f;

    if (!lpMy->MapHitOff) lpMy->HitFlag = CheckHitMap(lpMy);


    UpdateMyWallHit(lpMy, lpCtrl);

    if (lpMy->HitFlag & 0x1000) lpCtrl->stepTimer = 180;
    if (lpCtrl->stepTimer) lpCtrl->stepTimer--;


    UpdateMyHeartBeat(lpMy);





}





/* What the pad gives the character. */
static void MyPadUpdate(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{

    lpCtrl->key.lpPad = lpPadData[GameSt.padport];
    if (CheckPadEnable(GameSt.padport)) {
        lpCtrl->key.L3H = lpCtrl->key.lpPad->l3h - 128;
        lpCtrl->key.L3V = lpCtrl->key.lpPad->l3v - 128;
        lpCtrl->key.R3H = lpCtrl->key.lpPad->r3h - 128;
        lpCtrl->key.R3V = lpCtrl->key.lpPad->r3v - 128;
    }
    else {
        lpCtrl->key.L3H = 0;
        lpCtrl->key.L3V = 0;
        lpCtrl->key.R3H = 0;
        lpCtrl->key.R3V = 0;
        lpCtrl->key.preL3H = 0;
        lpCtrl->key.preL3V = 0;
        lpCtrl->key.preR3H = 0;
        lpCtrl->key.preR3V = 0;
    }


    SetCamDirLockFlag(lpCtrl->key.L3V, lpCtrl->key.L3H);
}







void ClearMyStruggleStick(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    lpCtrl->key.LStruggle = 0;
    lpCtrl->key.LStruggleB = 0;
    lpCtrl->key.preL3H = lpCtrl->key.L3H;
    lpCtrl->key.preL3V = lpCtrl->key.L3V;

    lpCtrl->key.RStruggle = 0;
    lpCtrl->key.RStruggleB = 0;
    lpCtrl->key.preR3H = lpCtrl->key.R3H;
    lpCtrl->key.preR3V = lpCtrl->key.R3V;
}






/* Counts how hard the player shakes the sticks and hits the buttons. */
void CheckMyStruggleStick(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    unsigned short AddValueStick = 5;
    unsigned short AddValueButton = 10;

    switch (GameSt.GameLevel) {
    case 2:
        AddValueStick = 3;
        AddValueButton = 5;
        break;
    case 3:
        AddValueStick = 1;
        AddValueButton = 1;
        break;
    }

    lpCtrl->key.LStruggleB = lpCtrl->key.LStruggle;
    if (ABS_INT(lpCtrl->key.preL3H - lpCtrl->key.L3H) > 50 ||
        ABS_INT(lpCtrl->key.preL3V - lpCtrl->key.L3V) > 50) {

        lpCtrl->key.LStruggle += AddValueStick;

        lpCtrl->key.preL3H = lpCtrl->key.L3H;
        lpCtrl->key.preL3V = lpCtrl->key.L3V;
    }

    lpCtrl->key.RStruggleB = lpCtrl->key.RStruggle;
    if (ABS_INT(lpCtrl->key.preR3H - lpCtrl->key.R3H) > 50 ||
        ABS_INT(lpCtrl->key.preR3V - lpCtrl->key.R3V) > 50) {

        lpCtrl->key.RStruggle += AddValueStick;

        lpCtrl->key.preR3H = lpCtrl->key.R3H;
        lpCtrl->key.preR3V = lpCtrl->key.R3V;
    }

    if (lpCtrl->key.lpPad->edge.bit.Rright || lpCtrl->key.lpPad->edge.bit.Rleft ||
        lpCtrl->key.lpPad->edge.bit.Rdown || lpCtrl->key.lpPad->edge.bit.Rup) {


        lpCtrl->key.LStruggle += AddValueButton;
        lpCtrl->key.RStruggle += AddValueButton;
    }
}
















MY_EQUIP *GetMyEquip(struct _mdlmng *lpMy, int button)
{
    return &MyEquip[lpMy - &MdlMng[MDLMNG_MY]][button];
}






void InitMyEquip(void)
{
    int i;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    SAVE_DATA *lpSaveData;






    memset(GetMyEquip(lpMy, 0), 0, sizeof(MyEquip[0]));

    if (!GameSt.LoadStart) {


        if (GameSt.StartEquip) {













            ItemMng_Add_Direct(13025, 30);
            ItemMng_Add_Direct(13026, 10);
            ItemMng_Add_Direct(14029, 2);
            AddSpiritNum(2, 30, 1);
            AddSpiritNum(3, 30, 1);
            AddSpiritNum(4, 30, 1);
            AddSpiritNum(5, 99, 1);
            AddSpiritNum(6, 50, 1);
            AddSpiritNum(7, 30, 1);
            AddSpiritNum(8, 50, 1);
            AddSpiritNum(9, 99, 1);
            AddSpiritNum(10, 50, 1);
            AddSpiritNum(12, 99, 1);
            AddSpiritNum(14, 20, 1);
            AddSpiritNum(18, 30, 1);
            AddSpiritNum(19, 60, 1);
            AddSpiritNum(20, 60, 1);
            AddSpiritNum(21, 30, 1);
            AddSpiritNum(25, 30, 1);
            AddSpiritNum(26, 20, 1);
            AddSpiritNum(27, 20, 1);
            AddSpiritNum(29, 20, 1);
            AddSpiritNum(30, 20, 1);
            AddSpiritNum(36, 20, 1);
            AddSpiritNum(38, 40, 1);
        }

        switch (GameSt.PlayerId) {
        case 0:
            if (GameSt.StartEquip) {
                ItemMng_Add_Direct(40002, 1);
                ItemMng_Add_Direct(40003, 1);
            }

            else {
                ItemMng_Add_Direct(13025, 2);

                ItemMng_Add_Direct(14029, 2);
            }

            ItemMng_Add_Direct(12003, 1);

            ItemMng_Add_Direct(20002, 1);

            ItemMng_Add_Direct(40001, 1);







            SetMyEquipDirect(lpMy, 0, 0, 0);
            SetMyEquipDirect(lpMy, 1, 0, 0);
            break;
        case 1:
            if (GameSt.StartEquip) {
                ItemMng_Add_Direct(40005, 1);
                ItemMng_Add_Direct(40006, 1);
            }

            else {
                AddSpiritNum(5, 6, 1);

                AddSpiritNum(9, 24, 1);

                ItemMng_Add_Direct(13025, 2);

                ItemMng_Add_Direct(14029, 2);
            }

            ItemMng_Add_Direct(20001, 1);

            ItemMng_Add_Direct(40004, 1);







            SetMyEquipDirect(lpMy, 0, 1, 5);
            SetMyEquipDirect(lpMy, 1, 1, 9);
            break;
        case 2:
            if (!GameSt.StartEquip) {

                AddSpiritNum(12, 36, 1);

                AddSpiritNum(18, 9, 1);

                AddSpiritNum(29, 5, 1);

                AddSpiritNum(30, 5, 1);

                AddSpiritNum(38, 18, 1);

                ItemMng_Add_Direct(13025, 7);

                ItemMng_Add_Direct(13026, 3);

                ItemMng_Add_Direct(14029, 3);
            }

            ItemMng_Add_Direct(12031, 1);

            ItemMng_Add_Direct(40007, 1);







            SetMyEquipDirect(lpMy, 0, 1, 12);
            SetMyEquipDirect(lpMy, 1, 1, 29);
            break;
        }

        GameSt.NineHitNum = 0;
    }

    else {
        lpSaveData = GetSaveData();

        for (i = 0; i < 2; i++) {
            SetMyEquipDirect(lpMy, i, lpSaveData->PlayerInfo.EquipType[i],
                             lpSaveData->PlayerInfo.EquipId[i]);
        }

        GameSt.NineHitNum = lpSaveData->PlayerInfo.NineHitNum;
    }
}






unsigned int SetMyEquip(struct _mdlmng *lpMy, int button, int type, int id, int bFreeMdlData)
{
    MY_EQUIP *lpEquip = GetMyEquip(lpMy, button);
    ENEPARAM *lpPrm;
    short EquipNum;
    int ReadFlag = 0;

    if (type == 1) {
        EquipNum = GetSpiritNum(id);
        lpPrm = GetEneParam(id, 0);
        if (!lpPrm) return 0;
        if (!lpPrm->sfxId)
            ReadFlag = 1; }
    else {
        EquipNum = 1;
    }
    if (EquipNum == 0) return 0;

    /* It is on a button already. */
    if (CheckMyEquipSet(lpMy, button, type, id)) return 0;


    FreeMyEquip(button, bFreeMdlData);

    lpEquip->type = type;
    lpEquip->id = id;
    lpEquip->num = EquipNum;
    lpEquip->dataIndex = button;


    if (ReadFlag) {
        ReadMySpirit(lpEquip, button);


    }


    if (GameSt.GameMode == 2) {
        unsigned short btn;


        switch (button) {
        case 0: btn = 1; break; case 1: btn = 0;
            break;
        default: btn = 1;
            break; }
        FECard_CancelVanish(btn);


        if (lpMy->lpCtrlSt) {
            MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
            if (lpCtrl->func.actID == 3) {
                SetMyStay(lpMy, lpCtrl, 0);
            }
        }
    }

    return 1;
}

/* Whether a button has this on it already. Derived name: expanded where it is called. */
static unsigned int CheckMyEquipSet(struct _mdlmng *lpMy, int button, int type, int id)
{
    int i;
    MY_EQUIP *lpEquip;

    if (type == 0) {
        lpEquip = GetMyEquip(lpMy, button);
        if (lpEquip->type == type)
            return 1;
    } else {
        lpEquip = GetMyEquip(lpMy, 0);
        for (i = 0; i < 2; i++, lpEquip++) {
            if (lpEquip->type == type && lpEquip->id == id)
                return 1;
        }
    }
    return 0;
}

/* Puts a thing on a button at the start of a game. Derived name: expanded where it is called. */
static void SetMyEquipDirect(struct _mdlmng *lpMy, int button, int type, int id)
{
    MY_EQUIP *lpEquip = GetMyEquip(lpMy, button);
    short num;

    if (type == 1)
        num = GetSpiritNum(id);
    else
        num = 1;

    if (num == 0)
        return;
    if (CheckMyEquipSet(lpMy, button, type, id))
        return;

    lpEquip->type = type;
    lpEquip->id = id;
    lpEquip->num = num;
    lpEquip->dataIndex = button;
}

/* Frees what a button has called. Derived name: expanded where it is called. */
static void FreeMyEquip(int button, int bFreeMdlData)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_EQUIP *lpEquip = GetMyEquip(lpMy, button);
    struct _mdlmng *lpFriend;
    MDL_DATA *lpFriendData;

    if (lpEquip->id == 7)
        EneClearAllPullIn();
    if (lpEquip->id == 8)
        EneClearAllPauseDamage();

    lpFriend = &MdlMng[button + MDLMNG_EQUIP];
    lpFriendData = &MdlData[button + MDLDATA_EQUIP];
    if (lpFriend->bUse)
        FreeMdlMng(lpFriend);
    if (bFreeMdlData && lpFriendData->lpVmdHead)
        FreeMdlData(lpFriendData, 0);
}

/* Reads the model of the spirit on a button. Derived name: expanded where it is called. */
static void ReadMySpirit(MY_EQUIP *lpEquip, int button)
{
    char fname[32];

    sprintf(fname, "fu/p%03d.bnd", lpEquip->id);
    ReadMdlBndFile(fname, MDLDATA_EQUIP + button, MySpiritBuf[button]);
}

void GetMyEquipInfo(struct _mdlmng *lpMy, int button, int *type, int *id, int *num)
{
    MY_EQUIP *lpEquip = GetMyEquip(lpMy, button);
    *type = lpEquip->type;
    *id = lpEquip->id;
    *num = lpEquip->num;
}
void SetAllMyEquip(void)
{
    int i, type, id;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_EQUIP *lpEquip;
    for (i = 0; i < 2; i++) {
        lpEquip = GetMyEquip(lpMy, i);
        type = lpEquip->type;
        id = lpEquip->id;
        memset(lpEquip, 0, sizeof(MY_EQUIP));
        SetMyEquip(lpMy, i, type, id, 1);
    }
}















































void FreeAllMyEquip(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        FreeMyEquip(i, 1);
    }
}






void ChangeMyEquipSound(void)
{

    FreeAllMyEquipSound();


    ReadAllMyEquipSound();
}






void ReadAllMyEquipSound(void)
{
    int i;

    MY_EQUIP *lpEquip = MyEquip[0];

    for (i = 0; i < 2; i++, lpEquip++) {

        if (lpEquip->type)
            SND_SecLoadSpirit(i, lpEquip->id);
    }
}






void FreeAllMyEquipSound(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        SND_SecRemoveSpirit(i);
    }
}































unsigned int CheckMyEquipLoad(struct _mdlmng *lpMy, int button)
{
    MY_EQUIP *lpEquip = GetMyEquip(lpMy, button);

    return FileCheckAsyncBusy() ? 1 : lpEquip->bRead;

}







void CheckMyEquipUpdate(void)
{
    int i;
    MY_EQUIP *lpEquip = MyEquip[0];

    for (i = 0; i < 2; i++, lpEquip++) {
        if (!lpEquip->bRead)
            continue;

        if (lpEquip->type == 1) {
            if (MdlData[MDLDATA_EQUIP + i].lpVmdHead) { lpEquip->bRead = 0; }
        }



    }
}






void SetHeartRate(struct _mdlmng *lpMy, int add, unsigned char type)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    int HpTmp;
    float Rate; /* derived name */

    if (lpCtrl->bHeartStop)
        return;
    switch (type) {
    case 0:
        Rate = (rand() % 10 < 5) ? (rand() % 30) / 100.0f : -((rand() % 30) / 100.0f);
        HpTmp = lpMy->Hp - (int)(add * (1.0f + Rate));

        if (lpMy->Hp > 30 && HpTmp <= 30) lpMy->Hp = 30;
        else lpMy->Hp = HpTmp;


        if (GameSt.PenanceMode == 1) {
            if (++GameSt.NineHitNum == 9)
                lpMy->Hp = 0; }
        else if (GameSt.PenanceMode == 2)
            lpMy->Hp = 0;
        break;
    case 1:
        if (lpCtrl->HeartBeat < 29) {
            if (lpMy->timer % 60 == 0) lpCtrl->HeartBeat += add;
        }
        if (!lpCtrl->bControlOff && lpCtrl->HeartBeat >= 30)
            if (lpMy->timer % 15 == 0)
                lpCtrl->HeartBeat -= add;
        break;
    case 2:
        if (!lpCtrl->bControlOff)
            if (lpMy->timer % 15 == 0) lpCtrl->HeartBeat -= add;
        break;
    case 7:

        if (lpMy->timer % 5 == 0) {
            lpMy->Hp += add;
            lpCtrl->HeartBeat -= add;
        }
        break;












    case 6:
        lpCtrl->HeartBeat += add;
        break;






    case 9:
        lpMy->Hp += add;
        lpCtrl->bFantomDizzy = 0;
        break;
    }


    if (lpMy->Hp < 0) lpMy->Hp = 0;
    else if (lpMy->Hp > lpCtrl->HpRecMax) lpMy->Hp = lpCtrl->HpRecMax;


    if (lpCtrl->HeartBeat < 0) lpCtrl->HeartBeat = 0;


    if (lpCtrl->HeartBeat <= 20) lpCtrl->bDashDisable = 0;


    if (lpCtrl->bFantomDizzy && lpCtrl->HeartBeat < 30) lpCtrl->bFantomDizzy = 0;


    SetDizzy(CheckMyDizzyState(lpMy, lpCtrl));
}

/* The heart is heard when it beats fast or an enemy is near.
   Derived name: expanded where it is called. */
static void UpdateMyHeartBeat(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    if (lpCtrl->HeartBeat > 20 || ScriptHeart || CheckMyNearEnemy(lpMy) ||
        CheckHeartBeatEvent(lpMy)) {
        if (lpCtrl->HeartBeatTimer == 0) {
            SND_Play2D(3001, 100, 0);
            SetPadVibHeart();
            lpCtrl->HeartBeatTimerEnd = 60;
        }
        if (++lpCtrl->HeartBeatTimer >= lpCtrl->HeartBeatTimerEnd)
            lpCtrl->HeartBeatTimer = 0;
    }
}

/* Derived name: expanded where it is called. */
static int CheckMyNearEnemy(struct _mdlmng *lpMy)
{
    struct _mdlmng *lpEne;

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[211]; lpEne++) {
        if (lpEne->bUse && lpEne->Hp > 0 && Math_GetDist(lpMy->Pos, lpEne->Pos) <= 5.0f)
            return 1;
    }
    return 0;
}










void StopHeartBeatSnd(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    if (lpCtrl->sndHeartHdl != -1) {
        SND_Stop(lpCtrl->sndHeartHdl);
        lpCtrl->sndHeartHdl = -1; }
}






void SetScriptHeartBeat(unsigned char bHeartBeat)
{
    ScriptHeart = bHeartBeat;
}






int CheckMyTired(struct _mdlmng *lpMy)
{
    return lpMy->Hp < 70;

}






int CheckMyControlOff(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    if (lpCtrl->bClinged) return 0;

    switch (lpCtrl->func.actID) {
    case 4:
    case 5:
        return 0;
    }

    return 1;
}






void SetMyControlOff(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    ENEPARAM *lpMyPrm = lpMy->lpMdlData->lpPrm;

    lpCtrl->bControlOff = 1;
    if (CheckMyTired(lpMy)) SetMyStay(lpMy, lpCtrl, 1);
    else SetMyStay(lpMy, lpCtrl, 0);

    lpMy->HitHigh = lpMyPrm->hitH / 100.0f * lpMy->Scl[1];
}









void SetMyControlOn(void)
{
    MY_CTRL_ST->bControlOff = 0;
}

/* Derived name: expanded where it is called, so the image keeps no name for it. */
static int CheckMyControl(void)
{
    return MY_CTRL_ST->bControlOff;
}















int CheckMyEventStart(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    if (CheckMyControl()) return 0;

    switch (lpCtrl->func.actID) {
    case 0:
    case 1:
    case 9:
        break;
    default:
        return 0;
    }

    return !lpCtrl->bClinged;


}






void SetMyLumpOn(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;


    switch (GameSt.PlayerId) {
    case 0:
        lpCtrl->sfxPLightHdl = SFX_Create_OnAng(40, lpMy->Pos, V0);
        break;
    case 1:
        lpCtrl->sfxPLightHdl = SFX_Create_OnAng(40, lpMy->Pos, V0);
        break;
    case 2:
        lpCtrl->sfxPLightHdl = SFX_Create_OnAng(39, lpMy->Pos, V0);
        break;
    }
    UpdateMyLump();

    switch (GameSt.PlayerId) {
    case 0:

        lpCtrl->sfxLumpHdl = SFX_Create_OnAng(251, lpMy->Pos, VX);

        SFX_SetPos(lpCtrl->sfxLumpHdl, (sceVu0FVECTOR){0.0f, 0.07f, 0.0f, 1.0f});
        SFX_AttachMdlMng(lpCtrl->sfxLumpHdl, lpMy, 17);
        break;
    case 1:
        lpCtrl->sfxLumpHdl = SFX_Create_OnAng(301, lpMy->Pos, VX);

        SFX_SetPos(lpCtrl->sfxLumpHdl, (sceVu0FVECTOR){0.0f, 0.13f, 0.0f, 1.0f});
        SFX_AttachMdlMng(lpCtrl->sfxLumpHdl, lpMy, 47);









        break;
    }
}






void SetMyLumpOff(void)
{

    MY_CTRL *lpCtrl = MY_CTRL_ST;


    SFX_Delete(lpCtrl->sfxPLightHdl, 1);
    lpCtrl->sfxPLightHdl = -1;


    SFX_Delete(lpCtrl->sfxLumpHdl, 1);
    lpCtrl->sfxLumpHdl = -1;
}






void UpdateMyLump(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    sceVu0FVECTOR Pos = {0.0f, 0.09f, 0.0f, 1.0f};

    sceVu0ApplyMatrix(Pos, lpMy->lpObjMat[17], Pos);

    Pos[0] = lpMy->Pos[0] - 0.2f * sinf(lpMy->Ang[1]);
    Pos[2] = lpMy->Pos[2] - 0.2f * cosf(lpMy->Ang[1]);
    Pos[1] = lpMy->Pos[1] - 1.0f;


    SFX_SetPos(lpCtrl->sfxPLightHdl, Pos);
}






void InitMyWeapon(void)
{
    struct _mdlmng *lpWep = &MdlMng[MDLMNG_WEP];
    MDL_DATA *lpWepData = &MdlData[MDLDATA_WEP];
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    VMDHEAD *lpVmdHead = lpMy->lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj = lpVmdHead->lpObject;
    int i;
    SAVE_DATA *lpSaveData;

    for (i = 0; i < lpVmdHead->ObjectNum; i++) {
        if (lpVmdObj->ObjectId == lpCtrl->WristObjId)
            break;
        lpVmdObj++; }

    for (i = 0; i < 3; i++, lpWep++, lpWepData++) {
        SetMdlMng(lpWep, lpWepData);
        if (lpWep->bUse) {

            memcpy(lpWep->Pos, lpVmdObj->Position, sizeof(float[3]));
            memcpy(lpWep->Ang, lpVmdObj->Angle, sizeof(float[3]));

            lpWep->bErase = 1; }
    }


    lpCtrl->bDrawWrist = 1;

    if (GameSt.LoadStart) {

        lpSaveData = GetSaveData();

        lpCtrl->WepId = lpSaveData->PlayerInfo.WepId;
    }
    else {
        lpCtrl->WepId = 0;
    }
}

void SetMyWeaponId(struct _mdlmng *lpMy, unsigned char WepId)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    struct _mdlmng *lpWep;
    unsigned char NowWepErase;






    if (WepId < 3) {


        lpWep = &MdlMng[lpCtrl->WepId + MDLMNG_WEP];
        NowWepErase = lpWep->bErase;
        lpWep->bErase = 1;


        lpCtrl->WepId = WepId;
        lpWep = &MdlMng[lpCtrl->WepId + MDLMNG_WEP];
        lpWep->bErase = NowWepErase;
    } }








int CheckMyWeapon(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    if (GameSt.PlayerId == 2) return -1;

    if (lpCtrl->bDrawWrist)
        return 0;


    return 1;
}







unsigned char GetMyWeaponId(struct _mdlmng *lpMy)
{
    return ((MY_CTRL *)lpMy->lpCtrlSt)->WepId;
}





/* The weapon is in the hand while the thing on the button is a spirit. */
void ChangeMyWeapon(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _mdlmng *lpWep = &MdlMng[lpCtrl->WepId + MDLMNG_WEP];
    MY_EQUIP *lpEquip = GetMyEquip(lpMy, lpCtrl->btnId);

    if (CheckMyDizzyState(lpMy, lpCtrl)) {
        lpCtrl->bDrawWrist = 0;
        lpWep->bErase = 0;
        return;
    }

    switch (lpEquip->type) {
    case 0:
        lpCtrl->bDrawWrist = 0;
        lpWep->bErase = 0;
        break;
    case 1:
        lpCtrl->bDrawWrist = 1;
        lpWep->bErase = 1;
        break;
    }
}






static void UpdateMyWep(void)
{

    MY_CTRL *lpCtrl = MY_CTRL_ST;
    struct _mdlmng *lpWep = &MdlMng[lpCtrl->WepId + MDLMNG_WEP];
    struct _animCtrl *lpAnimCtrl = lpWep->lpAnimCtrl;

    switch (GameSt.PlayerId) {
    case 1:
        if (lpWep->IndexAnim == 1 && CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpWep, 2, 0.0f);
        }
        else if (lpWep->IndexAnim == 2 && lpCtrl->func.actID != 3) {
            ChangeAnimParam(lpWep, 3, 0.0f);
        }
        else if (lpWep->IndexAnim == 3 && CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpWep, 0, 0.0f);
        }
        break;
    }

    MasterMove(lpWep);
}

/* Whether a part of the character is drawn: the empty hand is not while it holds a weapon. */
int CheckDrawMyWrist(struct _mdlmng *lpMy, int ObjectId)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;





    if (GameSt.GameMode == 4) return 1;

    if (!lpCtrl) return 1;
    if (lpMy->lpMdlData->MdlType) return 1;
    if (lpCtrl->bDrawWrist) return 1;

    switch (GameSt.PlayerId) {
    case 0:
        if (ObjectId == 26 || (ObjectId >= 30 && ObjectId <= 33)) return 0;
        break;
    case 1:
        if (ObjectId >= 16 && ObjectId <= 20) return 0;
        break;
    }
    return 1;
}






void StabilizeMyCloth(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];



    SetMyStay(lpMy, lpMy->lpCtrlSt, 0);
    SetHokanFrame(lpMy, 0.0f);
    lpMy->GravOff = 0;
    lpMy->MapHitOff = 0;

    lpMy->Pos[1] += 0.05f;
    MasterMove(lpMy);
    lpMy->HitFlag = CheckHitMap(lpMy);
    CsMngRtaSetMat((unsigned int)lpMy, g_UnitMat, 1);
    PlayMi3(lpMy);


    CsMngStabilize((unsigned int)lpMy, 30);
}
































/* Turns the head, and the neck half as far, toward a place. */
static void UpdateMyHead(struct _mdlmng *lpMy, int HeadId, float *TargetPos, int UpdateFlag)
{
    VMDHEAD *lpVmdHead = lpMy->lpMdlData->lpVmdHead;

    struct _animCtrl *lpAnimCtrlHead = (struct _animCtrl *)lpMy->lpAnimCtrl + HeadId;
    VMDOBJ *lpVmdObjHead = &lpVmdHead->lpObject[HeadId];
    int NeckId = lpVmdObjHead->ParentObjectId;
    VMDOBJ *lpVmdObjNeck = &lpVmdHead->lpObject[NeckId];
    struct _animCtrl *lpAnimCtrlNeck = (struct _animCtrl *)lpMy->lpAnimCtrl + NeckId;

    sceVu0FVECTOR NeckAng, HeadAng;
    sceVu0FMATRIX InvMat;
    sceVu0FVECTOR LocalTargetPos;

    static sceVu0FVECTOR LastHeadAng;
    static sceVu0FVECTOR LastNeckAng;
    static int Flag;



    if (!UpdateFlag && !Flag) {
        lpAnimCtrlHead->Flag &= 0xFB;

        lpAnimCtrlNeck->Flag &= 0xFB;

        return;
    }


    sceVu0InversMatrix(InvMat, lpMy->lpObjMat[lpVmdObjNeck->ParentObjectId]);


    /* The target as the neck's parent sees it. */
    sceVu0ApplyMatrix(LocalTargetPos, InvMat, TargetPos);
    sceVu0ScaleVectorXYZ(LocalTargetPos, LocalTargetPos, lpVmdHead->GeomScale);

    sceVu0SubVector(LocalTargetPos, lpMy->lpObjMat[NeckId][3], LocalTargetPos);



    Math_VectorToAngleXY(HeadAng, LocalTargetPos);

    if (HeadAng[0] < DEG2RAD(-60) || HeadAng[0] > DEG2RAD(60) || HeadAng[1] < DEG2RAD(-90) ||
        HeadAng[1] > DEG2RAD(90)) {
        UpdateFlag = 0;
        if (!Flag) {
            lpAnimCtrlHead->Flag &= 0xFB;

            lpAnimCtrlNeck->Flag &= 0xFB;

            return;
        }
    }
    if (HeadAng[0] < DEG2RAD(-30)) HeadAng[0] = DEG2RAD(-30);
    if (HeadAng[0] > DEG2RAD(30)) HeadAng[0] = DEG2RAD(30);
    if (HeadAng[1] < DEG2RAD(-60)) HeadAng[1] = DEG2RAD(-60);
    if (HeadAng[1] > DEG2RAD(60)) HeadAng[1] = DEG2RAD(60);


    sceVu0ScaleVectorXYZ(HeadAng, HeadAng, 0.5f);
    sceVu0CopyVector(NeckAng, HeadAng);


    if (UpdateFlag) {
        if (Flag) {
            AnimLinear(HeadAng, LastHeadAng, HeadAng, 0.1f);

            AnimLinear(NeckAng, LastNeckAng, HeadAng, 0.1f);

        }
        else {
            AnimLinear(HeadAng, lpAnimCtrlHead->Ang, HeadAng, 0.1f);

            AnimLinear(NeckAng, lpAnimCtrlNeck->Ang, NeckAng, 0.1f);

            Flag = 1;
        }
    }
    else {
        AnimLinear(HeadAng, LastHeadAng, lpAnimCtrlHead->Ang, 0.1f);


        AnimLinear(NeckAng, LastNeckAng, lpAnimCtrlNeck->Ang, 0.1f);
        if (ABS(HeadAng[0] - lpAnimCtrlHead->Ang[0]) < DEG2RAD(3) &&
            ABS(HeadAng[1] - lpAnimCtrlHead->Ang[1]) < DEG2RAD(3) &&
            ABS(HeadAng[2] - lpAnimCtrlHead->Ang[2]) < DEG2RAD(3) &&
            ABS(NeckAng[0] - lpAnimCtrlNeck->Ang[0]) < DEG2RAD(3) &&
            ABS(NeckAng[1] - lpAnimCtrlNeck->Ang[1]) < DEG2RAD(3) &&
            ABS(NeckAng[2] - lpAnimCtrlNeck->Ang[2]) < DEG2RAD(3)) {
            Flag = 0;
        }





    }
    sceVu0CopyVector(LastHeadAng, HeadAng);

    sceVu0CopyVector(LastNeckAng, NeckAng);


    lpAnimCtrlHead->Flag |= 4;
    MAKE_MATRIX(lpAnimCtrlHead->LocalMat, lpAnimCtrlHead->Pos, HeadAng, lpAnimCtrlHead->Scl);

    lpAnimCtrlNeck->Flag |= 4;
    MAKE_MATRIX(lpAnimCtrlNeck->LocalMat, lpAnimCtrlNeck->Pos, NeckAng, lpAnimCtrlNeck->Scl);

}








unsigned int CheckMyHeadUpdate(struct _mdlmng *lpMy)
{
    switch (((MY_CTRL *)lpMy->lpCtrlSt)->func.actID) {
    case 6:
    case 7:
        return 0;
    }
    return 1;
}






void SetMyDizzy(int Mode)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    lpCtrl->bHeartStop = !Mode;
    if (Mode) SetDizzy(CheckMyDizzyState(lpMy, lpCtrl));
    else SetDizzy(0);
}






unsigned int CheckMyDash(struct _mdlmng *lpMy)
{
    if (lpMy->IndexAnim == 10 || lpMy->IndexAnim == 11) return 1;
    return 0;
}
























/* The player controls the centipede. */
void SetMyMukadeMode(int CtrlId)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    MAP_PARTS_INFO *lpParts = GetMapPartsInfoByCtrlId(2, CtrlId);
    sceVu0FVECTOR CamPos, CamAng;
    struct _mdlmng *lpEne;

    if (GameSt.PlayerId == 1) {

        if (lpParts) {












            VECTOR_SET(CamPos, 4.6f, -1.5f, -151.6f, 1.0f);
            VECTOR_SET(CamAng, DEG2RAD(-21), DEG2RAD(-9), 0.0f, 0.0f);



            SetCamCtrlMode(1);
            SetCameraPos(CamPos);
            SetCameraAng(CamAng);


            SetMyPadMode(1);
            ChangeAnimParam(lpMy, 130, 0.0f);
            SetHokanFrame(lpMy, 0.0f);
            lpMy->Ang[1] = lpParts->Ang[1];
            lpMy->Pos[0] = lpParts->Pos[0] - 1.5f * sinf(NORMALIZE_ANGLE(lpParts->Ang[1] + PI));
            lpMy->Pos[2] = lpParts->Pos[2] - 1.5f * cosf(NORMALIZE_ANGLE(lpParts->Ang[1] + PI));
            lpMy->Pos[1] = lpParts->Pos[1];


            for (lpEne = &MdlMng[161]; lpEne != &MdlMng[211]; lpEne++) {
                if (lpEne->bUse)
                    if (CtrlId != GetMdlCtrlId(lpEne))
                        FreeMdlMng(lpEne);
            }

            EneEraseAllFriend();


            FECard_Enable_Draw(0);
        }
    }








}






void SetMyNormalMode(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;











    SetCamCtrlMode(0);


    SetMyPadMode(0);
    SetMyStay(lpMy, lpCtrl, 0);


    FECard_Enable_Draw(1);
}






void SetMyTotterMode(int PathIndex)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    PATH_MNG *lpPathMng = GetMovePath(3, PathIndex);

    if (lpPathMng) {


        SetMyPadMode(2);
        lpCtrl->func.actID = 11;

        ChangeAnimParam(lpMy, 12, 0.0f);

        lpMy->lpPathMng = lpPathMng;
        lpPathMng->EndAnimId = 1;
    } }






int CheckMyMenuOpenDisable(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    if (lpMy->Hp <= 0) return 1;
    if (CheckMyControl()) return 1;
    switch (lpCtrl->func.actID) {
    case 6:
    case 10:
        return 1;
    }

    return 0;
}









int CheckMyPauseDisable(void)
{
    switch (MY_CTRL_ST->func.actID) {
    case 6:
        return 1;
    }
    return 0;
}

/* Where the character stands against a wall. Derived name: expanded where it is called. */
static void UpdateMyWallHit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    sceVu0FVECTOR Vec, Start, End;
    HIT_RESULT Result;

    sceVu0CopyVector(Start, lpMy->PosB);
    Start[1] -= 0.1f;
    sceVu0CopyVector(End, lpMy->Pos);
    End[1] -= 0.1f;
    sceVu0SubVector(Vec, End, Start);

    CheckHitMapLineGetNormal(&Start, &Vec, &Result);
    lpCtrl->WallHit = Result.Hit;
}













unsigned int CheckMyDizzyState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    if (lpMy->Hp <= 30 || lpCtrl->bFantomDizzy) return 1;
    return 0;
}

/* Derived name: expanded where it is called, so the image keeps no name for it. */
static void UpdateMyTimer(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    int i;

    lpMy->timer++;
    if (lpMy->DmgCnt)
        lpMy->DmgCnt--;
    if (lpMy->NoSearched > 0)
        lpMy->NoSearched--;
    if (lpCtrl->ClingedDisable)
        lpCtrl->ClingedDisable--;
    for (i = 0; i < 2; i++) {
        if (lpCtrl->UseWait[i])
            lpCtrl->UseWait[i]--;
    }
}







void SetMyCrouchDisable(unsigned char bDisable)
{
    MY_CTRL_ST->bCrouchDisable = bDisable;
}









void SetMyActFreeFlag(unsigned char bFree)
{
    MY_CTRL_ST->func.actFree = bFree;
}






int CheckMyBlastAnimEnable(void)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    if (lpMy->Hp <= 0) return 0;
    switch (lpCtrl->func.actID) {
    case 5:
    case 6:
    case 9:
    case 10:
    case 12:
        return 0;
    }


    return lpMy->IndexAnim != 89;


}
