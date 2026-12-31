#include "MovePath.h"
#include "sce/libvu0.h"
#include "sce/stddef.h"
#include "sce/string.h"
#include "Anim.h"
#include "Hmd.h"
#include "MathUtil.h"

static PATH_MNG PathMng[16];

void InitMovePath(void)
{
    memset(PathMng, 0, sizeof(PathMng));
}

PATH_MNG *GetFreeMovePath(void)
{
    PATH_MNG *lpPathMng;

    for (lpPathMng = PathMng; lpPathMng != &PathMng[16]; lpPathMng++) {
        if (!lpPathMng->bUse) {
            memset(lpPathMng, 0, sizeof(PATH_MNG));
            lpPathMng->bUse = 1;
            return lpPathMng;
        }
    }
    return NULL;
}

PATH_MNG *GetMovePath(unsigned char Type, int CtrlId)
{
    PATH_MNG *lpPathMng;

    for (lpPathMng = PathMng; lpPathMng != &PathMng[16]; lpPathMng++) {
        if (lpPathMng->bUse) {
            if (lpPathMng->Type == Type && lpPathMng->CtrlId == CtrlId) {
                lpPathMng->lpNowPath = lpPathMng->PathData;
                lpPathMng->lpPrePath = NULL;
                return lpPathMng;
            }
        }
    }
    return NULL;
}

int UpdateMovePath(struct _mdlmng *lpMdlMng)
{
    PATH_MNG *lpPathMng = lpMdlMng->lpPathMng;
    float dist;

    if (!lpPathMng)
        return 0;

    if (lpPathMng->bLost) {
        int i;
        float MaxDist = 1000000.0f;
        struct _pathdata *lpNearPath;
        sceVu0FVECTOR Vec;
        sceVu0FVECTOR Pos0;
        sceVu0FVECTOR Pos1;

        for (i = 0; i < 16; i++) {
            if (!lpPathMng->PathData[i].lpParent && !lpPathMng->PathData[i].lpChild)
                break;
            dist = Math_GetDistXZ(lpPathMng->PathData[i].Pos, lpMdlMng->Pos);
            if (dist < MaxDist) {
                lpNearPath = &lpPathMng->PathData[i];
                MaxDist = dist;
            }
        }
        sceVu0CopyVector(Pos0, lpMdlMng->Pos);
        Pos0[1] -= lpMdlMng->HitHigh * 0.8f;
        sceVu0CopyVector(Pos1, lpNearPath->Pos);
        Pos1[1] -= lpMdlMng->HitHigh * 0.8f;
        sceVu0SubVector(Vec, Pos1, Pos0);
        if (CheckHitMapLine(&Pos0, &Vec) > 0.95f) {
            lpPathMng->bLost = 0;
            lpPathMng->lpNowPath = lpNearPath;
            lpPathMng->lpPrePath = NULL;
        } else {
            return 0;
        }
    }

    dist = Math_GetDistXZ(lpPathMng->lpNowPath->Pos, lpMdlMng->Pos);

    if (dist < lpMdlMng->HitSize) {
        struct _pathdata *lpNextPath;
        struct _pathdata *lpNowPath = lpPathMng->lpNowPath;

        if (lpNowPath->lpChild) {
            if (lpNowPath->lpChild == lpPathMng->lpPrePath && lpNowPath->lpParent) {
                lpNextPath = lpNowPath->lpParent;
            } else {
                lpNextPath = lpNowPath->lpChild;
            }
        } else {
            if (lpPathMng->EndAnimId != 0xFFFF) {
                ChangeAnimParam(lpMdlMng, lpPathMng->EndAnimId, 0.0f);
                lpMdlMng->lpPathMng = NULL;
                lpMdlMng->CtrlMode = lpMdlMng->CtrlModeB;
                return 1;
            }
            lpNextPath = lpNowPath->lpParent;
        }
        lpPathMng->lpPrePath = lpNowPath;
        lpPathMng->lpNowPath = lpNextPath;
    }

    lpMdlMng->Target.angY = Math_VectorToAngle(-(lpPathMng->lpNowPath->Pos[0] - lpMdlMng->Pos[0]),
                                               -(lpPathMng->lpNowPath->Pos[2] - lpMdlMng->Pos[2]));

    return 1;
}

void FreeMovePath(void)
{
    memset(PathMng, 0, sizeof(PathMng));
}

int UpdateMovePathTotter(struct _mdlmng *lpMdlMng)
{
    PATH_MNG *lpPathMng = lpMdlMng->lpPathMng;
    float dist;

    if (!lpPathMng)
        return 0;

    dist = Math_GetDistXZ(lpPathMng->lpNowPath->Pos, lpMdlMng->Pos);

    if (dist < lpMdlMng->HitSize) {
        struct _pathdata *lpNextPath;
        struct _pathdata *lpNowPath = lpPathMng->lpNowPath;

        if (lpNowPath->lpChild) {
            if (lpNowPath->lpChild == lpPathMng->lpPrePath && lpNowPath->lpParent) {
                lpNextPath = lpNowPath->lpParent;
            } else {
                lpNextPath = lpNowPath->lpChild;
            }
        } else {
            if (lpPathMng->EndAnimId != 0xFFFF) {
                ChangeAnimParam(lpMdlMng, lpPathMng->EndAnimId, 0.0f);
                lpMdlMng->lpPathMng = NULL;
                return 1;
            }
            lpNextPath = lpNowPath->lpParent;
        }
        lpPathMng->lpPrePath = lpNowPath;
        lpPathMng->lpNowPath = lpNextPath;
    }

    lpMdlMng->Target.angY = Math_VectorToAngle(-(lpPathMng->lpNowPath->Pos[0] - lpMdlMng->Pos[0]),
                                               -(lpPathMng->lpNowPath->Pos[2] - lpMdlMng->Pos[2]));
    return 1;
}
