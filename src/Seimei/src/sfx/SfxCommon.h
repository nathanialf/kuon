/*
 * SfxCommon.h
 *
 * What the effect files share: maths, searches, debug messages. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxCommon.c).
 */
#ifndef SEIMEI_SFXCOMMON_H
#define SEIMEI_SFXCOMMON_H

#include "sce/libvu0.h"
#include "../DrawMng.h"
#include "../Model.h"

/*
 * Both derived: the line table gives each expansion one source line, the locals are the
 * caller's. The line is a parameter because the original's __LINE__ is not ours.
 */
#define SFXDBG_SET_MSG(level, msg, line)                                                           \
    {                                                                                              \
        char szFile[256];                                                                          \
        strcpy(szFile, (char *)__FILE__);                                                          \
        SfxDbg_SetDebugMsg(level, msg, szFile, line);                                              \
    }

#define SFX_SET_VECTOR(dst, x, y, z, w)                                                            \
    {                                                                                              \
        sceVu0FVECTOR vec = {x, y, z, w};                                                          \
        sceVu0CopyVector(dst, vec);                                                                \
    }

/*
 * Derived names: the products the effect files expand in place, one source line each. The text
 * is fslibvu0.c's.
 */
static void SFX_ApplyMatrix(float *v0, float (*m0)[4], const float *v1)
{
    asm("
        lqc2 $vf1, 0x00(%1)
        lqc2 $vf2, 0x10(%1)
        lqc2 $vf3, 0x20(%1)
        lqc2 $vf4, 0x30(%1)
        lqc2 $vf16, 0x00(%2)
        vmulax.xyzw ACC, $vf1, $vf16x
        vmadday.xyzw ACC, $vf2, $vf16y
        vmaddaz.xyzw ACC, $vf3, $vf16z
        vmaddw.xyzw $vf16, $vf4, $vf16w
        sqc2 $vf16, 0x00(%0)
        " : : "r"(v0), "r"(m0), "r"(v1));
}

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
void SfxCalc_MakeRotTransMatrix_I(float (*mrx)[4], float *loc, float *ang, float *scl);
void SfxCalc_MakeMatrixFromDir(float (*mrx_)[4], float *vDir_);
void SfxCalc_PYRfromRotMatrix(float (*mRot_)[4], float *pPitch_, float *pYaw_, float *pRoll_);
void SfxDbg_SetDebugMsg(unsigned char level_, char *szMsg_, char *szSrcFile_, unsigned int line_);
int SfxCalc_CheckInsightCamera(float *pos_);
void SfxCalc_RotateVector(float *vec_, float rot_x_, float rot_y_, float rot_z_);
float SfxCalc_IntoAngle_0_2PI(float rad_);
void SfxCalc_MakeMatrixFromPYR(float (*mrx_)[4], float pitch_, float yaw_, float roll_);
struct _mdlmng *SfxUtil_FindChar_Corn(int bEnemy, float *pos_, float *dir_, float range_,
                                      float theta_, int bEnableObstacle_);
struct _mdlmng *SfxUtil_FindChar_Sphere(int bEnemy, float *pos_, float range_,
                                        int bEnableObstacle_);
struct _mdlmng *SfxUtil_FindChar_Fan(int bEnemy, float *pos_, float *dir_, float range_,
                                     float theta_, int bEnableObstacle_);
void SfxCalc_PY_To_Dir(float pitch_, float yaw_, float (*pDir_)[4]);
int SfxUtil_HitCheck_Line_Map(float *pos_, float *vec_, float (*pHitPos_)[4], float (*pHitNml_)[4],
                              unsigned int *pHitAttr_);
void SfxCalc_MakeRotTransMatrix_I_LEGACY(float (*mrx)[4], float *loc, float *ang, float *scl);
void SfxCalc_PYRfromRotMatrix_LEGACY(float (*mRot_)[4], float *pPitch_, float *pYaw_,
                                     float *pRoll_);
void SfxUtil_CalcCutAnimST(int divH_, int divV_, int curr_cut_, float (*pST_)[4]);
void SfxCalc_MakeMatrixFromQtn(float (*mrx_)[4], float *qtn_);
void SfxCalc_QtnMakeFromMatrix(float *qtn_, float (*mrx_)[4]);
void SfxCalc_QtnMakeFromPYR(float *qtn_, float pitch_, float yaw_, float roll_);
void SfxCalc_QtnMakeFromDir(float *qtn_, float *dir_);
void SfxCalc_QtnSLerp(float *qOut_, float *qtn0_, float *qtn1_, float t_);
void SfxCalc_QtnMult(float *qtn_, float *qtn0_, float *qtn1_);
void SfxUtil_CalcRndPos(float *pos_, int type_, float *area_);
void SfxCalc_MakeMatrix_SPYRT(float (*mrx_)[4], float *scl_, float *pyr_, float *pos_);
void SfxCalc_DirMakeFromQtn(float *dir_, float *qtn_);
void SfxCalc_VecTransformByQtn(float *vOut_, float *qtn_, float *vIn_);
void SfxCalc_VecHermite(float *vOut_, float *v0_, float *v1_, float *v2_, float *v3_, float ratio_);
void NM_GetPcHeadPos(float *pos_);

#endif /* SEIMEI_SFXCOMMON_H */
