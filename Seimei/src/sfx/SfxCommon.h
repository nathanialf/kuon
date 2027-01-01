/*
 * SfxCommon.h
 *
 * What the effect files share: maths, searches, debug messages. The image does not name its
 * headers: this one's name is derived from the source it declares for (SfxCommon.c).
 */
#ifndef SEIMEI_SFXCOMMON_H
#define SEIMEI_SFXCOMMON_H

#include "sce/libvu0.h"
#include "../DrawMng.h"
#include "../Model.h"

/* derived names */
#define SFX_PI 3.1415927f
#define ANGLE_PI 3.14159f       /* the bound the angles are kept in */
#define LIFE_ENDLESS 0x7FFFFFFF /* the counter of a life that does not end */

/* MdlMng's characters (derived names) */
#define MDLMNG_PC 160
#define MDLMNG_ENEMY 161
#define MDLMNG_FRIEND 211
#define MDLMNG_ENEMY_END 219

#define TURN_TO_RAD(turn) 2.0f * SFX_PI *(float)(turn) /* derived name */

/* derived name: dst = base + vec * scale */
#define SFX_ADD_SCALED(dst, base, vec, scale)                                                      \
    {                                                                                              \
        sceVu0FVECTOR vt;                                                                          \
        sceVu0ScaleVector(vt, vec, scale);                                                         \
        sceVu0AddVector(dst, vt, base);                                                            \
    }

/* derived name: a matrix that only scales */
#define SFX_SCALE_MATRIX(mrx, x, y, z)                                                             \
    {                                                                                              \
        sceVu0UnitMatrix(mrx);                                                                     \
        (mrx)[0][0] = (x);                                                                         \
        (mrx)[1][1] = (y);                                                                         \
        (mrx)[2][2] = (z);                                                                         \
    }

/* derived name: a debug message with its place; line is the line of the call */
#define SFXDBG_SET_MSG(level, msg, line)                                                           \
    {                                                                                              \
        char szFile[256];                                                                          \
        strcpy(szFile, (char *)__FILE__);                                                          \
        SfxDbg_SetDebugMsg(level, msg, szFile, line);                                              \
    }

#define SFX_SET_VECTOR(dst, x, y, z, w) /* derived name */                                         \
    sceVu0CopyVector(dst, (sceVu0FVECTOR){x, y, z, w})

/*
 * Derived names: the products the effect files expand in place. The text is fslibvu0.c's.
 */
static void SFX_OuterProduct(float *op, const float *v0, const float *v1)
{
    asm("
        lqc2 $vf16, 0x00(%1)
        lqc2 $vf17, 0x00(%2)
        vopmula.xyz ACC, $vf16, $vf17
        vopmsub.xyz $vf16, $vf17, $vf16
        sqc2 $vf16, 0x00(%0)
        " : : "r"(op), "r"(v0), "r"(v1));
}

/* derived name: the matrix product (m0 = m1 * m2) the effect files expand in place */
inline void SFX_MUL_MATRIX(sceVu0FMATRIX m0, const sceVu0FMATRIX m1, const sceVu0FMATRIX m2)
{
    asm("
        lqc2 $vf1, 0x00(%1)
        lqc2 $vf2, 0x10(%1)
        lqc2 $vf3, 0x20(%1)
        lqc2 $vf4, 0x30(%1)
        lqc2 $vf22, 0x00(%2)
        lqc2 $vf23, 0x10(%2)
        lqc2 $vf24, 0x20(%2)
        lqc2 $vf25, 0x30(%2)
        vmulax.xyzw ACC, $vf1, $vf22x
        vmadday.xyzw ACC, $vf2, $vf22y
        vmaddaz.xyzw ACC, $vf3, $vf22z
        vmaddw.xyzw $vf22, $vf4, $vf22w
        vmulax.xyzw ACC, $vf1, $vf23x
        vmadday.xyzw ACC, $vf2, $vf23y
        vmaddaz.xyzw ACC, $vf3, $vf23z
        vmaddw.xyzw $vf23, $vf4, $vf23w
        vmulax.xyzw ACC, $vf1, $vf24x
        vmadday.xyzw ACC, $vf2, $vf24y
        vmaddaz.xyzw ACC, $vf3, $vf24z
        vmaddw.xyzw $vf24, $vf4, $vf24w
        vmulax.xyzw ACC, $vf1, $vf25x
        vmadday.xyzw ACC, $vf2, $vf25y
        vmaddaz.xyzw ACC, $vf3, $vf25z
        vmaddw.xyzw $vf25, $vf4, $vf25w
        sqc2 $vf22, 0x00(%0)
        sqc2 $vf23, 0x10(%0)
        sqc2 $vf24, 0x20(%0)
        sqc2 $vf25, 0x30(%0)
        " : : "r"(m0), "r"(m1), "r"(m2));
}

unsigned long SfxDbg_GetDebugFlag(void);
void SfxCalc_RandInit(void);
unsigned int SfxCalc_RandU32(void);
void SfxCalc_CosSinTableInit(void);
float SfxCalc_Cos(float rad_);
float SfxCalc_Sin(float rad_);
void SfxCalc_Angle2VectorZXY(float *vec, float *ang);
void SfxCalc_Vector2Angle(float *ang_, float *vec_);
void SfxCalc_Vec2Ang(float *vDir_, float *pElev_, float *pAzim_);
void SfxCalc_Ang2Vec(float *vDir_, float elev_, float azim_);
void SfxCalc_MakeRotTransMatrix_I(sceVu0FMATRIX mrx, float *loc, float *ang, float *scl);
void SfxCalc_MakeMatrixFromDir(sceVu0FMATRIX mrx_, float *vDir_);
void SfxCalc_PYRfromRotMatrix(sceVu0FMATRIX mRot_, float *pPitch_, float *pYaw_, float *pRoll_);
void SfxDbg_SetDebugMsg(unsigned char level_, char *szMsg_, char *szSrcFile_, unsigned int line_);
int SfxCalc_CheckInsightCamera(float *pos_);
void SfxCalc_RotateVector(float *vec_, float rot_x_, float rot_y_, float rot_z_);
float SfxCalc_IntoAngle_0_2PI(float rad_);
void SfxCalc_MakeMatrixFromPYR(sceVu0FMATRIX mrx_, float pitch_, float yaw_, float roll_);
struct _mdlmng *SfxUtil_FindChar_Corn(int bEnemy, float *pos_, float *dir_, float range_,
                                      float theta_, int bEnableObstacle_);
struct _mdlmng *SfxUtil_FindChar_Sphere(int bEnemy, float *pos_, float range_,
                                        int bEnableObstacle_);
struct _mdlmng *SfxUtil_FindChar_Fan(int bEnemy, float *pos_, float *dir_, float range_,
                                     float theta_, int bEnableObstacle_);
void SfxCalc_PY_To_Dir(float pitch_, float yaw_, sceVu0FVECTOR *pDir_);
int SfxUtil_HitCheck_Line_Map(float *pos_, float *vec_, sceVu0FVECTOR *pHitPos_,
                              sceVu0FVECTOR *pHitNml_, unsigned int *pHitAttr_);
void SfxCalc_MakeRotTransMatrix_I_LEGACY(sceVu0FMATRIX mrx, float *loc, float *ang, float *scl);
void SfxCalc_PYRfromRotMatrix_LEGACY(sceVu0FMATRIX mRot_, float *pPitch_, float *pYaw_,
                                     float *pRoll_);
void SfxUtil_CalcCutAnimST(int divH_, int divV_, int curr_cut_, sceVu0FVECTOR *pST_);
void SfxCalc_MakeMatrixFromQtn(sceVu0FMATRIX mrx_, float *qtn_);
void SfxCalc_QtnMakeFromMatrix(float *qtn_, sceVu0FMATRIX mrx_);
void SfxCalc_QtnMakeFromPYR(float *qtn_, float pitch_, float yaw_, float roll_);
void SfxCalc_QtnMakeFromDir(float *qtn_, float *dir_);
void SfxCalc_QtnSLerp(float *qOut_, float *qtn0_, float *qtn1_, float t_);
void SfxCalc_QtnMult(float *qtn_, float *qtn0_, float *qtn1_);
void SfxUtil_CalcRndPos(float *pos_, int type_, float *area_);
void SfxCalc_MakeMatrix_SPYRT(sceVu0FMATRIX mrx_, float *scl_, float *pyr_, float *pos_);
void SfxCalc_DirMakeFromQtn(float *dir_, float *qtn_);
void SfxCalc_VecTransformByQtn(float *vOut_, float *qtn_, float *vIn_);
void SfxCalc_VecHermite(float *vOut_, float *v0_, float *v1_, float *v2_, float *v3_, float ratio_);
void NM_GetPcHeadPos(float *pos_);

#endif /* SEIMEI_SFXCOMMON_H */
