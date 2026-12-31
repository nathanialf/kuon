#include "Hmd.h"
#include "DrawMng.h"
#include "MdlLink.h"
#include "Model.h"
#include "Remap.h"
#include "fslibhit.h"
#include "sce/libpkt.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/string.h"

#define NULL 0
#define PI 3.14159265f /* derived name */

/* Brings an angle back into -PI to PI.  Derived name. */
#define NORM_ANGLE(ang)                                                                            \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

/* How far a floor polygon is grown so that its neighbours overlap.  Derived name. */
#define FLOOR_SCALE 1.05f

/* The character a wall or a floor is tested against. */
typedef struct {
    sceVu0FVECTOR P;
    float H;
    float R;
    unsigned char Through;
    unsigned char unused[7];
} PLAYER_HIT; /* derived name */

/* The line test under way: the nearest primitive and, on request, where its result goes. */
typedef struct {
    unsigned char Use;
    unsigned char unused[3];
    struct _HMD_PRIM_ST *lpHmdPrim;
    float Rate;
    HIT_RESULT *lpHitResult;
} HIT_LINE; /* derived name */

HIT_LINE gHitLine;
struct _mdlmng *gHitMdlMng;

static unsigned int CheckHitWall(struct __fshit_polygon_st *lpMapHit, PLAYER_HIT *lpPlayerHit,
                                 unsigned char Mode);
static unsigned int CheckHitFloor(struct __fshit_polygon_st *lpMapHit, PLAYER_HIT *lpPlayerHit,
                                  unsigned char Mode);
static unsigned int *MakePolygonPacket(int (*lpVertex0)[4], int (*lpVertex1)[4],
                                       int (*lpVertex2)[4], int (*lpColor)[4],
                                       unsigned int *lpPacket, unsigned int Mode);
unsigned int CheckHitHmdPrimList(struct _HMD_PRIMLIST_ST *lpHmdPrimList,
                                 struct _HMD_VECTOR_ST *lpVertex, struct _HMD_VECTOR_ST *lpNormal,
                                 struct _HMD_COLOR_ST *lpColorTop, PLAYER_HIT *lpPlayerHit);
float CheckHitLineHmdPrimList(struct _HMD_PRIMLIST_ST *lpHmdPrimList,
                              struct _HMD_VECTOR_ST *lpVertex, struct _HMD_VECTOR_ST *lpNormal,
                              struct _HMD_COLOR_ST *lpColorTop, struct __fshit_line_st *lpLineHit,
                              struct _HMD_BOX_ST *lpLineBox);

/* A matrix from a position, an angle and a scale.  Derived name. */
#define MAKE_MATRIX(mat, pos, ang, scl)                                                            \
    {                                                                                              \
        float _r[3];                                                                               \
        float _s[3];                                                                               \
        float _c[3];                                                                               \
        _r[0] = NORM_ANGLE((ang)[0]);                                                              \
        _r[1] = NORM_ANGLE((ang)[1]);                                                              \
        _r[2] = NORM_ANGLE((ang)[2]);                                                              \
        _s[0] = sinf(_r[0]);                                                                       \
        _c[0] = cosf(_r[0]);                                                                       \
        _s[2] = sinf(_r[2]);                                                                       \
        _c[2] = cosf(_r[2]);                                                                       \
        _s[1] = sinf(_r[1]);                                                                       \
        _c[1] = cosf(_r[1]);                                                                       \
        (mat)[0][0] = (scl)[0] * _c[1] * _c[2];                                                    \
        (mat)[0][1] = (scl)[0] * _s[2];                                                            \
        (mat)[0][2] = (scl)[0] * -_s[1] * _c[2];                                                   \
        (mat)[0][3] = 0.0f;                                                                        \
        (mat)[1][0] = (scl)[1] * (_s[1] * _s[0] - _c[1] * _s[2] * _c[0]);                          \
        (mat)[1][1] = (scl)[1] * _c[2] * _c[0];                                                    \
        (mat)[1][2] = (scl)[1] * (_c[1] * _s[0] + _s[1] * _s[2] * _c[0]);                          \
        (mat)[1][3] = 0.0f;                                                                        \
        (mat)[2][0] = (scl)[2] * (_s[1] * _c[0] + _c[1] * _s[2] * _s[0]);                          \
        (mat)[2][1] = (scl)[2] * -_c[2] * _s[0];                                                   \
        (mat)[2][2] = (scl)[2] * (_c[1] * _c[0] - _s[1] * _s[2] * _s[0]);                          \
        (mat)[2][3] = 0.0f;                                                                        \
        (mat)[3][0] = (pos)[0];                                                                    \
        (mat)[3][1] = (pos)[1];                                                                    \
        (mat)[3][2] = (pos)[2];                                                                    \
        (mat)[3][3] = 1.0f;                                                                        \
    }

/* A triangle scaled about its centre.
   Derived name: the image has no copy of this function. */
static void ScalePolygon(float *Dst0, float *Dst1, float *Dst2, float *Src0, float *Src1,
                         float *Src2)
{
    float Center[4];
    float Wk[4];

    Center[0] = (Src0[0] + Src1[0] + Src2[0]) / 3.0f;
    Center[1] = (Src0[1] + Src1[1] + Src2[1]) / 3.0f;
    Center[2] = (Src0[2] + Src1[2] + Src2[2]) / 3.0f;
    sceVu0ScaleVectorXYZ(Center, Center, 1.0f - FLOOR_SCALE);

    sceVu0ScaleVectorXYZ(Wk, Src0, FLOOR_SCALE);
    sceVu0AddVector(Dst0, Center, Wk);
    sceVu0ScaleVectorXYZ(Wk, Src1, FLOOR_SCALE);
    sceVu0AddVector(Dst1, Center, Wk);
    sceVu0ScaleVectorXYZ(Wk, Src2, FLOOR_SCALE);
    sceVu0AddVector(Dst2, Center, Wk);
}

void SetHdlData(int Index, void *lpMdlLink)
{
    MDL_DATA *lpMdlData = &MdlData[Index];

    if (lpMdlLink == NULL)
        return;

    lpMdlData->lpHmdHead = ((struct _mdllink *)lpMdlLink)->lpFile;

    RemapHmdData(lpMdlData->lpHmdHead);
}

void RemapHmdData(struct _HMD_HEAD_ST *lpHmdHead)
{
    struct _HMD_OBJECT_ST *lpHmdObj;
    struct _HMD_MATERIAL_ST *lpMaterial;
    unsigned int i;

    REMAP(lpHmdHead, lpHmdHead->pMaterial);
    REMAP(lpHmdHead, lpHmdHead->pObject);

    lpHmdObj = lpHmdHead->pObject;
    for (i = 0; i < lpHmdHead->ObjNum; i++, lpHmdObj++) {
        REMAP(lpHmdHead, lpHmdObj->pList);
        REMAP(lpHmdHead, lpHmdObj->pVertex);
        REMAP(lpHmdHead, lpHmdObj->pNormal);
        REMAP(lpHmdHead, lpHmdObj->pColor);

        RemapHmdPrim(lpHmdObj->pList, (unsigned int)lpHmdHead);
    }

    lpMaterial = lpHmdHead->pMaterial;
    for (i = 0; i < lpHmdHead->MaterialNum; i++, lpMaterial++) {
        REMAP(lpHmdHead, lpMaterial->pMaterialTexture);
        REMAP(lpHmdHead, lpMaterial->pEventTexture);
    }
}

void RemapHmdPrim(struct _HMD_PRIMLIST_ST *lpHmdPrimList, unsigned int TopAddr)
{
    if (lpHmdPrimList == NULL)
        return;
    REMAP(TopAddr, lpHmdPrimList->pChild);
    REMAP(TopAddr, lpHmdPrimList->pSibling);
    REMAP(TopAddr, lpHmdPrimList->pParent);

    if (lpHmdPrimList->pChild)
        RemapHmdPrim(lpHmdPrimList->pChild, TopAddr);
    if (lpHmdPrimList->pSibling)
        RemapHmdPrim(lpHmdPrimList->pSibling, TopAddr);
}

unsigned int CheckHitMapGetMdlMng(struct _mdlmng *lpMdlMng, struct _mdlmng **HitMdlMng)
{
    unsigned int Ret = CheckHitMap(lpMdlMng);

    *HitMdlMng = gHitMdlMng;

    return Ret;
}

unsigned int CheckHitMap(struct _mdlmng *lpMdlMng)
{
    int i;
    int j;
    struct _mdlmng *lpMapMdlMng = MdlMng;
    struct _HMD_HEAD_ST *lpHmdHead;
    struct _HMD_OBJECT_ST *lpHmdObj;
    PLAYER_HIT PlayerHit;
    float w_mat[4][4];
    float l_mat[4][4];
    float i_mat[4][4];
    unsigned int Ret = 0;
    unsigned int Wk;

    sceVu0CopyVector(PlayerHit.P, lpMdlMng->Pos);
    PlayerHit.H = lpMdlMng->HitHigh;
    PlayerHit.R = lpMdlMng->HitSize;
    PlayerHit.Through = 0;
    if (lpMdlMng->Flags & 0x10)
        PlayerHit.Through |= 1;
    if (lpMdlMng->Flags & 0x20)
        PlayerHit.Through |= 2;

    gHitMdlMng = NULL;

    for (i = 0; i < 144; i++, lpMapMdlMng++) {
        if (!lpMapMdlMng->bUse)
            continue;
        if (!lpMapMdlMng->lpMdlData->lpHmdHead)
            continue;
        if (lpMapMdlMng->HitOff)
            continue;
        if ((unsigned int)lpMapMdlMng == (unsigned int)lpMdlMng)
            continue;

        MAKE_MATRIX(w_mat, lpMapMdlMng->Pos, lpMapMdlMng->Ang, lpMapMdlMng->Scl);
        Wk = 0;

        lpHmdHead = lpMapMdlMng->lpMdlData->lpHmdHead;
        lpHmdObj = lpHmdHead->pObject;
        for (j = 0; j < lpHmdHead->ObjNum; j++, lpHmdObj++) {
            if (lpHmdObj->pList) {
                MAKE_MATRIX(l_mat, (float *)&lpHmdObj->Position, (float *)&lpHmdObj->Angle,
                            (float *)&lpHmdObj->Scale);
                sceVu0MulMatrix(l_mat, w_mat, l_mat);

                sceVu0InversMatrix(i_mat, l_mat);

                sceVu0ApplyMatrix(PlayerHit.P, i_mat, PlayerHit.P);

                Wk |= CheckHitHmdPrimList(lpHmdObj->pList, lpHmdObj->pVertex, lpHmdObj->pNormal,
                                          lpHmdObj->pColor, &PlayerHit);

                sceVu0ApplyMatrix(PlayerHit.P, l_mat, PlayerHit.P);
            }
        }
        if (Wk & 1)
            gHitMdlMng = lpMapMdlMng;
        if (lpMapMdlMng->bErase)
            Wk &= ~0x1000;
        Ret |= Wk;
    }

    if (Ret & 1)
        lpMdlMng->Pos[1] = PlayerHit.P[1];

    if (Ret & 0x10000) {
        lpMdlMng->Pos[0] = PlayerHit.P[0];
        lpMdlMng->Pos[2] = PlayerHit.P[2];
    }

    return Ret;
}

unsigned int CheckHitHmdPrimList(struct _HMD_PRIMLIST_ST *lpHmdPrimList,
                                 struct _HMD_VECTOR_ST *lpVertex, struct _HMD_VECTOR_ST *lpNormal,
                                 struct _HMD_COLOR_ST *lpColorTop, PLAYER_HIT *lpPlayerHit)
{
    unsigned int Ret = 0;
    struct _HMD_PRIM_ST *lpHmdPrim;
    int i;
    struct __fshit_polygon_st MapHit;
    struct _HMD_COLOR_ST *lpColor;

    if (lpHmdPrimList->Box.Max.x >= lpPlayerHit->P[0] - lpPlayerHit->R &&
        lpHmdPrimList->Box.Min.x <= lpPlayerHit->P[0] + lpPlayerHit->R &&
        lpHmdPrimList->Box.Max.z >= lpPlayerHit->P[2] - lpPlayerHit->R &&
        lpHmdPrimList->Box.Min.z <= lpPlayerHit->P[2] + lpPlayerHit->R &&
        lpHmdPrimList->Box.Max.y >= lpPlayerHit->P[1] - lpPlayerHit->H &&
        lpHmdPrimList->Box.Min.y <= lpPlayerHit->P[1]) {
        lpHmdPrim = (struct _HMD_PRIM_ST *)(lpHmdPrimList + 1);

        for (i = 0; i < lpHmdPrimList->PrimNum; i++, lpHmdPrim++) {
            lpColor = &lpColorTop[lpHmdPrim->ColorID];

            if (lpColor->b == 100)
                continue;

            if (lpPlayerHit->Through & 1) {
                if (lpColor->b == 150)
                    continue;
            } else {
                if (lpColor->b == 50)
                    continue;
            }

            if ((lpPlayerHit->Through & 2) && lpColor->g == 0)
                continue;

            sceVu0CopyVector(MapHit.P1,
                             (float *)((unsigned int)lpVertex + lpHmdPrim->Node[0].VertexID * 16));
            sceVu0CopyVector(MapHit.P2,
                             (float *)((unsigned int)lpVertex + lpHmdPrim->Node[1].VertexID * 16));
            sceVu0CopyVector(MapHit.P3,
                             (float *)((unsigned int)lpVertex + lpHmdPrim->Node[2].VertexID * 16));
            sceVu0CopyVector(MapHit.N,
                             (float *)((unsigned int)lpNormal + lpHmdPrim->NormalID * 16));
            sceVu0SubVector(MapHit.V12, MapHit.P2, MapHit.P1);
            sceVu0SubVector(MapHit.V13, MapHit.P3, MapHit.P1);

            if (lpColor->r == 0) {
                ScalePolygon(MapHit.P1, MapHit.P2, MapHit.P3, MapHit.P1, MapHit.P2, MapHit.P3);
                Ret |= CheckHitFloor(&MapHit, lpPlayerHit, lpColor->g);
            } else {
                if (lpColor->g == 0) {
                    Ret |= CheckHitWall(&MapHit, lpPlayerHit, lpColor->r);
                }
            }
        }

        if (lpHmdPrimList->pChild)
            Ret |= CheckHitHmdPrimList(lpHmdPrimList->pChild, lpVertex, lpNormal, lpColorTop,
                                       lpPlayerHit);
    }
    if (lpHmdPrimList->pSibling)
        Ret |= CheckHitHmdPrimList(lpHmdPrimList->pSibling, lpVertex, lpNormal, lpColorTop,
                                   lpPlayerHit);
    return Ret;
}

static unsigned int CheckHitWall(struct __fshit_polygon_st *lpMapHit, PLAYER_HIT *lpPlayerHit,
                                 unsigned char Mode)
{
    float Edge[3][2];
    float Vec[3][2];
    float tt;
    float pos[3][3];
    float dist2[3];
    float Dist[3];
    int near;
    int i;

    if ((lpMapHit->P1[1] >= lpPlayerHit->P[1] && lpMapHit->P2[1] >= lpPlayerHit->P[1] &&
         lpMapHit->P3[1] >= lpPlayerHit->P[1]) ||
        (lpMapHit->P1[1] <= lpPlayerHit->P[1] - lpPlayerHit->H &&
         lpMapHit->P2[1] <= lpPlayerHit->P[1] - lpPlayerHit->H &&
         lpMapHit->P3[1] <= lpPlayerHit->P[1] - lpPlayerHit->H)) {
        return 0;
    }

    Edge[0][0] = lpMapHit->P2[0] - lpMapHit->P1[0];
    Edge[0][1] = lpMapHit->P2[2] - lpMapHit->P1[2];
    Edge[1][0] = lpMapHit->P3[0] - lpMapHit->P2[0];
    Edge[1][1] = lpMapHit->P3[2] - lpMapHit->P2[2];
    Edge[2][0] = lpMapHit->P1[0] - lpMapHit->P3[0];
    Edge[2][1] = lpMapHit->P1[2] - lpMapHit->P3[2];
    Vec[0][0] = lpPlayerHit->P[0] - lpMapHit->P1[0];
    Vec[0][1] = lpPlayerHit->P[2] - lpMapHit->P1[2];
    Vec[1][0] = lpPlayerHit->P[0] - lpMapHit->P2[0];
    Vec[1][1] = lpPlayerHit->P[2] - lpMapHit->P2[2];
    Vec[2][0] = lpPlayerHit->P[0] - lpMapHit->P3[0];
    Vec[2][1] = lpPlayerHit->P[2] - lpMapHit->P3[2];

    if (Edge[0][0] != 0.0f || Edge[0][1] != 0.0f) {
        tt = (Vec[0][0] * Edge[0][0] + Vec[0][1] * Edge[0][1]) /
             (Edge[0][0] * Edge[0][0] + Edge[0][1] * Edge[0][1]);
        if (tt < 0.0f)
            tt = 0.0f;
        else if (tt > 1.0f)
            tt = 1.0f;
    } else {
        tt = 0.0f;
    }
    pos[0][0] = lpMapHit->P1[0] + Edge[0][0] * tt;
    pos[0][2] = lpMapHit->P1[2] + Edge[0][1] * tt;
    pos[0][1] = lpMapHit->P1[1] + tt * (lpMapHit->P2[1] - lpMapHit->P1[1]);

    if (Edge[1][0] != 0.0f || Edge[1][1] != 0.0f) {
        tt = (Vec[1][0] * Edge[1][0] + Vec[1][1] * Edge[1][1]) /
             (Edge[1][0] * Edge[1][0] + Edge[1][1] * Edge[1][1]);
        if (tt < 0.0f)
            tt = 0.0f;
        else if (tt > 1.0f)
            tt = 1.0f;
    } else {
        tt = 0.0f;
    }
    pos[1][0] = lpMapHit->P2[0] + Edge[1][0] * tt;
    pos[1][2] = lpMapHit->P2[2] + Edge[1][1] * tt;
    pos[1][1] = lpMapHit->P2[1] + tt * (lpMapHit->P3[1] - lpMapHit->P2[1]);

    if (Edge[2][0] != 0.0f || Edge[2][1] != 0.0f) {
        tt = (Vec[2][0] * Edge[2][0] + Vec[2][1] * Edge[2][1]) /
             (Edge[2][0] * Edge[2][0] + Edge[2][1] * Edge[2][1]);
        if (tt < 0.0f)
            tt = 0.0f;
        else if (tt > 1.0f)
            tt = 1.0f;
    } else {
        tt = 0.0f;
    }
    pos[2][0] = lpMapHit->P3[0] + Edge[2][0] * tt;
    pos[2][2] = lpMapHit->P3[2] + Edge[2][1] * tt;
    pos[2][1] = lpMapHit->P3[1] + tt * (lpMapHit->P1[1] - lpMapHit->P3[1]);

    tt = 0.99f * (lpPlayerHit->R * lpPlayerHit->R);
    near = -1;
    for (i = 0; i < 3; i++) {
        Dist[0] = pos[i][0] - lpPlayerHit->P[0];
        Dist[2] = pos[i][2] - lpPlayerHit->P[2];
        dist2[i] = Dist[0] * Dist[0] + Dist[2] * Dist[2];
        if (tt > dist2[i]) {
            tt = dist2[i];
            near = i;
        }
    }
    if (near == -1)
        return 0;

    if (dist2[near] != 0.0f) {
        switch (Mode) {
        case 200:
            return 0x100000;
        case 249:
            return 0x200000;
        case 250:
            return 0x400000;
        }
        Dist[0] = lpPlayerHit->P[0] - pos[near][0];
        Dist[1] = lpPlayerHit->P[1] - pos[near][1];
        Dist[2] = lpPlayerHit->P[2] - pos[near][2];

        if (Dist[1] > 0.0f) {
            Dist[1] = sqrtf(dist2[near]);
            lpPlayerHit->P[0] += Dist[0] * (lpPlayerHit->R - Dist[1]) / Dist[1];
            lpPlayerHit->P[2] += Dist[2] * (lpPlayerHit->R - Dist[1]) / Dist[1];
        } else {
            tt = sqrtf(dist2[near]);
            lpPlayerHit->P[0] += Dist[0] * (lpPlayerHit->R - tt) / tt;
            lpPlayerHit->P[2] += Dist[2] * (lpPlayerHit->R - tt) / tt;
        }
        return 0x10000;
    }

    return 0;
}

static unsigned int CheckHitFloor(struct __fshit_polygon_st *lpMapHit, PLAYER_HIT *lpPlayerHit,
                                  unsigned char Mode)
{
    float Edge[3][2];
    float Vec[3][2];
    float h;
    unsigned int Ret;

    Edge[0][0] = lpMapHit->P2[0] - lpMapHit->P1[0];
    Edge[0][1] = lpMapHit->P2[2] - lpMapHit->P1[2];
    Edge[1][0] = lpMapHit->P3[0] - lpMapHit->P2[0];
    Edge[1][1] = lpMapHit->P3[2] - lpMapHit->P2[2];
    Edge[2][0] = lpMapHit->P1[0] - lpMapHit->P3[0];
    Edge[2][1] = lpMapHit->P1[2] - lpMapHit->P3[2];

    if ((Edge[0][0] == 0.0f && Edge[0][1] == 0.0f) || (Edge[1][0] == 0.0f && Edge[1][1] == 0.0f) ||
        (Edge[2][0] == 0.0f && Edge[2][1] == 0.0f)) {
        return 0;
    }

    Vec[0][0] = lpPlayerHit->P[0] - lpMapHit->P1[0];
    Vec[0][1] = lpPlayerHit->P[2] - lpMapHit->P1[2];
    Vec[1][0] = lpPlayerHit->P[0] - lpMapHit->P2[0];
    Vec[1][1] = lpPlayerHit->P[2] - lpMapHit->P2[2];
    Vec[2][0] = lpPlayerHit->P[0] - lpMapHit->P3[0];
    Vec[2][1] = lpPlayerHit->P[2] - lpMapHit->P3[2];

    if ((Edge[0][0] * Vec[0][1] - Edge[0][1] * Vec[0][0]) *
                (Edge[0][1] * Edge[2][0] - Edge[0][0] * Edge[2][1]) >=
            0.0f &&
        (Edge[1][0] * Vec[1][1] - Edge[1][1] * Vec[1][0]) *
                (Edge[1][1] * Edge[0][0] - Edge[1][0] * Edge[0][1]) >=
            0.0f &&
        (Edge[2][0] * Vec[2][1] - Edge[2][1] * Vec[2][0]) *
                (Edge[2][1] * Edge[1][0] - Edge[2][0] * Edge[1][1]) >=
            0.0f &&
        (Edge[0][1] * Edge[2][0] - Edge[0][0] * Edge[2][1]) != 0.0f) {
        h = lpMapHit->P1[1] + ((lpMapHit->P2[1] - lpMapHit->P1[1]) *
                                   (Vec[0][1] * Edge[2][0] - Vec[0][0] * Edge[2][1]) +
                               (lpMapHit->P3[1] - lpMapHit->P1[1]) *
                                   (Edge[0][0] * Vec[0][1] - Edge[0][1] * Vec[0][0])) /
                                  (Edge[0][1] * Edge[2][0] - Edge[0][0] * Edge[2][1]);

        if (h <= lpPlayerHit->P[1] && h >= lpPlayerHit->P[1] - lpPlayerHit->H) {
            Ret = 0;
            switch (Mode) {
            case 200:
                return 0x1000;
            case 201:
                return 0x2000;
            case 202:
                return 0x4000;
            case 203:
                return 0x8000;

            case 204:
                Ret = 2;
                break;
            case 205:
                Ret = 4;
                break;
            case 206:
                Ret = 8;
                break;
            case 207:
                Ret = 16;
                break;
            case 208:
                Ret = 32;
                break;
            case 210:
                Ret = 64;
                break;
            case 220:
                Ret = 128;
                break;
            case 230:
                Ret = 256;
                break;
            }

            lpPlayerHit->P[1] = h;
            return Ret | 1;
        }
    }
    return 0;
}

void InitHitLine(void)
{
    gHitLine.Use = 0;
}

float CheckHitMapLineGetNormal(float (*lpPos)[4], float (*lpVec)[4], HIT_RESULT *lpHitResult)
{
    float Ret;

    memset(lpHitResult, 0, sizeof(HIT_RESULT));

    gHitLine.Use = 1;
    gHitLine.lpHitResult = lpHitResult;
    Ret = CheckHitMapLine(lpPos, lpVec);
    gHitLine.Use = 0;

    return Ret;
}

float CheckHitMapLine(float (*lpPos)[4], float (*lpVec)[4])
{
    int i;
    int j;
    struct _mdlmng *lpMapMdlMng = MdlMng;
    struct _HMD_HEAD_ST *lpHmdHead;
    struct _HMD_OBJECT_ST *lpHmdObj;
    float WkPos[4];
    struct __fshit_line_st LineHit;
    struct _HMD_BOX_ST LineBox;
    float w_mat[4][4];
    float l_mat[4][4];
    float i_mat[4][4];
    float Rate;
    float Ret = 1.0f;
    struct _HMD_COLOR_ST *lpColor;
    float Normal[4];

    sceVu0AddVector(WkPos, *lpPos, *lpVec);

    for (i = 0; i < 144; i++, lpMapMdlMng++) {
        if (!lpMapMdlMng->bUse)
            continue;
        if (!lpMapMdlMng->lpMdlData->lpHmdHead)
            continue;

        if (i >= 48 && lpMapMdlMng->HitOff)
            continue;

        MAKE_MATRIX(w_mat, lpMapMdlMng->Pos, lpMapMdlMng->Ang, lpMapMdlMng->Scl);

        lpHmdHead = lpMapMdlMng->lpMdlData->lpHmdHead;
        lpHmdObj = lpHmdHead->pObject;
        for (j = 0; j < lpHmdHead->ObjNum; j++, lpHmdObj++) {
            if (lpHmdObj->pList) {
                MAKE_MATRIX(l_mat, (float *)&lpHmdObj->Position, (float *)&lpHmdObj->Angle,
                            (float *)&lpHmdObj->Scale);
                sceVu0MulMatrix(l_mat, w_mat, l_mat);

                sceVu0InversMatrix(i_mat, l_mat);

                sceVu0ApplyMatrix(LineHit.P, i_mat, *lpPos);
                sceVu0ApplyMatrix(LineHit.V, i_mat, WkPos);
                if (LineHit.P[0] < LineHit.V[0]) {
                    LineBox.Min.x = LineHit.P[0];
                    LineBox.Max.x = LineHit.V[0];
                } else {
                    LineBox.Min.x = LineHit.V[0];
                    LineBox.Max.x = LineHit.P[0];
                }
                if (LineHit.P[1] < LineHit.V[1]) {
                    LineBox.Min.y = LineHit.P[1];
                    LineBox.Max.y = LineHit.V[1];
                } else {
                    LineBox.Min.y = LineHit.V[1];
                    LineBox.Max.y = LineHit.P[1];
                }
                if (LineHit.P[2] < LineHit.V[2]) {
                    LineBox.Min.z = LineHit.P[2];
                    LineBox.Max.z = LineHit.V[2];
                } else {
                    LineBox.Min.z = LineHit.V[2];
                    LineBox.Max.z = LineHit.P[2];
                }
                sceVu0SubVector(LineHit.V, LineHit.V, LineHit.P);

                gHitLine.lpHmdPrim = NULL;
                gHitLine.Rate = 1.0f;
                Rate =
                    CheckHitLineHmdPrimList(lpHmdObj->pList, lpHmdObj->pVertex, lpHmdObj->pNormal,
                                            lpHmdObj->pColor, &LineHit, &LineBox);
                if (Rate < Ret) {
                    lpColor = &lpHmdObj->pColor[gHitLine.lpHmdPrim->ColorID];
                    if (lpColor->b != 255 && lpColor->b != 150 && lpColor->b != 50) {
                        if (gHitLine.Use) {
                            sceVu0CopyVector(
                                Normal, (float *)&lpHmdObj->pNormal[gHitLine.lpHmdPrim->NormalID]);
                            Normal[3] = 1.0f;
                            l_mat[3][0] = 0.0f;
                            l_mat[3][1] = 0.0f;
                            l_mat[3][2] = 0.0f;
                            sceVu0ApplyMatrix(Normal, l_mat, Normal);
                            sceVu0Normalize(gHitLine.lpHitResult->Normal, Normal);

                            switch (lpColor->r) {
                            case 200:
                                gHitLine.lpHitResult->Hit = 0x100000;
                                break;
                            case 249:
                                gHitLine.lpHitResult->Hit = 0x200000;
                                break;
                            case 250:
                                gHitLine.lpHitResult->Hit = 0x400000;
                                break;
                            case 255:
                                gHitLine.lpHitResult->Hit = 0x10000;
                                break;
                            default:
                                switch (lpColor->g) {
                                case 200:
                                    gHitLine.lpHitResult->Hit = 0x1000;
                                    break;
                                case 201:
                                    gHitLine.lpHitResult->Hit = 0x2000;
                                    break;
                                case 202:
                                    gHitLine.lpHitResult->Hit = 0x4000;
                                    break;
                                case 203:
                                    gHitLine.lpHitResult->Hit = 0x8000;
                                    break;
                                case 204:
                                    gHitLine.lpHitResult->Hit = 3;
                                    break;
                                case 205:
                                    gHitLine.lpHitResult->Hit = 5;
                                    break;
                                case 206:
                                    gHitLine.lpHitResult->Hit = 9;
                                    break;
                                case 207:
                                    gHitLine.lpHitResult->Hit = 17;
                                    break;
                                case 208:
                                    gHitLine.lpHitResult->Hit = 33;
                                    break;
                                case 210:
                                    gHitLine.lpHitResult->Hit = 65;
                                    break;
                                case 220:
                                    gHitLine.lpHitResult->Hit = 129;
                                    break;
                                case 230:
                                    gHitLine.lpHitResult->Hit = 257;
                                    break;
                                case 255:
                                    gHitLine.lpHitResult->Hit = 1;
                                    break;
                                }
                                break;
                            }
                        }
                        Ret = Rate;
                    }
                }
            }
        }
    }

    return Ret;
}

float CheckHitLineHmdPrimList(struct _HMD_PRIMLIST_ST *lpHmdPrimList,
                              struct _HMD_VECTOR_ST *lpVertex, struct _HMD_VECTOR_ST *lpNormal,
                              struct _HMD_COLOR_ST *lpColorTop, struct __fshit_line_st *lpLineHit,
                              struct _HMD_BOX_ST *lpLineBox)
{
    float Rate;
    float Ret = 1.0f;
    struct _HMD_PRIM_ST *lpHmdPrim;
    int i;
    struct __fshit_polygon_st MapHit;
    struct __fshit_hit_line_st HitReturn __attribute__((aligned(16)));
    struct _HMD_COLOR_ST *lpColor; /* derived name: the optimiser left no trace of the variable */

    if (lpHmdPrimList->Box.Max.x >= lpLineBox->Min.x &&
        lpHmdPrimList->Box.Min.x <= lpLineBox->Max.x &&
        lpHmdPrimList->Box.Max.z >= lpLineBox->Min.z &&
        lpHmdPrimList->Box.Min.z <= lpLineBox->Max.z &&
        lpHmdPrimList->Box.Max.y >= lpLineBox->Min.y &&
        lpHmdPrimList->Box.Min.y <= lpLineBox->Max.y) {
        lpHmdPrim = (struct _HMD_PRIM_ST *)(lpHmdPrimList + 1);

        for (i = 0; i < lpHmdPrimList->PrimNum; i++, lpHmdPrim++) {
            lpColor = &lpColorTop[lpHmdPrim->ColorID];

            if (lpColor->g == 200 || lpColor->g == 201 || lpColor->g == 202 || lpColor->g == 203)
                continue;

            sceVu0CopyVector(MapHit.P1,
                             (float *)((unsigned int)lpVertex + lpHmdPrim->Node[0].VertexID * 16));
            sceVu0CopyVector(MapHit.P2,
                             (float *)((unsigned int)lpVertex + lpHmdPrim->Node[1].VertexID * 16));
            sceVu0CopyVector(MapHit.P3,
                             (float *)((unsigned int)lpVertex + lpHmdPrim->Node[2].VertexID * 16));
            sceVu0CopyVector(MapHit.N,
                             (float *)((unsigned int)lpNormal + lpHmdPrim->NormalID * 16));
            sceVu0SubVector(MapHit.V12, MapHit.P2, MapHit.P1);
            sceVu0SubVector(MapHit.V13, MapHit.P3, MapHit.P1);

            if (fsHit_GetHitPolygonLine(&MapHit, lpLineHit, &HitReturn) == 1) {
                if (HitReturn.t1 < Ret)
                    Ret = HitReturn.t1;
                if (HitReturn.t1 < gHitLine.Rate) {
                    gHitLine.lpHmdPrim = lpHmdPrim;
                    gHitLine.Rate = Ret;
                }
            }
        }

        if (lpHmdPrimList->pChild) {
            Rate = CheckHitLineHmdPrimList(lpHmdPrimList->pChild, lpVertex, lpNormal, lpColorTop,
                                           lpLineHit, lpLineBox);
            if (Rate < Ret)
                Ret = Rate;
        }
    }

    if (lpHmdPrimList->pSibling) {
        Rate = CheckHitLineHmdPrimList(lpHmdPrimList->pSibling, lpVertex, lpNormal, lpColorTop,
                                       lpLineHit, lpLineBox);
        if (Rate < Ret)
            Ret = Rate;
    }

    return Ret;
}

void DrawHmdModel(struct _mdlmng *lpMdlMng, unsigned int Mode)
{
    int i;
    struct _HMD_HEAD_ST *lpHmdHead;
    struct _HMD_OBJECT_ST *lpHmdObj;
    float w_mat[4][4];
    float l_mat[4][4];
    unsigned int *lpPacket = lpMdlPacketMem;

    if (!lpMdlMng->bUse)
        return;
    if (!lpMdlMng->lpMdlData->lpHmdHead)
        return;

    MAKE_MATRIX(w_mat, lpMdlMng->Pos, lpMdlMng->Ang, lpMdlMng->Scl);
    sceVu0MulMatrix(w_mat, lpDrawMng->wsMat, w_mat);

    lpHmdHead = lpMdlMng->lpMdlData->lpHmdHead;
    lpHmdObj = lpHmdHead->pObject;
    for (i = 0; i < lpHmdHead->ObjNum; i++, lpHmdObj++) {
        if (lpHmdObj->pList) {
            MAKE_MATRIX(l_mat, (float *)&lpHmdObj->Position, (float *)&lpHmdObj->Angle,
                        (float *)&lpHmdObj->Scale);
            sceVu0MulMatrix(l_mat, w_mat, l_mat);

            lpPacket = DrawHmdPrimListDirect(lpHmdObj->pList, lpHmdObj, l_mat, lpPacket, Mode);
        }
    }

    lpMdlPacketMem = lpPacket;
}

unsigned int *DrawHmdPrimListDirect(struct _HMD_PRIMLIST_ST *lpHmdPrimList,
                                    struct _HMD_OBJECT_ST *lpHmdObj, float (*ls_mat)[4],
                                    unsigned int *lpPacket, unsigned int Mode)
{
    struct _HMD_PRIM_ST *lpHmdPrim = (struct _HMD_PRIM_ST *)(lpHmdPrimList + 1);
    int i;
    struct _HMD_COLOR_ST *lpColor;
    int Vertex0[4];
    int Vertex1[4];
    int Vertex2[4];
    int Color[4];
    float SVertex0[4];
    float SVertex1[4];
    float SVertex2[4];

    for (i = 0; i < lpHmdPrimList->PrimNum; i++, lpHmdPrim++) {
        lpColor = &lpHmdObj->pColor[lpHmdPrim->ColorID];

        if (lpColor->r == 0) {
            ScalePolygon(SVertex0, SVertex1, SVertex2,
                         (float *)&lpHmdObj->pVertex[lpHmdPrim->Node[0].VertexID],
                         (float *)&lpHmdObj->pVertex[lpHmdPrim->Node[1].VertexID],
                         (float *)&lpHmdObj->pVertex[lpHmdPrim->Node[2].VertexID]);
            SVertex0[3] = 1.0f;
            SVertex1[3] = 1.0f;
            SVertex2[3] = 1.0f;

            sceVu0RotTransPers(Vertex0, ls_mat, SVertex0, 0);
            sceVu0RotTransPers(Vertex1, ls_mat, SVertex1, 0);
            sceVu0RotTransPers(Vertex2, ls_mat, SVertex2, 0);
        } else {
            sceVu0RotTransPers(Vertex0, ls_mat,
                               (float *)&lpHmdObj->pVertex[lpHmdPrim->Node[0].VertexID], 0);
            sceVu0RotTransPers(Vertex1, ls_mat,
                               (float *)&lpHmdObj->pVertex[lpHmdPrim->Node[1].VertexID], 0);
            sceVu0RotTransPers(Vertex2, ls_mat,
                               (float *)&lpHmdObj->pVertex[lpHmdPrim->Node[2].VertexID], 0);
        }

        if (Vertex0[0] >= 0 && Vertex0[0] < 0x10000 && Vertex0[1] >= 0 && Vertex0[1] < 0x10000 &&
            Vertex0[2] >= 0 && Vertex0[1] < 0x1000000 && Vertex1[0] >= 0 && Vertex1[0] < 0x10000 &&
            Vertex1[1] >= 0 && Vertex1[1] < 0x10000 && Vertex1[2] >= 0 && Vertex1[1] < 0x1000000 &&
            Vertex2[0] >= 0 && Vertex2[0] < 0x10000 && Vertex2[1] >= 0 && Vertex2[1] < 0x10000 &&
            Vertex2[2] >= 0 && Vertex2[1] < 0x1000000) {
            Color[0] = lpColor->r;
            Color[1] = lpColor->g;
            Color[2] = lpColor->b;
            Color[3] = lpColor->a;

            lpPacket = MakePolygonPacket(&Vertex0, &Vertex1, &Vertex2, &Color, lpPacket, Mode);
        }
    }

    if (lpHmdPrimList->pChild)
        lpPacket = DrawHmdPrimListDirect(lpHmdPrimList->pChild, lpHmdObj, ls_mat, lpPacket, Mode);

    if (lpHmdPrimList->pSibling)
        lpPacket = DrawHmdPrimListDirect(lpHmdPrimList->pSibling, lpHmdObj, ls_mat, lpPacket, Mode);

    return lpPacket;
}

static unsigned int *MakePolygonPacket(int (*lpVertex0)[4], int (*lpVertex1)[4],
                                       int (*lpVertex2)[4], int (*lpColor)[4],
                                       unsigned int *lpPacket, unsigned int Mode)
{
    unsigned int qwc = 8;

    if (Mode == 2)
        qwc = 9;

    *lpPacket++ = 0x10000000 | qwc;
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = 0x50000000 | qwc;

    *lpPacket++ = 1;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0x70000;
    *((unsigned long *)lpPacket)++ = 0x47;

    *lpPacket++ = 1;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 0x41;
    *lpPacket++ = 0;

    *((u_long128 *)lpPacket)++ = *(u_long128 *)lpColor;

    if (Mode == 2) {
        *lpPacket++ = 0x8004;
        *lpPacket++ = 0x10054000;
    } else {
        *lpPacket++ = 0x8003;
        *lpPacket++ = 0x1005c000;
    }
    *lpPacket++ = 4;
    *lpPacket++ = 0;

    *((u_long128 *)lpPacket)++ = *(u_long128 *)lpVertex0;
    *((u_long128 *)lpPacket)++ = *(u_long128 *)lpVertex1;
    *((u_long128 *)lpPacket)++ = *(u_long128 *)lpVertex2;
    if (Mode == 2)
        *((u_long128 *)lpPacket)++ = *(u_long128 *)lpVertex0;

    return lpPacket;
}
