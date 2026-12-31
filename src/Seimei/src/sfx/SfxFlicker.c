#include "SfxFlicker.h"
#include "DrawMng.h"
#include "MathUtil.h"
#include "SfxCommon.h"
#include "SfxDraw.h"
#include "StaticList.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/string.h"

/* derived names */
#define SFXFLICKER_NONE 0xFFFF
#define SFX_PI 3.1415927f
#define DEG_TO_RAD(deg) (0.01745f * (float)(deg))
#define CIRCLE_DIV 8                    /* the corners of the circle */
#define CIRCLE_VERTS (CIRCLE_DIV + 1)   /* and its centre */
#define CIRCLE_INDICES (CIRCLE_DIV + 2) /* the fan closes on its first corner */
#define MESH_COLS 10
#define MESH_ROWS 20
#define MESH_VERTS (MESH_COLS * MESH_ROWS)
#define MESH_STEP 10 /* the side of one cell */
#define MESH_INDICES ((MESH_ROWS - 1) * MESH_COLS * 2)

/* derived names */
enum {
    SFXFLICKER_RECT_2D,
    SFXFLICKER_CIRCLE_2D,
    SFXFLICKER_RECT_3D,
    SFXFLICKER_CIRCLE_3D,
    SFXFLICKER_CIRCLE_3D_YAXIS
};

struct FLICKER_OBJ_ST_ {
    float pos_x;         /* 0 */
    float pos_y;         /* 4 */
    float pos_z;         /* 8 */
    float scale;         /* 12 */
    float amplitude;     /* 16 */
    float cycle;         /* 20 */
    float time;          /* 24 */
    unsigned short type; /* 28 */

    struct {
        unsigned short unused : 8;
    } flag; /* 30 */

    unsigned char dmy[1]; /* 31 */
};

struct MODEL_VERTEX_ST_ {
    sceVu0FVECTOR pos; /* 0 */

    union {
        sceVu0FVECTOR uv;
        sceVu0FVECTOR st;
    }; /* 16 */

    unsigned int color; /* 32 */
};

/* derived: the line table gives each expansion one source line */
#define SFX_SCALE_MATRIX(mrx, scale)                                                               \
    {                                                                                              \
        sceVu0UnitMatrix(mrx);                                                                     \
        (mrx)[0][0] = scale;                                                                       \
        (mrx)[1][1] = scale;                                                                       \
        (mrx)[2][2] = scale;                                                                       \
    }

static int _DrawFanCircle_2D(struct FLICKER_OBJ_ST_ *pFlicker_);
static int _DrawFanCircle_3D(struct FLICKER_OBJ_ST_ *pFlicker_);
static int _DrawFanCircle_3D_YAxis(struct FLICKER_OBJ_ST_ *pFlicker_);
static int _DrawRectMesh_2D(struct FLICKER_OBJ_ST_ *pFlicker_);
static int _DrawRectMesh_3D(struct FLICKER_OBJ_ST_ *pFlicker_);

static char s_data_buff[1024];
static struct MODEL_VERTEX_ST_ s_aCircleVertices[CIRCLE_VERTS];
static unsigned short s_aCircleIndices[CIRCLE_INDICES];
static void *s_pObjList = 0;
/* The link removed this one: that it had an initialiser is read from .debug, the value is not in the image
   (docs/FINISHING.md, F19). */
static float s_zoffset = 0.0f;

int SfxFlicker_Initialize(void)
{
    unsigned short i;

    s_pObjList = SList_Init(s_data_buff, sizeof(s_data_buff), sizeof(struct FLICKER_OBJ_ST_));

    /* The circle: its centre, then the corners. */
    sceVu0CopyVector(s_aCircleVertices[0].pos, VW);
    s_aCircleVertices[0].st[0] = 0.5f;
    s_aCircleVertices[0].st[1] = 0.5f;
    s_aCircleVertices[0].st[2] = 1.0f;
    s_aCircleVertices[0].st[3] = 0.0f;
    s_aCircleVertices[0].color = 0x80808080;

    for (i = 0; i < CIRCLE_DIV; i++) {
        s_aCircleVertices[i + 1].pos[0] = cosf(2.0f * SFX_PI / CIRCLE_DIV * i);
        s_aCircleVertices[i + 1].pos[1] = sinf(2.0f * SFX_PI / CIRCLE_DIV * i);
        s_aCircleVertices[i + 1].pos[2] = 0.0f;
        s_aCircleVertices[i + 1].pos[3] = 1.0f;

        s_aCircleVertices[i + 1].st[0] = 0.5f + 0.496f * cosf(2.0f * SFX_PI / CIRCLE_DIV * i);
        s_aCircleVertices[i + 1].st[1] = 0.5f + 0.496f * sinf(2.0f * SFX_PI / CIRCLE_DIV * i);
        s_aCircleVertices[i + 1].st[2] = 1.0f;
        s_aCircleVertices[i + 1].st[3] = 0.0f;

        s_aCircleVertices[i + 1].color = 0x80808000;
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        s_aCircleIndices[i] = i;
    }
    s_aCircleIndices[i] = 1;

    return 1;
}

int SfxFlicker_Action(unsigned short hFlicker_, float sec_)
{
    struct FLICKER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hFlicker_);

    if (!pObj) {
        return 0;
    }

    pObj->time += sec_;

    return 1;
}

int SfxFlicker_Draw(unsigned short hFlicker_)
{
    struct FLICKER_OBJ_ST_ *pObj;

    pObj = SList_GetElemPtr(s_pObjList, hFlicker_);
    switch (pObj->type) {
    case SFXFLICKER_RECT_2D:
        _DrawRectMesh_2D(pObj);
        break;
    case SFXFLICKER_CIRCLE_2D:
        _DrawFanCircle_2D(pObj);
        break;
    case SFXFLICKER_RECT_3D:
        _DrawRectMesh_3D(pObj);
        break;
    case SFXFLICKER_CIRCLE_3D:
        _DrawFanCircle_3D(pObj);
        break;
    case SFXFLICKER_CIRCLE_3D_YAXIS:
        _DrawFanCircle_3D_YAxis(pObj);
        break;
    }

    return 1;
}

unsigned short SfxFlicker_Create(unsigned short type_)
{
    unsigned short hElem = SList_PushFront(s_pObjList, 0);
    struct FLICKER_OBJ_ST_ *pObj;

    if (hElem == SFXFLICKER_NONE) {
        return SFXFLICKER_NONE;
    }

    pObj = SList_GetElemPtr(s_pObjList, hElem);
    memset(pObj, 0, sizeof(struct FLICKER_OBJ_ST_));

    pObj->pos_x = 256.0f;
    pObj->pos_y = 224.0f;
    pObj->pos_z = 0.0f;
    pObj->scale = 1.0f;
    pObj->amplitude = 0.5f;
    pObj->cycle = 1.0f;
    pObj->type = type_;

    return hElem;
}

int SfxFlicker_Delete(unsigned short hFlicker_)
{
    return SList_Delete(s_pObjList, hFlicker_);
}

static int _DrawFanCircle_2D(struct FLICKER_OBJ_ST_ *pFlicker_)
{
    sceVu0FVECTOR aPos[CIRCLE_VERTS];
    sceVu0FVECTOR aST[CIRCLE_VERTS];
    int i;

    for (i = 0; i < CIRCLE_VERTS; i++) {
        sceVu0CopyVector(aPos[i], s_aCircleVertices[i].pos);
        sceVu0CopyVector(aST[i], s_aCircleVertices[i].st);

        sceVu0ScaleVector(aPos[i], aPos[i], 0.5f * pFlicker_->scale);

        aPos[i][0] += pFlicker_->pos_x;
        aPos[i][1] += pFlicker_->pos_y;
        aPos[i][2] += pFlicker_->pos_z;
    }

    {
        int i;

        for (i = 0; i < CIRCLE_VERTS; i++) {
            float ang = 2.0f * SFX_PI * aST[i][1]; /* derived name */

            aPos[i][0] += pFlicker_->amplitude * sinf(2.0f * ang + DEG_TO_RAD(pFlicker_->time));
        }
    }

    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        sceVu0FVECTOR rect;
        float radius = pFlicker_->scale;

        rect[0] = pFlicker_->pos_x - radius;
        rect[1] = pFlicker_->pos_y - radius;
        rect[2] = pFlicker_->pos_x + radius;
        rect[3] = pFlicker_->pos_y + radius;
        SfxDraw_SetPrimitiveType(5);
        SfxDraw_SetTexture_FrameBuff(8, 8, &rect);
        SfxDraw_DrawIndexedPrimitive(aPos, aST, s_aCircleIndices, CIRCLE_INDICES);
        SfxDraw_SetRenderStateBlock(sb);
    }

    return 1;
}

static int _DrawFanCircle_3D(struct FLICKER_OBJ_ST_ *pFlicker_)
{
    sceVu0FVECTOR aPos[CIRCLE_VERTS];
    sceVu0FVECTOR aST[CIRCLE_VERTS];
    unsigned int aColor[CIRCLE_VERTS];
    sceVu0FVECTOR bound_rect = {512.0f, 448.0f, 0.0f, 0.0f};
    sceVu0FMATRIX mTrn;
    int i;

    {
        sceVu0FMATRIX mRot;
        sceVu0FMATRIX mScl;
        sceVu0FVECTOR vDir;
        sceVu0FVECTOR vPos = {pFlicker_->pos_x, pFlicker_->pos_y, pFlicker_->pos_z, 1.0f};

        sceVu0SubVector(vDir, lpDrawMng->camPos, vPos);
        sceVu0Normalize(vDir, vDir);
        SfxCalc_MakeMatrixFromDir(mRot, vDir);
        sceVu0CopyVector(mRot[3], vPos);
        SFX_SCALE_MATRIX(mScl, pFlicker_->scale);
        SFX_MUL_MATRIX(mTrn, mRot, mScl);
        SFX_MUL_MATRIX(mTrn, lpDrawMng->wsMat, mTrn);
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        sceVu0ApplyMatrix(aPos[i], mTrn, s_aCircleVertices[i].pos);
        sceVu0ScaleVector(aPos[i], aPos[i], 1.0f / aPos[i][3]);
        aPos[i][0] = (int)(256.0f + (aPos[i][0] - 2048.0f));
        aPos[i][1] = (int)(224.0f + (aPos[i][1] - 2048.0f));

        if (bound_rect[0] < aPos[i][0]) {
            bound_rect[0] = aPos[i][0];
        }
        if (bound_rect[1] < aPos[i][1]) {
            bound_rect[1] = aPos[i][1];
        }
        if (aPos[i][2] < bound_rect[2]) {
            bound_rect[2] = aPos[i][2];
        }
        if (aPos[i][3] < bound_rect[3]) {
            bound_rect[3] = aPos[i][3];
        }
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        aST[i][0] = (aPos[i][0] - bound_rect[0]) / (bound_rect[2] - bound_rect[0]);
        aST[i][1] = (aPos[i][1] - bound_rect[1]) / (bound_rect[3] - bound_rect[1]);
        aST[i][2] = 1.0f;
        aST[i][3] = 0.0f;
    }

    for (i = CIRCLE_VERTS - 1; i >= 0; i--) {
        aColor[i] = s_aCircleVertices[i].color;
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        float x;
        float y;
        float z; /* y, z: derived names */

        x = pFlicker_->amplitude * sinf(2.0f * SFX_PI * pFlicker_->cycle *
                                        (pFlicker_->time + 0.2f * s_aCircleVertices[i].st[1]));
        y = s_aCircleVertices[i].pos[1];
        z = s_aCircleVertices[i].pos[2];

        sceVu0ApplyMatrix(aPos[i], mTrn,
                          (sceVu0FVECTOR){x + s_aCircleVertices[i].pos[0], y, z, 1.0f});
        sceVu0ScaleVector(aPos[i], aPos[i], 1.0f / aPos[i][3]);
        aPos[i][0] = (int)(256.0f + (aPos[i][0] - 2048.0f));
        aPos[i][1] = (int)(224.0f + (aPos[i][1] - 2048.0f));
    }

    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        sceVu0FVECTOR rect;

        sceVu0CopyVector(rect, bound_rect);
        SfxDraw_SetPrimitiveType(5);
        SfxDraw_SetBlendType(0);
        SfxDraw_SetTexture_FrameBuff(8, 8, &rect);
        SfxDraw_UseST(1);
        SfxDraw_DrawIndexedPrimitive2(aPos, aColor, aST, s_aCircleIndices, CIRCLE_INDICES);

        SfxDraw_SetRenderStateBlock(sb);
    }

    return 1;
}

static int _DrawFanCircle_3D_YAxis(struct FLICKER_OBJ_ST_ *pFlicker_)
{
    sceVu0FVECTOR aPos[CIRCLE_VERTS];
    sceVu0FVECTOR aST[CIRCLE_VERTS];
    unsigned int aColor[CIRCLE_VERTS];
    sceVu0FVECTOR bound_rect = {512.0f, 448.0f, 0.0f, 0.0f};
    sceVu0FMATRIX mTrn;
    int i;

    {
        sceVu0FMATRIX mMdl;
        sceVu0FMATRIX mScl;

        sceVu0CopyVector(mMdl[0], VX);
        sceVu0CopyVector(mMdl[1], VZ);
        sceVu0CopyVector(mMdl[2], VY);
        sceVu0ScaleVector(mMdl[2], mMdl[2], -1.0f);
        mMdl[3][0] = pFlicker_->pos_x;
        mMdl[3][1] = pFlicker_->pos_y;
        mMdl[3][2] = pFlicker_->pos_z;
        mMdl[3][3] = 1.0f;

        SFX_SCALE_MATRIX(mScl, pFlicker_->scale);
        SFX_MUL_MATRIX(mTrn, mMdl, mScl);
        SFX_MUL_MATRIX(mTrn, lpDrawMng->wsMat, mTrn);
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        sceVu0ApplyMatrix(aPos[i], mTrn, s_aCircleVertices[i].pos);
        sceVu0ScaleVector(aPos[i], aPos[i], 1.0f / aPos[i][3]);
        aPos[i][0] = (int)(256.0f + (aPos[i][0] - 2048.0f));
        aPos[i][1] = (int)(224.0f + (aPos[i][1] - 2048.0f));

        if (bound_rect[0] < aPos[i][0]) {
            bound_rect[0] = aPos[i][0];
        }
        if (bound_rect[1] < aPos[i][1]) {
            bound_rect[1] = aPos[i][1];
        }
        if (aPos[i][2] < bound_rect[2]) {
            bound_rect[2] = aPos[i][2];
        }
        if (aPos[i][3] < bound_rect[3]) {
            bound_rect[3] = aPos[i][3];
        }
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        aST[i][0] = (aPos[i][0] - bound_rect[0]) / (bound_rect[2] - bound_rect[0]);
        aST[i][1] = (aPos[i][1] - bound_rect[1]) / (bound_rect[3] - bound_rect[1]);
        aST[i][2] = 1.0f;
        aST[i][3] = 0.0f;
    }

    for (i = CIRCLE_VERTS - 1; i >= 0; i--) {
        aColor[i] = s_aCircleVertices[i].color;
    }

    for (i = 0; i < CIRCLE_VERTS; i++) {
        float x;
        float y;
        float z; /* y, z: derived names */

        x = pFlicker_->amplitude * sinf(2.0f * SFX_PI * pFlicker_->cycle *
                                        (pFlicker_->time + 0.2f * s_aCircleVertices[i].st[1]));
        y = s_aCircleVertices[i].pos[1];
        z = s_aCircleVertices[i].pos[2];

        sceVu0ApplyMatrix(aPos[i], mTrn,
                          (sceVu0FVECTOR){x + s_aCircleVertices[i].pos[0], y, z, 1.0f});
        sceVu0ScaleVector(aPos[i], aPos[i], 1.0f / aPos[i][3]);
        aPos[i][0] = (int)(256.0f + (aPos[i][0] - 2048.0f));
        aPos[i][1] = (int)(224.0f + (aPos[i][1] - 2048.0f));
    }

    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        sceVu0FVECTOR rect;

        sceVu0CopyVector(rect, bound_rect);
        SfxDraw_SetPrimitiveType(5);
        SfxDraw_SetBlendType(0);
        SfxDraw_SetTexture_FrameBuff(8, 8, &rect);
        SfxDraw_UseST(1);
        SfxDraw_DrawIndexedPrimitive2(aPos, aColor, aST, s_aCircleIndices, CIRCLE_INDICES);

        SfxDraw_SetRenderStateBlock(sb);
    }

    return 1;
}

static int _DrawRectMesh_2D(struct FLICKER_OBJ_ST_ *pFlicker_)
{
    int i;
    int j;
    sceVu0FVECTOR aVert[MESH_VERTS];
    unsigned short aIndex[MESH_INDICES];
    sceVu0FVECTOR aST[MESH_VERTS];
    unsigned short count = 0;

    for (i = 0; i < MESH_VERTS; i++) {
        aVert[i][0] = pFlicker_->pos_x + i % MESH_COLS * MESH_STEP - 50.0f;
        aVert[i][1] = pFlicker_->pos_y + i / MESH_COLS * MESH_STEP - 100.0f;
        aVert[i][2] = 0.0f;
        aVert[i][3] = 0.0f;

        aST[i][0] = 0.1f * (i % MESH_COLS);
        aST[i][1] = 0.05f * (i / MESH_COLS);
        aST[i][2] = 1.0f;
        aST[i][3] = 0.0f;
    }

    for (i = 0; i < MESH_ROWS - 1; i++) {
        for (j = 0; j < MESH_COLS; j++) {
            aIndex[count++] = i * MESH_COLS + j;
            aIndex[count++] = (i + 1) * MESH_COLS + j;
        }
        aIndex[i * MESH_COLS * 2] += 0x8000;
        aIndex[i * MESH_COLS * 2 + 1] += 0x8000;
    }

    count = pFlicker_->time;
    for (i = 0; i < MESH_VERTS; i++) {
        aVert[i][0] += pFlicker_->amplitude * sinf(DEG_TO_RAD(count));
        count += 10;
    }

    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        sceVu0FVECTOR rect;

        rect[0] = pFlicker_->pos_x - 50.0f;
        rect[1] = pFlicker_->pos_y - 100.0f;
        rect[2] = pFlicker_->pos_x + 50.0f;
        rect[3] = pFlicker_->pos_y + 100.0f;

        SfxDraw_SetPrimitiveType(4);
        SfxDraw_UseTexture(1);
        SfxDraw_SetColor(0x80808040);
        SfxDraw_EnableZTest(0);
        SfxDraw_UseST(1);
        SfxDraw_SetTexture_FrameBuff(8, 8, &rect);
        SfxDraw_DrawIndexedPrimitive(aVert, aST, aIndex, MESH_INDICES);
        SfxDraw_SetRenderStateBlock(sb);
    }

    return 1;
}

static int _DrawRectMesh_3D(struct FLICKER_OBJ_ST_ *pFlicker_)
{
    int i;
    int j;
    sceVu0FVECTOR aVert[MESH_VERTS];
    unsigned short aIndex[MESH_INDICES];
    sceVu0FVECTOR aST[MESH_VERTS];
    unsigned short count = 0;

    for (i = 0; i < MESH_VERTS; i++) {
        aVert[i][0] = pFlicker_->pos_x + i % MESH_COLS * MESH_STEP - 50.0f;
        aVert[i][1] = pFlicker_->pos_y + i / MESH_COLS * MESH_STEP - 100.0f;
        aVert[i][2] = 0.0f;
        aVert[i][3] = 0.0f;

        aST[i][0] = 0.1f * (i % MESH_COLS);
        aST[i][1] = 0.05f * (i / MESH_COLS);
        aST[i][2] = 1.0f;
        aST[i][3] = 0.0f;
    }

    for (i = 0; i < MESH_ROWS - 1; i++) {
        for (j = 0; j < MESH_COLS; j++) {
            aIndex[count++] = i * MESH_COLS + j;
            aIndex[count++] = (i + 1) * MESH_COLS + j;
        }
        aIndex[i * MESH_COLS * 2] += 0x8000;
        aIndex[i * MESH_COLS * 2 + 1] += 0x8000;
    }

    count = pFlicker_->time;
    for (i = 0; i < MESH_VERTS; i++) {
        aVert[i][0] += pFlicker_->amplitude * sinf(DEG_TO_RAD(count));
        count += 10;
    }

    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        sceVu0FVECTOR rect;

        rect[0] = pFlicker_->pos_x - 50.0f;
        rect[1] = pFlicker_->pos_y - 100.0f;
        rect[2] = pFlicker_->pos_x + 50.0f;
        rect[3] = pFlicker_->pos_y + 100.0f;

        SfxDraw_SetPrimitiveType(4);
        SfxDraw_UseTexture(1);
        SfxDraw_SetColor(0x80808040);
        SfxDraw_EnableZTest(0);
        SfxDraw_UseST(1);
        SfxDraw_SetTexture_FrameBuff(7, 7, &rect);
        SfxDraw_DrawIndexedPrimitive(aVert, aST, aIndex, MESH_INDICES);
        SfxDraw_SetRenderStateBlock(sb);
    }

    return 1;
}

int SfxFlicker_SetPos(unsigned short hObj_, float *pos_)
{
    struct FLICKER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hObj_);

    if (!pObj) {
        return 0;
    }

    pObj->pos_x = pos_[0];
    pObj->pos_y = pos_[1];
    pObj->pos_z = pos_[2];
    return 1;
}

int SfxFlicker_SetScale(unsigned short hObj_, float scale_)
{
    struct FLICKER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hObj_);

    if (!pObj) {
        return 0;
    }

    pObj->scale = scale_;
    return 1;
}

int SfxFlicker_SetAmplitude(unsigned short hObj_, float amp_)
{
    struct FLICKER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hObj_);

    if (!pObj) {
        return 0;
    }

    pObj->amplitude = amp_;
    return 1;
}

int SfxFlicker_SetCycle(unsigned short hObj_, float cycle_)
{
    struct FLICKER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hObj_);

    if (!pObj) {
        return 0;
    }

    pObj->cycle = cycle_;
    return 1;
}
