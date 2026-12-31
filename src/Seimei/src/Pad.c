#include "Pad.h"
#include "Fade.h"
#include "File.h"
#include "Main.h"
#include "My.h"
#include "Riddle.h"
#include "menu/MenuTD.h"
#include "sce/libpad.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* Defined in other sources. */
int fspad_PadInit(int mode);
int fspad_PadPortOpen(int port, int slot);
void fspad_PadUpdate(void);
PADDATA *fspad_PadRead(int port, int slot);
int fspad_PadModeAnalog(int port, int slot, int lock);
int fspad_PadSetAnalogEdgeMode(int port, int slot, unsigned char mode);
void fspad_PadSetRepeat(int port, int slot, unsigned short key, unsigned short delay,
                        unsigned short interval);
void fspad_PadSetVibraSepMode(int port, int slot, unsigned short vibrasep_mode);
void fspad_PadSetVibra(int port, int slot, unsigned char pow);
void fspad_PadSetSmallVibra(int port, int slot, unsigned short on);
int KnMenu_CheckSaveLoadSoftResetOff(void);

typedef struct {
    float NowLPower;
    float AddLPower;
    float SmallFrame;
    float LargeFrame;
    int NowSPower;
    int AddType;
    int unused[2];
} PADVIB; /* derived name */

typedef struct {
    unsigned char bUse;
    unsigned char Type;
    unsigned char unused[6];
    unsigned int Frame;
    int Port;
    PADVIB PadVib;
} PADVIBPLAN; /* derived name */

PADDATA *lpPadData[2];
static int PadState[2];
static int PadReqState[2];

static PADVIB PadVib[2];
static PADVIBPLAN PadVibPlan[8];

static void UpdatePadVib(int port);
static void UpdatePadVibPlan(void);
static int CheckPauseEnable(void);
static PADVIBPLAN *GetFreePadVibPlan(void); /* derived name */
static void ClearPadVibPlan(int no);        /* derived name */

/* The two below are derived: the line table gives their expansions one source line each. */
static void ClearPadLargeVib(int port) /* derived name */
{
    PADVIB *lpPadVib = &PadVib[port];

    fspad_PadSetVibra(port, 0, 0);
    lpPadVib->NowLPower = 0.0f;
    lpPadVib->AddLPower = 0.0f;
    lpPadVib->LargeFrame = 0.0f;
}

static void ClearPadSmallVib(int port) /* derived name */
{
    PADVIB *lpPadVib = &PadVib[port];

    fspad_PadSetSmallVibra(port, 0, 0);
    lpPadVib->SmallFrame = 0.0f;
}

void InitPad(void)
{
    int i;
    PADVIB *lpPadVib = PadVib;

    fspad_PadInit(0);

    for (i = 0; i < 2; i++, lpPadVib++) {
        fspad_PadPortOpen(i, 0);
        fspad_PadSetAnalogEdgeMode(i, 0, 1);
        fspad_PadSetVibraSepMode(i, 0, 1);

        fspad_PadSetVibra(i, 0, 0);
        fspad_PadSetSmallVibra(i, 0, 0);
        memset(lpPadVib, 0, sizeof(PADVIB));
        memset(PadVibPlan, 0, sizeof(PadVibPlan));

        lpPadData[i] = fspad_PadRead(i, 0);

        lpPadData[i]->l3h = 127;
        lpPadData[i]->l3v = 127;
        lpPadData[i]->r3h = 127;
        lpPadData[i]->r3v = 127;
    }

    SetPadDefaultRepeat();
}

void SetPadDefaultRepeat(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        fspad_PadSetRepeat(i, 0, 0xF000, 45, 10);
        fspad_PadSetRepeat(i, 0, 0xF0, 45, 10);
        fspad_PadSetRepeat(i, 0, 0xF00, 45, 10);
    }
}

void SetPadVibFlag(unsigned char bFlag)
{
    GameSt.PadVib = bFlag;
    if (!bFlag) {
        PadVibAllClear();
    }
}

void PadVibAllClear(void)
{
    ClearPadLargeVib(GameSt.padport);
    ClearPadSmallVib(GameSt.padport);

    memset(PadVibPlan, 0, sizeof(PadVibPlan));
}

void PadSetVib(int port, float frame, float power, unsigned char addtype, unsigned char vibtype,
               int TimeLag)
{
    PADVIBPLAN *lpPadVibPlan;
    PADVIB *lpPadVib;
    unsigned int PlayFrame;
    int Spower;

    if (!GameSt.PadVib) {
        return;
    }
    lpPadVibPlan = GetFreePadVibPlan();
    if (lpPadVibPlan == NULL) {
        return;
    }
    PlayFrame = GameSt.SystemCounter + 1 + TimeLag;

    lpPadVibPlan->bUse = 1;
    lpPadVibPlan->Frame = PlayFrame;
    lpPadVibPlan->Port = port;
    lpPadVibPlan->Type = vibtype;

    lpPadVib = &lpPadVibPlan->PadVib;
    if (vibtype == 0) {
        lpPadVib->AddType = addtype;

        if (addtype == 0) {
            lpPadVib->NowLPower = 63.0f + power;
            if (lpPadVib->NowLPower > 255.0f) {
                lpPadVib->NowLPower = 255.0f;
            }
            lpPadVib->AddLPower = 0.0f;
            lpPadVib->LargeFrame = frame;
        } else {
            lpPadVib->AddLPower = power;
            lpPadVib->LargeFrame = frame;
        }
    } else {
        Spower = power;
        if (Spower > 1) {
            Spower = 1;
        }
        lpPadVib->NowSPower = Spower;
        lpPadVib->SmallFrame = frame;
    }
}

static PADVIBPLAN *GetFreePadVibPlan(void) /* derived name */
{
    int i;
    PADVIBPLAN *lpPadVibPlan = PadVibPlan;

    for (i = 0; i < 8; i++, lpPadVibPlan++) {
        if (!lpPadVibPlan->bUse) {
            ClearPadVibPlan(i);
            return lpPadVibPlan;
        }
    }
    return NULL;
}

static void UpdatePadVib(int port)
{
    PADVIB *lpPadVib = &PadVib[port];

    if (lpPadVib->LargeFrame > 0.0f) {
        lpPadVib->LargeFrame -= 1.0f;
        if (lpPadVib->AddType == 1) {
            lpPadVib->NowLPower += lpPadVib->AddLPower;
            if (lpPadVib->NowLPower > 255.0f) {
                lpPadVib->NowLPower = 255.0f;
            } else if (lpPadVib->NowLPower < 0.0f) {
                lpPadVib->NowLPower = 0.0f;
            }
            fspad_PadSetVibra(port, 0, lpPadVib->NowLPower);
        }
    } else {
        ClearPadLargeVib(port);
    }

    if (lpPadVib->SmallFrame > 0.0f) {
        lpPadVib->SmallFrame -= 1.0f;
    } else {
        ClearPadSmallVib(port);
    }
}

static void UpdatePadVibPlan(void)
{
    int i;
    PADVIBPLAN *lpPadVibPlan = PadVibPlan;
    PADVIB *lpPadVib;

    for (i = 0; i < 8; i++, lpPadVibPlan++) {
        if (lpPadVibPlan->bUse) {
            if (lpPadVibPlan->Frame == GameSt.SystemCounter) {
                lpPadVib = &PadVib[lpPadVibPlan->Port];

                if (lpPadVibPlan->Type == 0) {
                    lpPadVib->AddType = lpPadVibPlan->PadVib.AddType;
                    lpPadVib->LargeFrame = lpPadVibPlan->PadVib.LargeFrame;
                    if (lpPadVib->AddType == 0) {
                        lpPadVib->NowLPower = lpPadVibPlan->PadVib.NowLPower;
                        lpPadVib->AddLPower = 0.0f;
                    } else {
                        lpPadVib->AddLPower =
                            (lpPadVibPlan->PadVib.AddLPower - lpPadVib->NowLPower) /
                            lpPadVib->LargeFrame;
                    }
                    fspad_PadSetVibra(lpPadVibPlan->Port, 0, lpPadVib->NowLPower);
                } else {
                    lpPadVib->NowSPower = lpPadVibPlan->PadVib.NowSPower;
                    lpPadVib->SmallFrame = lpPadVibPlan->PadVib.SmallFrame;
                    fspad_PadSetSmallVibra(lpPadVibPlan->Port, 0,
                                           (unsigned char)lpPadVib->NowSPower);
                }
                ClearPadVibPlan(i);
            }
        }
    }
}

static void ClearPadVibPlan(int no) /* derived name */
{
    if (no < 8) {
        memset(&PadVibPlan[no], 0, sizeof(PADVIBPLAN));
    }
}

void PadUpdate(void)
{
    int i;

    fspad_PadUpdate();

    UpdatePadVibPlan();

    for (i = 0; i < 2; i++) {
        PadState[i] = scePadGetState(i, 0);
        PadReqState[i] = scePadGetReqState(i, 0);

        fspad_PadModeAnalog(i, 0, 3);

        if (CheckPadEnable(i)) {
            lpPadData[i] = fspad_PadRead(i, 0);
        } else {
            memset(lpPadData[i], 0, sizeof(PADDATA));
            lpPadData[i]->r3h = 128;
            lpPadData[i]->r3v = 128;
            lpPadData[i]->l3h = 128;
            lpPadData[i]->l3v = 128;
        }

        UpdatePadVib(i);
    }
}

/* Derived: the line table gives its expansion one source line. */
static void PadPause(void) /* derived name */
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short stick;

    GetAnalogPad(lpPad, &stick);
    if (CheckPauseEnable() && lpPad->edge.bit.start) {
        GameSt.Pause = !GameSt.Pause;
    }
}

void PadControl(void)
{
    PadUpdate();
    PadPause();
}

void GetAnalogPad(PADDATA *lpPadData, unsigned short *stick)
{
    *stick = 0;

    if (lpPadData->l3h < 15) {
        *stick |= 0x80;
    }
    if (lpPadData->l3h > 240) {
        *stick |= 0x20;
    }
    if (lpPadData->l3v < 15) {
        *stick |= 0x10;
    }
    if (lpPadData->l3v > 240) {
        *stick |= 0x40;
    }
    if (lpPadData->r3h < 15) {
        *stick |= 0x8000;
    }
    if (lpPadData->r3h > 240) {
        *stick |= 0x4000;
    }
    if (lpPadData->r3v < 15) {
        *stick |= 0x1000;
    }
    if (lpPadData->r3v > 240) {
        *stick |= 0x2000;
    }
}

static int CheckPauseEnable(void)
{
    if (GameSt.GameMode) {
        return 0;
    }
    if (CheckNowFade(3)) {
        return 0;
    }
    if (CheckNowFade(6)) {
        return 0;
    }
    if (CheckNowFade(8)) {
        return 0;
    }
    if (CheckNowFade(9)) {
        return 0;
    }
    if (CheckNowFade(10)) {
        return 0;
    }
    if (GetDramaReadFlag()) {
        return 0;
    }
    if (CheckRiddleMode()) {
        return 0;
    }
    if (GameSt.Pause == 2) {
        return 0;
    }
    if (CheckMyPauseDisable()) {
        return 0;
    }
    return 1;
}

int CheckResetPad(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    static int PushTimer;

    if (KnMenu_CheckSaveLoadSoftResetOff()) {
        PushTimer = 0;
        return 0;
    }

    if (Menu_TD_IsPlay()) {
        PushTimer = 0;
        return 0;
    }

    if (FileCheckAsyncBusy()) {
        PushTimer = 0;
        return 0;
    }

    if (CheckNowFade(6)) {
        PushTimer = 0;
        return 0;
    }

    if (lpPad->button.bit.L1 && lpPad->button.bit.R1) {
        if (lpPad->button.bit.L2 && lpPad->button.bit.R2) {
            if (lpPad->button.bit.start && lpPad->button.bit.select) {
                if (++PushTimer == 180) {
                    SetGoToTitleFade();
                }
            } else {
                PushTimer = 0;
            }
        } else {
            PushTimer = 0;
        }
    } else {
        PushTimer = 0;
    }
    return 0;
}

int CheckPadEnable(unsigned char port)
{
    if (PadState[port] != 2 && PadState[port] != 6) {
        return 0;
    }
    if (PadReqState[port] != 0) {
        return 0;
    }
    return 1;
}

void SetPadVibHeart(void)
{
    PadSetVib(GameSt.padport, 3.0f, 30.0f, 0, 0, 0);
    PadSetVib(GameSt.padport, 3.0f, 60.0f, 0, 0, 20);
    PadSetVib(GameSt.padport, 3.0f, 1.0f, 0, 1, 0);
    PadSetVib(GameSt.padport, 3.0f, 1.0f, 0, 1, 20);
}
