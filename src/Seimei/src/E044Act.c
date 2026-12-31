#include "Anim.h"
#include "Ene.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stdlib.h"

static void SetE044Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void E044FrameLast(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static struct _mdlmng *GetE044FreeMdlMng(void); /* derived name */

void E044ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetE044Dead;

    lpCtrl->func.FrameLastFunc = E044FrameLast;

    lpCtrl->bNoFloorDeadDisable = 1;
}

static void SetE044Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);
    lpCtrl->bFree = 1;
}

static void E044FrameLast(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _mdlmng *lpMy = &MdlMng[160];
    float HighDif;

    if (lpEne->HitFlag) {
        HighDif = lpEne->PosB[1] - lpEne->Pos[1];
        if (ABS(HighDif) > 0.02f) {
            if (HighDif > 0.0f) {
                lpEne->Pos[1] = lpEne->PosB[1] - 0.02f;
            }
        }
    } else {
        if (!lpEne->GravOff) {
            lpEne->Pos[1] -= 0.1f;
        }
        HighDif = lpMy->Pos[1] - lpEne->Pos[1];
        if (ABS(HighDif) > 0.02f) {
            if (lpMy->Pos[1] < lpEne->Pos[1]) {
                lpEne->Pos[1] -= 0.02f;
            } else {
                lpEne->Pos[1] += 0.02f;
            }
        } else {
            lpEne->Pos[1] = lpMy->Pos[1];
        }
    }
}

void SetE044RandomAppear(float *Pos, int Num, int Rate, float Dist)
{
    int i, EneDataIndex, DistBase;
    struct _mdlmng *lpMy = &MdlMng[160];
    struct _mdlmng *lpEne;
    float RandAng, RandDist, angY;
    sceVu0FVECTOR EnePos = {0.0f, Pos[1], 0.0f, 1.0f};

    EneDataIndex = GetMdlDataIndexFromMapMdlInfo(2, 44);
    if (EneDataIndex == -1) {
        return;
    }
    DistBase = Dist * 10.0f;

    for (i = 0; i < Num; i++) {
        if (i == 0 || rand() % 100 <= Rate) {
            if ((lpEne = GetE044FreeMdlMng()) != NULL) {
                RandDist = (rand() % DistBase + 30) * 0.1f;
                RandAng = DEG2RAD(rand() % 360);
                EnePos[0] = Pos[0] - RandDist * sinf(RandAng);
                EnePos[2] = Pos[2] - RandDist * cosf(RandAng);

                angY = Math_VectorToAngle(-(lpMy->Pos[0] - EnePos[0]), -(lpMy->Pos[2] - EnePos[2]));

                EneAppear(44, EneDataIndex, lpEne, EnePos, angY, V1, 1, 10, 0, NULL, NULL);
                ChangeAnimParam(lpEne, 10, (i % 3) * 30.0f);

                ((ENECTRL *)lpEne->lpCtrlSt)->NoSave = 1;
            }
        }
    }
}

/* Never emitted: expanded in SetE044RandomAppear. */
static struct _mdlmng *GetE044FreeMdlMng(void)
{
    struct _mdlmng *lpEne;

    for (lpEne = &MdlMng[196]; lpEne != &MdlMng[206]; lpEne++) {
        if (!lpEne->bUse) {
            return lpEne;
        }
    }
    return NULL;
}
