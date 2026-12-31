#include "Riddle.h"
#include "Anim.h"
#include "Camera.h"
#include "DrawMng.h"
#include "Ene.h"
#include "Fade.h"
#include "File.h"
#include "Game.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Memory.h"
#include "Model.h"
#include "Pad.h"
#include "Param.h"
#include "SndVoice.h"
#include "Vmd.h"
#include "sce/stdio.h"
#include "sce/string.h"

/* Defined in menu/MenuTD.c. */
int Menu_TD_CallOrder(int msg_id, int flag, int check);

/* Defined in Draw.c. */
void DrawSetViewRange(void);

/* RiddleMng's State. Derived names. */
#define RIDDLE_NONE 0
#define RIDDLE_FADEIN 1
#define RIDDLE_LOAD 2
#define RIDDLE_START 3
#define RIDDLE_TUTORIAL 4
#define RIDDLE_INPUT 5
#define RIDDLE_ACTION 6
#define RIDDLE_FADEOUT 7
#define RIDDLE_END 8
#define RIDDLE_FREE 9

/* The first models a riddle owns. Derived names. */
#define MDLMNG_RIDDLE 219
#define MDLDATA_RIDDLE 124
#define MDLMNG_R003_BUTTON (MDLMNG_RIDDLE + 1)
#define MDLMNG_R003_BOX (MDLMNG_R003_BUTTON + 7)

typedef struct {
    unsigned char Disc1Now;
    unsigned char Disc2Now;
    unsigned char Disc3Now;
    char Disc1Dir;
    char Disc2Dir;
    char Disc3Dir;
    unsigned char Disc1Lock;
    unsigned char Disc2Lock;
    unsigned char Disc3Lock;
    unsigned char unused[3];
} PELORUS; /* derived name */

typedef struct {
    unsigned char WoodBoard[3];
    unsigned char NowCur;
    unsigned char CurState[3];
    unsigned char MsgState;
    unsigned char NailNum;
    unsigned char SilkWormNum;
    unsigned char CrowNum;
    unsigned char BrokenNum;
} BUDDHIST; /* derived name */

typedef struct {
    unsigned char NowCur;
    unsigned char Complete;
    unsigned char unused[2];
    unsigned char Box[12];
} GODSHELF; /* derived name */

typedef struct {
    int State;
    int No;
    int Timer;
    int Result;
    unsigned char *lpRiddleBuf;
    int TutorialMsgId;
    int TutorialFlag;
    int unused[1];
    PELORUS Pelorus;
    BUDDHIST Buddhist;
    GODSHELF GodShelf;
} RIDDLE_MNG; /* derived name */

/* Where the buttons and the boxes stand on the shelf. */
static float R003_BaseButtonPos[7][4] = {
    {-0.3f, 0.1f, 0.0f, 1.0f},    {-0.3f, 0.0f, 0.0f, 1.0f},    {-0.3f, -0.1f, 0.0f, 1.0f},
    {-0.15f, -0.25f, 0.0f, 1.0f}, {-0.05f, -0.25f, 0.0f, 1.0f}, {0.05f, -0.25f, 0.0f, 1.0f},
    {0.15f, -0.25f, 0.0f, 1.0f},
};

static float R003_BaseBlockPos[12][4] = {
    {-0.15f, -0.1f, 0.0f, 1.0f}, {-0.05f, -0.1f, 0.0f, 1.0f}, {0.05f, -0.1f, 0.0f, 1.0f},
    {0.15f, -0.1f, 0.0f, 1.0f},  {-0.15f, 0.0f, 0.0f, 1.0f},  {-0.05f, 0.0f, 0.0f, 1.0f},
    {0.05f, 0.0f, 0.0f, 1.0f},   {0.15f, 0.0f, 0.0f, 1.0f},   {-0.15f, 0.1f, 0.0f, 1.0f},
    {-0.05f, 0.1f, 0.0f, 1.0f},  {0.05f, 0.1f, 0.0f, 1.0f},   {0.15f, 0.1f, 0.0f, 1.0f},
};

/* The places a button moves the boxes of: a row or a column. */
static int R003_CurReferBoxId[7][4] = {
    {8, 9, 10, 11}, {4, 5, 6, 7},   {0, 1, 2, 3},   {0, 4, 8, -1},
    {1, 5, 9, -1},  {2, 6, 10, -1}, {3, 7, 11, -1},
};

static RIDDLE_MNG RiddleMng;
static float R003_ButtonPos[7][4];
static float R003_BlockPos[12][4];

static void StartRiddleModeFunc(void);
static void EndRiddleModeFunc(void);
static void FreeRiddleMdlMng(void);
static void FreeRiddleMdlData(void);
static void InitRiddle001(void);
static void PlayRiddle001(void);
static void InitRiddle002(void);
static void PlayRiddle002(void);
static int Riddle002CheckMsg(void);
static void InitRiddle003(void);
static void PlayRiddle003(void);
static void Riddle003BlockUpdate(void);
static void Riddle003UpdateAmbient(void);

void SetRiddleMode(int RiddleNo)
{
    SetFadeMng(5, (int[4]){0, 0, 0, 0}, 30, NULL, StartRiddleModeFunc, 0, 0);
    RiddleMng.State = RIDDLE_FADEIN;
    RiddleMng.No = RiddleNo;
    RiddleMng.Result = -1;
    RiddleMng.lpRiddleBuf = NULL;

    FECard_Enable_Draw(0);
}

static void StartRiddleModeFunc(void)
{
    char fname[128];

    PadVibAllClear();

    sprintf(fname, "riddle/r%03d.bnd", RiddleMng.No);
    FileRead(fname, -1, &RiddleMng.lpRiddleBuf, 0, -1, 29, 0);

    RiddleMng.State = RIDDLE_LOAD;
}

static void EndRiddleModeFunc(void)
{
    FreeRiddleMdlMng();
    RiddleMng.State = RIDDLE_END;
}

void SetRiddleData(void)
{
    PadVibAllClear();
    PadUpdate();

    GameSt.GameMode = 3;

    SetCamCtrlMode(1);
    SetCameraPos((float[4]){0.0f, 0.0f, 0.0f, 1.0f});
    SetCameraAng((float[4]){0.0f, 0.0f, 0.0f, 1.0f});
    lpDrawMng->fov = PI / 4.0f;
    DrawSetViewRange();

    DrawCalcView();

    SetFadeMng(0, (int[4]){0, 0, 0, 0}, 50, NULL, NULL, 0, 0);

    switch (RiddleMng.No) {
    case 1:
        InitRiddle001();
        RiddleMng.TutorialMsgId = 120104;
        RiddleMng.TutorialFlag = 925;
        break;
    case 2:
        InitRiddle002();
        RiddleMng.TutorialMsgId = 120093;
        RiddleMng.TutorialFlag = 926;
        break;
    case 3:
        InitRiddle003();
        RiddleMng.TutorialMsgId = 120098;
        RiddleMng.TutorialFlag = 927;
        break;
    }

    RiddleMng.State = RIDDLE_START;
}

static void FreeRiddleMdlMng(void)
{
    int i;
    struct _mdlmng *lpMdlMng = &MdlMng[MDLMNG_RIDDLE];

    switch (RiddleMng.No) {
    case 1:
        for (i = 0; i < 4; i++, lpMdlMng++) {
            FreeMdlMng(lpMdlMng);
        }
        break;
    case 2:
        for (i = 0; i < 4; i++, lpMdlMng++) {
            FreeMdlMng(lpMdlMng);
        }
        break;
    case 3:
        for (i = 0; i < 20; i++, lpMdlMng++) {
            FreeMdlMng(lpMdlMng);
        }
        break;
    }
}

static void FreeRiddleMdlData(void)
{
    int i;
    MDL_DATA *lpMdlData = &MdlData[MDLDATA_RIDDLE];

    switch (RiddleMng.No) {
    case 1:
        for (i = 0; i < 4; i++, lpMdlData++) {
            FreeMdlData(lpMdlData, 0);
        }
        break;
    case 2:
        for (i = 0; i < 4; i++, lpMdlData++) {
            FreeMdlData(lpMdlData, 0);
        }
        break;
    case 3:
        for (i = 0; i < 14; i++, lpMdlData++) {
            FreeMdlData(lpMdlData, 0);
        }
        break;
    }
    MemFree(RiddleMng.lpRiddleBuf);
    RiddleMng.lpRiddleBuf = NULL;
}

void CheckRiddleFree(void)
{
    if (RiddleMng.State == RIDDLE_FREE) {
        FreeRiddleMdlData();
        RiddleMng.State = RIDDLE_NONE;

        GameSt.GameMode = 0;

        SetCamCtrlMode(0);

        FECard_Enable_Draw(1);
    }
}

void CheckFreeRiddleData(void)
{
    if (RiddleMng.lpRiddleBuf != NULL) {
        FreeRiddleMdlMng();
        FreeRiddleMdlData();

        GameSt.GameMode = 0;
    }
}

int GetRiddleFreeState(void)
{
    return RiddleMng.State == RIDDLE_END || RiddleMng.State == RIDDLE_FREE;
}

int GetRiddleResult(void)
{
    return RiddleMng.Result;
}

void PlayRiddle(void)
{
    switch (RiddleMng.State) {
    case RIDDLE_START:
        if (!CheckNowFade(0)) {
            if (Menu_TD_CallOrder(RiddleMng.TutorialMsgId, RiddleMng.TutorialFlag, 1)) {
                RiddleMng.State = RIDDLE_TUTORIAL;
            } else {
                RiddleMng.State = RIDDLE_INPUT;
                break;
            }
        }
        return;
    case RIDDLE_TUTORIAL:
        if (Menu_TD_IsPlay()) {
            return;
        }
        RiddleMng.State = RIDDLE_INPUT;
        break;
    }

    switch (RiddleMng.No) {
    case 1:
        PlayRiddle001();
        break;
    case 2:
        PlayRiddle002();
        break;
    case 3:
        PlayRiddle003();
        break;
    }

    if (RiddleMng.State == RIDDLE_END) {
        RiddleMng.State = RIDDLE_FREE;
    }
}

static void InitRiddle001(void)
{
    int i;
    PELORUS *lpPelorus = &RiddleMng.Pelorus;
    struct _mdlmng *lpMdlMng = &MdlMng[MDLMNG_RIDDLE];
    MDL_DATA *lpMdlData = &MdlData[MDLDATA_RIDDLE];
    struct _mdlmng *lpMdlMng1;
    struct _mdlmng *lpMdlMng2;
    struct _mdlmng *lpMdlMng3;
    VMDOBJ *lpVmdObj1;
    VMDOBJ *lpVmdObj2;
    VMDOBJ *lpVmdObj3;

    RemapBinderFile(RiddleMng.lpRiddleBuf);

    for (i = 0; i < 4; i++) {
        lpMdlData->lpBndFile = (void *)GetBindOffsetByIndex(RiddleMng.lpRiddleBuf, i);
        RemapBinderFile(lpMdlData->lpBndFile);
        SetMdlBndFile(i + MDLDATA_RIDDLE);
        SetMdlMng(lpMdlMng, lpMdlData);

        lpMdlMng->Pos[0] = 0.0f;
        lpMdlMng->Pos[1] = 0.0f;
        lpMdlMng->Pos[2] = 1.3f;
        lpMdlMng->Ang[0] = PI / 2.0f;

        lpMdlMng->bUseMdlAmbient = 1;
        lpMdlMng->AmbientCol[0] = 0.4f;
        lpMdlMng->AmbientCol[1] = 0.4f;
        lpMdlMng->AmbientCol[2] = 0.4f;

        lpMdlMng->AnimState = 2;
        lpMdlMng++;
        lpMdlData++;
    }
    memset(lpPelorus, 0, sizeof(PELORUS));

    lpMdlMng1 = &MdlMng[MDLMNG_RIDDLE + 1];
    lpMdlMng2 = &MdlMng[MDLMNG_RIDDLE + 2];
    lpMdlMng3 = &MdlMng[MDLMNG_RIDDLE + 3];
    lpVmdObj1 = &((VMDHEAD *)lpMdlMng1->lpMdlData->lpVmdHead)->lpObject[2];
    lpVmdObj2 = &((VMDHEAD *)lpMdlMng2->lpMdlData->lpVmdHead)->lpObject[2];
    lpVmdObj3 = &((VMDHEAD *)lpMdlMng3->lpMdlData->lpVmdHead)->lpObject[2];

    lpPelorus->Disc1Now = 4;
    lpPelorus->Disc2Now = 10;
    lpPelorus->Disc3Now = 7;
    lpVmdObj1->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc1Now);
    lpVmdObj2->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc2Now);
    lpVmdObj3->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc3Now);
    lpVmdObj1->Angle[1] = NORMALIZE_ANGLE(lpVmdObj1->Angle[1]);
    lpVmdObj2->Angle[1] = NORMALIZE_ANGLE(lpVmdObj2->Angle[1]);
    lpVmdObj3->Angle[1] = NORMALIZE_ANGLE(lpVmdObj3->Angle[1]);

    lpMdlMng1->AmbientCol[0] = 0.9f;
    lpMdlMng1->AmbientCol[1] = 0.9f;
    lpMdlMng1->AmbientCol[2] = 0.9f;
}

static void PlayRiddle001(void)
{
    PELORUS *lpPelorus = &RiddleMng.Pelorus;
    PADDATA *lpPad = lpPadData[GameSt.padport];
    struct _mdlmng *lpMdlMng0 = &MdlMng[MDLMNG_RIDDLE];
    struct _mdlmng *lpMdlMng1 = &MdlMng[MDLMNG_RIDDLE + 1];
    struct _mdlmng *lpMdlMng2 = &MdlMng[MDLMNG_RIDDLE + 2];
    struct _mdlmng *lpMdlMng3 = &MdlMng[MDLMNG_RIDDLE + 3];
    VMDOBJ *lpVmdObj1;
    VMDOBJ *lpVmdObj2;
    VMDOBJ *lpVmdObj3;

    lpVmdObj1 = &((VMDHEAD *)lpMdlMng1->lpMdlData->lpVmdHead)->lpObject[2];
    lpVmdObj2 = &((VMDHEAD *)lpMdlMng2->lpMdlData->lpVmdHead)->lpObject[2];
    lpVmdObj3 = &((VMDHEAD *)lpMdlMng3->lpMdlData->lpVmdHead)->lpObject[2];

    if (!lpPelorus->Disc1Lock) {
        if (RiddleMng.State == RIDDLE_INPUT) {
            if (lpPad->repeat.bit.Lleft || lpPad->repeat.bit.Ldown) {
                RiddleMng.State = RIDDLE_ACTION;
                RiddleMng.Timer = 0;
                lpPelorus->Disc1Dir = -1;
                if (lpPelorus->Disc1Now == 0) {
                    lpPelorus->Disc1Now = 11;
                } else {
                    lpPelorus->Disc1Now--;
                }
                SND_Play2D(1063, 100, 0);
            } else if (lpPad->repeat.bit.Lright || lpPad->repeat.bit.Lup) {
                RiddleMng.State = RIDDLE_ACTION;
                RiddleMng.Timer = 0;
                lpPelorus->Disc1Dir = 1;
                if (lpPelorus->Disc1Now == 11) {
                    lpPelorus->Disc1Now = 0;
                } else {
                    lpPelorus->Disc1Now++;
                }
                SND_Play2D(1063, 100, 0);
            } else if (lpPad->repeat.bit.Rright) {
                lpPelorus->Disc1Lock = 1;
                SND_Play2D(1062, 100, 0);
                lpMdlMng2->AmbientCol[0] = 0.9f;
                lpMdlMng2->AmbientCol[1] = 0.9f;
                lpMdlMng2->AmbientCol[2] = 0.9f;

                if (lpPelorus->Disc1Now == lpPelorus->Disc2Now) {
                    SND_Play2D(1060, 100, 0);
                }
            } else if (lpPad->edge.bit.Rdown) {
                SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
                RiddleMng.State = RIDDLE_FADEOUT;
                RiddleMng.Result = 0;
            }
        } else if (RiddleMng.State == RIDDLE_ACTION) {
            if (++RiddleMng.Timer <= 30) {
                lpVmdObj1->Angle[1] += DEG2RAD((float)lpPelorus->Disc1Dir);
                if (RiddleMng.Timer == 30) {
                    lpVmdObj1->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc1Now);
                }
                lpVmdObj1->Angle[1] = NORMALIZE_ANGLE(lpVmdObj1->Angle[1]);
            } else if (RiddleMng.Timer == 35) {
                RiddleMng.State = RIDDLE_INPUT;
                RiddleMng.Timer = 0;
            }
        }
    } else if (!lpPelorus->Disc2Lock) {
        if (RiddleMng.State == RIDDLE_INPUT) {
            if (lpPad->repeat.bit.Lleft || lpPad->repeat.bit.Ldown) {
                RiddleMng.State = RIDDLE_ACTION;
                RiddleMng.Timer = 0;
                lpPelorus->Disc1Dir = -1;
                if (lpPelorus->Disc1Now == 0) {
                    lpPelorus->Disc1Now = 11;
                } else {
                    lpPelorus->Disc1Now--;
                }
                lpPelorus->Disc2Dir = -1;
                if (lpPelorus->Disc2Now == 0) {
                    lpPelorus->Disc2Now = 11;
                } else {
                    lpPelorus->Disc2Now--;
                }
                SND_Play2D(1063, 100, 0);
            } else if (lpPad->repeat.bit.Lright || lpPad->repeat.bit.Lup) {
                RiddleMng.State = RIDDLE_ACTION;
                RiddleMng.Timer = 0;
                lpPelorus->Disc1Dir = 1;
                if (lpPelorus->Disc1Now == 11) {
                    lpPelorus->Disc1Now = 0;
                } else {
                    lpPelorus->Disc1Now++;
                }
                lpPelorus->Disc2Dir = 1;
                if (lpPelorus->Disc2Now == 11) {
                    lpPelorus->Disc2Now = 0;
                } else {
                    lpPelorus->Disc2Now++;
                }
                SND_Play2D(1063, 100, 0);
            } else if (lpPad->repeat.bit.Rright) {
                lpPelorus->Disc2Lock = 1;
                SND_Play2D(1062, 100, 0);
                lpMdlMng3->AmbientCol[0] = 0.9f;
                lpMdlMng3->AmbientCol[1] = 0.9f;
                lpMdlMng3->AmbientCol[2] = 0.9f;

                if (lpPelorus->Disc1Now == lpPelorus->Disc2Now &&
                    lpPelorus->Disc2Now == lpPelorus->Disc3Now) {
                    SND_Play2D(1060, 100, 0);
                }
            } else if (lpPad->edge.bit.Rdown) {
                lpPelorus->Disc1Lock = 0;
                SND_Play2D(1061, 100, 0);
                lpMdlMng2->AmbientCol[0] = 0.4f;
                lpMdlMng2->AmbientCol[1] = 0.4f;
                lpMdlMng2->AmbientCol[2] = 0.4f;
            }
        } else if (RiddleMng.State == RIDDLE_ACTION) {
            if (++RiddleMng.Timer <= 30) {
                lpVmdObj1->Angle[1] += DEG2RAD((float)lpPelorus->Disc1Dir);
                lpVmdObj2->Angle[1] += DEG2RAD((float)lpPelorus->Disc2Dir);
                if (RiddleMng.Timer == 30) {
                    lpVmdObj1->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc1Now);
                    lpVmdObj2->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc2Now);
                }
                lpVmdObj1->Angle[1] = NORMALIZE_ANGLE(lpVmdObj1->Angle[1]);
                lpVmdObj2->Angle[1] = NORMALIZE_ANGLE(lpVmdObj2->Angle[1]);
            } else if (RiddleMng.Timer == 35) {
                RiddleMng.State = RIDDLE_INPUT;
                RiddleMng.Timer = 0;
            }
        }
    } else if (!lpPelorus->Disc3Lock) {
        if (RiddleMng.State == RIDDLE_INPUT) {
            if (lpPad->repeat.bit.Lleft || lpPad->repeat.bit.Ldown) {
                RiddleMng.State = RIDDLE_ACTION;
                RiddleMng.Timer = 0;
                lpPelorus->Disc1Dir = -1;
                if (lpPelorus->Disc1Now == 0) {
                    lpPelorus->Disc1Now = 11;
                } else {
                    lpPelorus->Disc1Now--;
                }
                lpPelorus->Disc2Dir = -1;
                if (lpPelorus->Disc2Now == 0) {
                    lpPelorus->Disc2Now = 11;
                } else {
                    lpPelorus->Disc2Now--;
                }
                lpPelorus->Disc3Dir = -1;
                if (lpPelorus->Disc3Now == 0) {
                    lpPelorus->Disc3Now = 11;
                } else {
                    lpPelorus->Disc3Now--;
                }
                SND_Play2D(1063, 100, 0);
            } else if (lpPad->repeat.bit.Lright || lpPad->repeat.bit.Lup) {
                RiddleMng.State = RIDDLE_ACTION;
                RiddleMng.Timer = 0;
                lpPelorus->Disc1Dir = 1;
                if (lpPelorus->Disc1Now == 11) {
                    lpPelorus->Disc1Now = 0;
                } else {
                    lpPelorus->Disc1Now++;
                }
                lpPelorus->Disc2Dir = 1;
                if (lpPelorus->Disc2Now == 11) {
                    lpPelorus->Disc2Now = 0;
                } else {
                    lpPelorus->Disc2Now++;
                }
                lpPelorus->Disc3Dir = 1;
                if (lpPelorus->Disc3Now == 11) {
                    lpPelorus->Disc3Now = 0;
                } else {
                    lpPelorus->Disc3Now++;
                }
                SND_Play2D(1063, 100, 0);
            } else if (lpPad->repeat.bit.Rright) {
                SND_Play2D(1062, 100, 0);
                if (lpPelorus->Disc1Now == 0 && lpPelorus->Disc2Now == 0 &&
                    lpPelorus->Disc3Now == 0) {
                    RiddleMng.Result = 1;
                    SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
                    RiddleMng.State = RIDDLE_FADEOUT;
                    SND_Play2D(1060, 100, 0);
                    lpMdlMng0->AmbientCol[0] = 0.9f;
                    lpMdlMng0->AmbientCol[1] = 0.9f;
                    lpMdlMng0->AmbientCol[2] = 0.9f;
                }
            } else if (lpPad->edge.bit.Rdown) {
                lpPelorus->Disc2Lock = 0;
                SND_Play2D(1061, 100, 0);
                lpMdlMng3->AmbientCol[0] = 0.4f;
                lpMdlMng3->AmbientCol[1] = 0.4f;
                lpMdlMng3->AmbientCol[2] = 0.4f;
            }
        } else if (RiddleMng.State == RIDDLE_ACTION) {
            if (++RiddleMng.Timer <= 30) {
                lpVmdObj1->Angle[1] += DEG2RAD((float)lpPelorus->Disc1Dir);
                lpVmdObj2->Angle[1] += DEG2RAD((float)lpPelorus->Disc2Dir);
                lpVmdObj3->Angle[1] += DEG2RAD((float)lpPelorus->Disc3Dir);
                if (RiddleMng.Timer == 30) {
                    lpVmdObj1->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc1Now);
                    lpVmdObj2->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc2Now);
                    lpVmdObj3->Angle[1] = DEG2RAD(30.0f * lpPelorus->Disc3Now);
                }
                lpVmdObj1->Angle[1] = NORMALIZE_ANGLE(lpVmdObj1->Angle[1]);
                lpVmdObj2->Angle[1] = NORMALIZE_ANGLE(lpVmdObj2->Angle[1]);
                lpVmdObj3->Angle[1] = NORMALIZE_ANGLE(lpVmdObj3->Angle[1]);
            } else if (RiddleMng.Timer == 35) {
                RiddleMng.State = RIDDLE_INPUT;
                RiddleMng.Timer = 0;
            }
        }
    }
}

static void InitRiddle002(void)
{
    int i;
    BUDDHIST *lpBuddhist = &RiddleMng.Buddhist;
    struct _mdlmng *lpMdlMng = &MdlMng[MDLMNG_RIDDLE];
    MDL_DATA *lpMdlData = &MdlData[MDLDATA_RIDDLE];

    RemapBinderFile(RiddleMng.lpRiddleBuf);

    for (i = 0; i < 4; i++) {
        lpMdlData->lpBndFile = (void *)GetBindOffsetByIndex(RiddleMng.lpRiddleBuf, i);
        RemapBinderFile(lpMdlData->lpBndFile);
        SetMdlBndFile(i + MDLDATA_RIDDLE);
        SetMdlMng(lpMdlMng, lpMdlData);

        lpMdlMng->Pos[0] = 0.0f;
        lpMdlMng->Pos[1] = 1.2f;
        lpMdlMng->Pos[2] = 2.0f;

        lpMdlMng->bUseMdlAmbient = 1;
        lpMdlMng->AmbientCol[0] = 0.7f;
        lpMdlMng->AmbientCol[1] = 0.7f;
        lpMdlMng->AmbientCol[2] = 0.7f;

        lpMdlMng->AnimState = 2;
        lpMdlMng++;
        lpMdlData++;
    }
    memset(lpBuddhist, 0, sizeof(BUDDHIST));
    lpBuddhist->WoodBoard[2] = lpBuddhist->WoodBoard[1] = lpBuddhist->WoodBoard[0] = 255;

    lpBuddhist->NailNum = ItemMng_GetItemNum_Direct(14028);
    lpBuddhist->SilkWormNum = ItemMng_GetItemNum_Direct(12018);
    lpBuddhist->CrowNum = ItemMng_GetItemNum_Direct(12019);
    lpBuddhist->BrokenNum = ItemMng_GetItemNum_Direct(12020);
}

static void PlayRiddle002(void)
{
    BUDDHIST *lpBuddhist = &RiddleMng.Buddhist;
    PADDATA *lpPad = lpPadData[GameSt.padport];
    struct _mdlmng *lpBaseMdl = &MdlMng[MDLMNG_RIDDLE];
    struct _mdlmng *lpWoodMdl;
    struct _animCtrl *lpWoodAnimCtrl;
    float CurPos[4];
    static float OffSet[3][2] = {{0.0f, -1.538f}, {-0.2f, -0.865f}, {0.2f, -0.865f}};

    if (!Riddle002CheckMsg()) {
        return;
    }

    if (lpBuddhist->WoodBoard[0] == 255) {
        lpWoodMdl = &MdlMng[MDLMNG_RIDDLE + 1];
        lpWoodAnimCtrl = lpWoodMdl->lpAnimCtrl;
    } else if (lpBuddhist->WoodBoard[1] == 255) {
        lpWoodMdl = &MdlMng[MDLMNG_RIDDLE + 2];
        lpWoodAnimCtrl = lpWoodMdl->lpAnimCtrl;
    } else if (lpBuddhist->WoodBoard[2] == 255) {
        lpWoodMdl = &MdlMng[MDLMNG_RIDDLE + 3];
        lpWoodAnimCtrl = lpWoodMdl->lpAnimCtrl;
    } else {
        lpWoodMdl = NULL;
    }

    if (RiddleMng.State == RIDDLE_INPUT) {
        if (lpPad->edge.bit.Lleft) {
            if (lpBuddhist->NowCur == 2) {
                lpBuddhist->NowCur = 0;
            } else {
                lpBuddhist->NowCur++;
            }
            SND_Play2D(1059, 100, 0);
        } else if (lpPad->edge.bit.Lright) {
            if (lpBuddhist->NowCur == 0) {
                lpBuddhist->NowCur = 2;
            } else {
                lpBuddhist->NowCur--;
            }
            SND_Play2D(1059, 100, 0);
        } else if (lpPad->edge.bit.Rright && lpBuddhist->CurState[lpBuddhist->NowCur] == 0) {
            lpWoodMdl->AnimState = 0;
            lpBuddhist->CurState[lpBuddhist->NowCur] = 1;
            RiddleMng.State = RIDDLE_ACTION;
        }
    } else if (RiddleMng.State == RIDDLE_ACTION) {
        if (lpBuddhist->WoodBoard[0] == 255) {
            if (CheckAnimEndFrame(lpWoodAnimCtrl)) {
                lpBuddhist->WoodBoard[0] = lpBuddhist->NowCur;
                RiddleMng.State = RIDDLE_INPUT;
                lpBuddhist->MsgState = 10;
            }
        } else if (lpBuddhist->WoodBoard[1] == 255) {
            if (CheckAnimEndFrame(lpWoodAnimCtrl)) {
                lpBuddhist->WoodBoard[1] = lpBuddhist->NowCur;
                RiddleMng.State = RIDDLE_INPUT;
                lpBuddhist->MsgState = 20;
            }
        } else if (lpBuddhist->WoodBoard[2] == 255) {
            if (CheckAnimEndFrame(lpWoodAnimCtrl)) {
                lpBuddhist->WoodBoard[2] = lpBuddhist->NowCur;

                if (lpBuddhist->WoodBoard[0] == 0 && lpBuddhist->WoodBoard[1] == 2 &&
                    lpBuddhist->WoodBoard[2] == 1) {
                    RiddleMng.Result = 1;

                    SND_Play2D(1060, 100, 0);
                    SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
                    RiddleMng.State = RIDDLE_FADEOUT;

                    ItemMng_Add_Direct(14028, -3);
                    ItemMng_Add_Direct(12018, -1);
                    ItemMng_Add_Direct(12019, -1);
                    ItemMng_Add_Direct(12020, -1);
                } else {
                    lpBuddhist->MsgState = 30;
                    RiddleMng.Result = 0;
                }
            }
        }
    }

    if (lpWoodMdl != NULL) {
        sceVu0CopyVector(CurPos, lpBaseMdl->Pos);
        CurPos[0] += OffSet[lpBuddhist->NowCur][0];
        CurPos[1] += OffSet[lpBuddhist->NowCur][1];
        sceVu0CopyVector(lpWoodMdl->Pos, CurPos);
    }

    if (RiddleMng.State != RIDDLE_FADEOUT && RiddleMng.Result != 1) {
        if (lpPad->edge.bit.Rdown) {
            SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
            RiddleMng.State = RIDDLE_FADEOUT;
            RiddleMng.Result = 0;
        }
    }
}

/* Says what is missing or was done wrong; nonzero when the player may go on. */
static int Riddle002CheckMsg(void)
{
    BUDDHIST *lpBuddhist = &RiddleMng.Buddhist;

    switch (lpBuddhist->MsgState) {
    case 0:
        KnMsgMng_SendMsg(450080);
        if (lpBuddhist->SilkWormNum == 0) {
            KnMsgMng_SendMsg(450081);
            lpBuddhist->MsgState = 40;
        } else if (lpBuddhist->NailNum == 0) {
            KnMsgMng_SendMsg(450082);
            lpBuddhist->MsgState = 40;
        } else {
            KnMsgMng_SendMsg(450083);
            lpBuddhist->MsgState = 1;
        }
        return 0;
    case 1:
        if (KnMsgMng_CheckMsgNone()) {
            lpBuddhist->MsgState = 2;

            lpBuddhist->NailNum--;
        }
        break;
    case 2:
        return 1;
    case 10:
        if (lpBuddhist->CrowNum == 0) {
            KnMsgMng_SendMsg(450084);
            KnMsgMng_SendMsg(450087);
            lpBuddhist->MsgState = 40;
        } else if (lpBuddhist->NailNum == 0) {
            KnMsgMng_SendMsg(450085);
            KnMsgMng_SendMsg(450087);
            lpBuddhist->MsgState = 40;
        } else {
            KnMsgMng_SendMsg(450086);
            lpBuddhist->MsgState = 11;
        }
        return 0;
    case 11:
        if (KnMsgMng_CheckMsgNone()) {
            lpBuddhist->MsgState = 12;

            lpBuddhist->NailNum--;
        }
        break;
    case 12:
        return 1;
    case 20:
        if (lpBuddhist->BrokenNum == 0) {
            KnMsgMng_SendMsg(450088);
            KnMsgMng_SendMsg(450087);
            lpBuddhist->MsgState = 40;
        } else if (lpBuddhist->NailNum == 0) {
            KnMsgMng_SendMsg(450089);
            KnMsgMng_SendMsg(450087);
            lpBuddhist->MsgState = 40;
        } else {
            KnMsgMng_SendMsg(450090);
            lpBuddhist->MsgState = 21;
        }
        return 0;
    case 21:
        if (KnMsgMng_CheckMsgNone()) {
            lpBuddhist->MsgState = 22;

            lpBuddhist->NailNum--;
        }
        break;
    case 22:
        return 1;
    case 30:
        KnMsgMng_SendMsg(450092);
        KnMsgMng_SendMsg(450093);
        lpBuddhist->MsgState = 31;
        return 0;
    case 31:
        if (KnMsgMng_CheckMsgNone()) {
            lpBuddhist->MsgState = 40;
        }
        break;
    case 32:
        return 0;
    case 40:
        if (KnMsgMng_CheckMsgNone()) {
            SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
            RiddleMng.State = RIDDLE_FADEOUT;
            RiddleMng.Result = 0;
            lpBuddhist->MsgState = 41;
        }
        break;
    case 41:
        break;
    }

    return 0;
}

static void InitRiddle003(void)
{
    GODSHELF *lpGodShelf = &RiddleMng.GodShelf;
    struct _mdlmng *lpMdlMng;
    MDL_DATA *lpMdlData;
    float BasePos[4] = {0.0f, 0.0f, 1.15f, 1.0f};
    int i;

    RemapBinderFile(RiddleMng.lpRiddleBuf);

    lpMdlData = &MdlData[MDLDATA_RIDDLE];
    for (i = 0; i < 14; i++, lpMdlData++) {
        lpMdlData->lpBndFile = (void *)GetBindOffsetByIndex(RiddleMng.lpRiddleBuf, i);
        RemapBinderFile(lpMdlData->lpBndFile);
        SetMdlBndFile(i + MDLDATA_RIDDLE);
    }

    lpMdlMng = &MdlMng[MDLMNG_RIDDLE];
    lpMdlData = &MdlData[MDLDATA_RIDDLE];

    SetMdlMng(lpMdlMng, lpMdlData);
    sceVu0CopyVector(lpMdlMng->Pos, BasePos);
    lpMdlMng->Ang[0] = PI / 2.0f;
    lpMdlMng++;
    lpMdlData++;

    /* The buttons share one model. */
    for (i = 0; i < 7; i++, lpMdlMng++) {
        SetMdlMng(lpMdlMng, lpMdlData);
        sceVu0CopyVector(R003_ButtonPos[i], R003_BaseButtonPos[i]);
        R003_ButtonPos[i][0] += BasePos[0];
        R003_ButtonPos[i][1] += BasePos[1];
        R003_ButtonPos[i][2] += BasePos[2];
        sceVu0CopyVector(lpMdlMng->Pos, R003_ButtonPos[i]);
        lpMdlMng->Ang[0] = PI / 2.0f;

        ChangeAnimParam(lpMdlMng, 0, ((struct _animCtrl *)lpMdlMng->lpAnimCtrl)->MaxFrame);
    }
    lpMdlData++;

    for (i = 0; i < 12; i++, lpMdlMng++, lpMdlData++) {
        SetMdlMng(lpMdlMng, lpMdlData);
        sceVu0CopyVector(R003_BlockPos[i], R003_BaseBlockPos[i]);
        R003_BlockPos[i][0] += BasePos[0];
        R003_BlockPos[i][1] += BasePos[1];
        R003_BlockPos[i][2] += BasePos[2];
        sceVu0CopyVector(lpMdlMng->Pos, R003_BlockPos[i]);
        lpMdlMng->Ang[0] = PI / 2.0f;

        ChangeAnimParam(lpMdlMng, 0, ((struct _animCtrl *)lpMdlMng->lpAnimCtrl)->MaxFrame);
    }

    lpMdlMng = &MdlMng[MDLMNG_RIDDLE];
    for (i = 0; i < 20; i++, lpMdlMng++) {
        lpMdlMng->bUseMdlAmbient = 1;
        lpMdlMng->AmbientCol[0] = 0.7f;
        lpMdlMng->AmbientCol[1] = 0.7f;
        lpMdlMng->AmbientCol[2] = 0.7f;
    }

    memset(lpGodShelf, 0, sizeof(GODSHELF));

    {
        unsigned char InitPos[12] = {0, 5, 2, 7, 9, 6, 11, 4, 8, 1, 10, 3};
        for (i = 0; i < 12; i++) {
            lpGodShelf->Box[i] = InitPos[i];

            sceVu0CopyVector(MdlMng[lpGodShelf->Box[i] + MDLMNG_R003_BOX].Pos, R003_BlockPos[i]);
        }
    }

    Riddle003UpdateAmbient();
}

/* Pushes a button in and starts the boxes it moves. */
static void Riddle003PushButton(GODSHELF *lpGodShelf, unsigned char CurId) /* derived name */
{
    int i;

    ChangeAnimParam(&MdlMng[CurId + MDLMNG_R003_BUTTON], 0, 0.0f);
    for (i = 0; i < 4; i++) {
        if (R003_CurReferBoxId[CurId][i] != -1) {
            ChangeAnimParam(
                &MdlMng[lpGodShelf->Box[R003_CurReferBoxId[CurId][i]] + MDLMNG_R003_BOX], 1, 0.0f);
        }
    }
    RiddleMng.State = RIDDLE_ACTION;
}

static void PlayRiddle003(void)
{
    GODSHELF *lpGodShelf = &RiddleMng.GodShelf;
    PADDATA *lpPad = lpPadData[GameSt.padport];

    if (RiddleMng.State == RIDDLE_INPUT) {
        if (lpPad->repeat.bit.Lleft || lpPad->repeat.bit.Ldown) {
            if (lpGodShelf->NowCur == 0) {
                lpGodShelf->NowCur = 6;
            } else {
                lpGodShelf->NowCur--;
            }
            SND_Play2D(1059, 100, 0);
        } else if (lpPad->repeat.bit.Lright || lpPad->repeat.bit.Lup) {
            if (lpGodShelf->NowCur == 6) {
                lpGodShelf->NowCur = 0;
            } else {
                lpGodShelf->NowCur++;
            }
            SND_Play2D(1059, 100, 0);
        } else if (lpPad->edge.bit.Rright) {
            Riddle003PushButton(lpGodShelf, lpGodShelf->NowCur);
        }
    }

    Riddle003BlockUpdate();

    if (RiddleMng.State != RIDDLE_FADEOUT && RiddleMng.Result != 1) {
        if (lpPad->edge.bit.Rdown) {
            SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
            RiddleMng.State = RIDDLE_FADEOUT;
            RiddleMng.Result = 0;
        } else if (lpGodShelf->Complete) {
            SetFadeMng(2, (int[4]){0, 0, 0, 0}, 80, EndRiddleModeFunc, NULL, 30, 50);
            RiddleMng.State = RIDDLE_FADEOUT;
            lpGodShelf->Complete = 0;
            RiddleMng.Result = 1;
            SND_Play2D(1060, 100, 0);
        }
    }
}

/* Whether every box is in its own place. */
static int Riddle003CheckComplete(void) /* derived name */
{
    GODSHELF *lpGodShelf = &RiddleMng.GodShelf;
    int i;

    if (RiddleMng.State != RIDDLE_INPUT) {
        return 0;
    }
    for (i = 0; i < 12; i++) {
        if (lpGodShelf->Box[i] != i) {
            return 0;
        }
    }
    return 1;
}

static void Riddle003BlockUpdate(void)
{
    GODSHELF *lpGodShelf = &RiddleMng.GodShelf;
    struct _mdlmng *lpMdlMng;
    int i;
    int CurId = lpGodShelf->NowCur;
    unsigned char TmpBox[4];

    if (RiddleMng.State == RIDDLE_ACTION) {
        lpMdlMng = &MdlMng[lpGodShelf->Box[R003_CurReferBoxId[CurId][0]] + MDLMNG_R003_BOX];

        if (CheckAnimEndFrame(lpMdlMng->lpAnimCtrl)) {
            if (lpMdlMng->IndexAnim == 0) {
                RiddleMng.State = RIDDLE_INPUT;
                lpGodShelf->Complete = Riddle003CheckComplete();
            } else {
                if (CurId < 3) {
                    TmpBox[0] = lpGodShelf->Box[R003_CurReferBoxId[CurId][3]];
                    TmpBox[1] = lpGodShelf->Box[R003_CurReferBoxId[CurId][0]];
                    TmpBox[2] = lpGodShelf->Box[R003_CurReferBoxId[CurId][1]];
                    TmpBox[3] = lpGodShelf->Box[R003_CurReferBoxId[CurId][2]];
                } else {
                    TmpBox[0] = lpGodShelf->Box[R003_CurReferBoxId[CurId][2]];
                    TmpBox[1] = lpGodShelf->Box[R003_CurReferBoxId[CurId][0]];
                    TmpBox[2] = lpGodShelf->Box[R003_CurReferBoxId[CurId][1]];
                }
                for (i = 0; i < 4; i++) {
                    if (R003_CurReferBoxId[CurId][i] != -1) {
                        lpGodShelf->Box[R003_CurReferBoxId[CurId][i]] = TmpBox[i];

                        lpMdlMng = &MdlMng[lpGodShelf->Box[R003_CurReferBoxId[CurId][i]] +
                                           MDLMNG_R003_BOX];
                        sceVu0CopyVector(lpMdlMng->Pos,
                                         R003_BlockPos[R003_CurReferBoxId[CurId][i]]);
                        ChangeAnimParam(lpMdlMng, 0, 0.0f);
                    }
                }
            }
        }
    }

    Riddle003UpdateAmbient();
}

/* The button under the cursor and the boxes in their own places are lit. */
static void Riddle003UpdateAmbient(void)
{
    GODSHELF *lpGodShelf = &RiddleMng.GodShelf;
    int i;
    struct _mdlmng *lpMdlMng;
    int SndOn = 0;

    lpMdlMng = &MdlMng[MDLMNG_R003_BUTTON];
    for (i = 0; i < 7; i++, lpMdlMng++) {
        if (lpGodShelf->NowCur != i) {
            lpMdlMng->AmbientCol[0] = 0.2f;
            lpMdlMng->AmbientCol[1] = 0.2f;
            lpMdlMng->AmbientCol[2] = 0.2f;
        } else {
            lpMdlMng->AmbientCol[0] = 0.7f;
            lpMdlMng->AmbientCol[1] = 0.7f;
            lpMdlMng->AmbientCol[2] = 0.7f;
        }
    }

    lpMdlMng = &MdlMng[MDLMNG_R003_BOX];
    for (i = 0; i < 12; i++, lpMdlMng++) {
        if (lpGodShelf->Box[i] != i) {
            lpMdlMng->AmbientCol[0] = 0.2f;
            lpMdlMng->AmbientCol[1] = 0.2f;
            lpMdlMng->AmbientCol[2] = 0.2f;
        } else {
            if (lpMdlMng->AmbientCol[0] < 0.3f && !SndOn) {
                SND_Play2D(1069, 100, 0);
                SndOn = 1;
            }
            lpMdlMng->AmbientCol[0] = 0.7f;
            lpMdlMng->AmbientCol[1] = 0.7f;
            lpMdlMng->AmbientCol[2] = 0.7f;
        }
    }
}

int CheckRiddleMode(void)
{
    return RiddleMng.State != RIDDLE_NONE;
}
