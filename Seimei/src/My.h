/*
 * My.h (header name derived: the image names only My.c)
 *
 * The player character: control record, equipment, and what the scripts do to it.
 */
#pragma once

#include "Model.h"
#include "Pad.h"

/* The actions, by the number in MY_FUNC's actID. */
enum {
    MYACT_STAY,
    MYACT_WALK,
    MYACT_BACK,
    MYACT_ATTACK,
    MYACT_DAMAGE,
    MYACT_DEAD,
    MYACT_DOOR,
    MYACT_CONCENTRATE,
    MYACT_BLAST,
    MYACT_CROUCH,
    MYACT_JUMP,
    MYACT_TOTTER,
    MYACT_FALL,
    MYACT_PULLIN,
}; /* derived names */

typedef struct {
    void (*ThkFunc[32])();
    void (*ActFunc[32])();
    unsigned char actID;
    unsigned char actIDB;
    unsigned char actFree;
    unsigned char unused0[1];
    unsigned int unused1[3];
} MY_FUNC; /* derived name */

typedef struct {
    PADDATA *lpPad;
    char L3H;
    char L3V;
    char R3H;
    char R3V;
    char preL3H;
    char preL3V;
    char preR3H;
    char preR3V;
    unsigned short LStruggle;
    unsigned short RStruggle;
    unsigned short LStruggleB;
    unsigned short RStruggleB;
    unsigned int unused1[3];
} MY_KEY; /* derived name */

typedef struct {
    MY_FUNC func;
    MY_KEY key;
    sceVu0FVECTOR SummonPos;
    sceVu0FVECTOR LastPreAnimPos;
    float moveRange[6];
    float moveAngle[6];
    float backAngle;
    float totterAngle;
    unsigned char bDash;
    unsigned char bControlOff;
    unsigned char bClinged;
    unsigned char bDrawWrist;
    unsigned char ConcentLoop;
    unsigned char bDead;
    unsigned char bDoubleAttack;
    unsigned char bHeartStop;
    unsigned char bCrouch;
    unsigned char WristObjId;
    unsigned char bBackDisable;
    unsigned char unused1[1];
    int sndHeartHdl;
    int sfxLumpHdl;
    int HpRecMax;
    int HeartBeat;
    int HeartBeatTimer;
    int HeartBeatTimerEnd;
    unsigned char bFantomDizzy;
    unsigned char WepId;
    unsigned char btnId;
    unsigned char BreakFollow;
    unsigned char bDashDisable;
    unsigned char DoorType;
    unsigned char StairsState;
    unsigned char bCrouchDisable;
    struct _mdlmng *lpP030;
    unsigned int WallHit;
    int sfxPLightHdl;
    int sndConcentrateHdl;
    int UseWait[2];
    unsigned short ClingedDisable;
    unsigned short stepTimer;
} MY_CTRL; /* derived name */

typedef struct {
    unsigned char type;
    unsigned char bRead;
    short num;
    int id;
    int dataIndex;
} MY_EQUIP; /* derived name */

void ReadMyMdl(void);
void MyAppear(int MyNo, struct _mdlmng *lpMy, float *Pos, float AngY);
void MyReset(struct _mdlmng *lpMy);
void MyFree(void);
void MyPlay(struct _mdlmng *lpMy);
void ClearMyStruggleStick(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
void CheckMyStruggleStick(struct _mdlmng *lpMy, MY_CTRL *lpCtrl); /* lpMy is unused */
MY_EQUIP *GetMyEquip(struct _mdlmng *lpMy, int button);
void InitMyEquip(void);
unsigned int SetMyEquip(struct _mdlmng *lpMy, int button, int type, int id, int bFreeMdlData);
void GetMyEquipInfo(struct _mdlmng *lpMy, int button, int *type, int *id, int *num);
void SetAllMyEquip(void);
void FreeAllMyEquip(void);
void ChangeMyEquipSound(void);
void ReadAllMyEquipSound(void);
void FreeAllMyEquipSound(void);
unsigned int CheckMyEquipLoad(struct _mdlmng *lpMy, int button);
void CheckMyEquipUpdate(void);
void SetHeartRate(struct _mdlmng *lpMy, int add, unsigned char type);
void StopHeartBeatSnd(struct _mdlmng *lpMy);
void SetScriptHeartBeat(unsigned char bHeartBeat);
int CheckMyTired(struct _mdlmng *lpMy);
int CheckMyControlOff(struct _mdlmng *lpMy);
void SetMyControlOff(void);
void SetMyControlOn(void);
int CheckMyEventStart(struct _mdlmng *lpMy);
void SetMyLumpOn(void);
void SetMyLumpOff(void);
void UpdateMyLump(void);
void InitMyWeapon(void);
void SetMyWeaponId(struct _mdlmng *lpMy, unsigned char WepId);
int CheckMyWeapon(struct _mdlmng *lpMy, MY_CTRL *lpCtrl); /* lpMy is unused */
unsigned char GetMyWeaponId(struct _mdlmng *lpMy);
void ChangeMyWeapon(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
int CheckDrawMyWrist(struct _mdlmng *lpMy, int ObjectId);
void StabilizeMyCloth(void);
unsigned int CheckMyHeadUpdate(struct _mdlmng *lpMy);
void SetMyDizzy(int Mode);
unsigned int CheckMyDash(struct _mdlmng *lpMy);
void SetMyMukadeMode(int CtrlId);
void SetMyNormalMode(void);
void SetMyTotterMode(int PathIndex);
int CheckMyMenuOpenDisable(void);
int CheckMyPauseDisable(void);
unsigned int CheckMyDizzyState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
void SetMyCrouchDisable(unsigned char bDisable);
void SetMyActFreeFlag(unsigned char bFree);
int CheckMyBlastAnimEnable(void);
