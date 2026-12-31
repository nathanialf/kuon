#include "Blast.h"
#include "DrawMng.h"
#include "Main.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "Packet.h"
#include "sce/libvu0.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* Defined in other sources. */
int SFX_Create_OnDir(unsigned short sfx_id_, float *vPos_, float *vDir_); /* sfx/Sfx.c */
int SND_Play2D(int iSndId, short sVol, short sPitch);                     /* Sound/SndVoice.c */
int Menu_TD_CallOrder(int msg_id, int flag, int check);                   /* menu/MenuTD.c */

/* The value of TEX0 without a CLUT.  Derived name. */
#define GS_TEX0(tbp, tbw, psm, tw, th, tcc, tfx)                                                   \
    ((unsigned long)(tbp) | ((unsigned long)(tbw) << 14) | ((unsigned long)(psm) << 20) |          \
     ((unsigned long)(tw) << 26) | ((unsigned long)(th) << 30) | ((unsigned long)(tcc) << 34) |    \
     ((unsigned long)(tfx) << 35))

BLAST_MNG BlastMng[8];
static int PhantomCounter;

void InitBlast(void)
{
    memset(BlastMng, 0, sizeof(BlastMng));
    PhantomCounter = 0;
    GameSt.NegaPosi = 0;
}

void SetBlast(float power, float frame, float *Pos0, float *Pos1, int HeartAdd)
{
    BLAST_MNG *lpBlast = BlastMng;
    struct _mdlmng *lpMy = &MdlMng[160];
    MY_CTRL *lpCtrl;

    if (!lpBlast || lpBlast->bUse) {
        return;
    }
    lpBlast->bUse = 1;
    lpBlast->Power = power;
    lpBlast->Frame = frame;
    lpBlast->MaxFrame = frame;
    lpBlast->HeartAdd = HeartAdd;
    sceVu0SubVector(lpBlast->Dir, Pos1, Pos0);
    sceVu0Normalize(lpBlast->Dir, lpBlast->Dir);
    sceVu0ScaleVector(lpBlast->Dir, lpBlast->Dir, lpBlast->Power);

    SFX_Create_OnDir(202, Pos0, lpBlast->Dir);

    PhantomCounter = 120;

    if (CheckMyDash(lpMy)) {
        lpBlast->Dizzy = 1;
    } else {
        lpBlast->Dizzy = 0;
    }

    if (!GameSt.GameMode) {
        lpCtrl = lpMy->lpCtrlSt;

        if (lpCtrl->bClinged) {
            lpCtrl->ClingedDisable = 300;
            lpCtrl->bClinged = 0;
        }
        if (CheckMyBlastAnimEnable()) {
            SetMyBlast(lpMy, 63);
        }
    }

    SND_Play2D(0, 100, 0);
    switch (GameSt.PlayerId) {
    case 0:
        SND_Play2D(10007, 100, 0);
        break;
    case 1:
        SND_Play2D(10017, 100, 0);
        break;
    case 2:
        SND_Play2D(10028, 100, 0);
        break;
    }
}

void UpdateBlast(void)
{
    BLAST_MNG *lpBlast;
    float NowFrame;
    struct _mdlmng *lpMy;

    for (lpBlast = BlastMng; lpBlast != &BlastMng[8]; lpBlast++) {
        if (lpBlast->bUse) {
            lpBlast->Frame -= 1.0f;

            if (lpBlast->Frame < 30.0f) {
                lpBlast->Power -= 0.008f;
            } else if (lpBlast->Frame < 60.0f) {
                lpBlast->Power += 0.005f;
            } else {
                lpBlast->Power += 0.0005f;
            }

            NowFrame = lpBlast->MaxFrame - lpBlast->Frame;
            if (NowFrame < 20.0f) {
                GameSt.NegaPosi = 128;
            } else if (NowFrame < 50.0f) {
                GameSt.NegaPosi = 128 - (int)(NowFrame - 20.0f) * 4;
            } else {
                GameSt.NegaPosi = 0;
            }

            sceVu0Normalize(lpBlast->Dir, lpBlast->Dir);
            sceVu0ScaleVector(lpBlast->Dir, lpBlast->Dir, lpBlast->Power);
            if (lpBlast->Frame <= 0.0f) {
                lpMy = &MdlMng[160];

                if (!GameSt.GameMode) {
                    Menu_TD_CallOrder(120068, 922, 1);
                }

                if (lpBlast->Dizzy) {
                    ((MY_CTRL *)lpMy->lpCtrlSt)->bFantomDizzy = 1;
                }

                SetHeartRate(lpMy, lpBlast->HeartAdd, 6);

                GameSt.NegaPosi = 0;
                memset(lpBlast, 0, sizeof(BLAST_MNG));
            }
        }
    }
}

BLAST_MNG *GetFirstBlastDir(void)
{
    BLAST_MNG *lpBlast;

    for (lpBlast = BlastMng; lpBlast != &BlastMng[8]; lpBlast++) {
        if (lpBlast->bUse) {
            return lpBlast;
        }
    }
    return NULL;
}

void DrawPhantomFilter(void)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    unsigned char Alpha = PhantomCounter * 96 / 120;

    if (PhantomCounter) {
        DRAWENV *lpDrawEnv; /* derived name */

        PhantomCounter--;

        lpDrawEnv = lpDrawMng->dbBufID ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;

        lpPacket[0] = DMA_CNT(10);
        lpPacket[1] = 0;

        lpPacket[2] = 0;
        lpPacket[3] = VIF_DIRECTHL(10);

        lpPacket[4] = 6;
        lpPacket[5] = GIF_PRIM(1, 0x156);
        lpPacket[6] = 14;
        lpPacket[7] = 0;

        *(unsigned long *)&lpPacket[8] = 0;
        *(unsigned long *)&lpPacket[10] = GS_TEXFLUSH;
        *(unsigned long *)&lpPacket[12] = 0;
        *(unsigned long *)&lpPacket[14] = GS_TEST_1;
        *(unsigned long *)&lpPacket[16] = GS_ALPHA(0, 1, 2, 1, Alpha);
        *(unsigned long *)&lpPacket[18] = GS_ALPHA_1;
        *(unsigned long *)&lpPacket[20] =
            GS_TEX0(lpDrawEnv->frame1.FBP * 2048 / 64, 8, 1, 9, 9, 1, 0);
        *(unsigned long *)&lpPacket[22] = GS_TEX0_1;
        *(unsigned long *)&lpPacket[24] = 0x20;
        *(unsigned long *)&lpPacket[26] = GS_TEX1_1;
        *(unsigned long *)&lpPacket[28] = 0x3F80000080808080;
        *(unsigned long *)&lpPacket[30] = 1;

        lpPacket[32] = 2;
        lpPacket[33] = 0x24000000;
        lpPacket[34] = 0x43;
        lpPacket[35] = 0;

        *(unsigned long *)&lpPacket[36] = 0x00800080;
        *(unsigned long *)&lpPacket[38] = 0xFFFFFFFF72007000;

        *(unsigned long *)&lpPacket[40] = 0x1B801F80;
        *(unsigned long *)&lpPacket[42] = 0xFFFFFFFF8E009000;

        lpMdlPacketMem = lpPacket + 44;
    }
}
