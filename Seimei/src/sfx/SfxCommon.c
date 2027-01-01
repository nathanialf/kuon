#include "SfxCommon.h"
#include "../Ene.h"
#include "../Hmd.h"
#include "../MathUtil.h"
#include "SfxMatrix.h"
#include "sce/math.h"
#include "sce/stdio.h"
#include "sce/string.h"

#define SFX_PI 3.1415927f   /* derived name */
#define ANGLE_TABLE_NUM 629 /* derived name */

#define MDLMNG_PC 160        /* derived name */
#define MDLMNG_ENEMY 161     /* derived name */
#define MDLMNG_FRIEND 211    /* derived name */
#define MDLMNG_ENEMY_END 219 /* derived name */

/* derived name: dst = base + vec * scale */
#define SFX_ADD_SCALED(dst, base, vec, scale)                                                      \
    {                                                                                              \
        sceVu0FVECTOR vt;                                                                          \
        sceVu0ScaleVector(vt, vec, scale);                                                         \
        sceVu0AddVector(dst, vt, base);                                                            \
    }

/* derived name */
#define SFX_SCALE_MATRIX(mrx, scl)                                                                 \
    {                                                                                              \
        sceVu0UnitMatrix(mrx);                                                                     \
        (mrx)[0][0] = (scl)[0];                                                                    \
        (mrx)[1][1] = (scl)[1];                                                                    \
        (mrx)[2][2] = (scl)[2];                                                                    \
    }

#define RAND_01() ((float)(SfxCalc_RandU32() & 0xFFFF) * (1.0f / 65535.0f)) /* derived name */

struct SFX_DBGMSG_ {
    unsigned int count;  /* 0 */
    char szMsg[256];     /* 4 */
    char szSrcFile[256]; /* 260 */
    unsigned int line;   /* 516 */
};

static int A = 0x74915435;
static int B = 0xE8353554;
static unsigned long s_dbg_flag = 0;
static struct SFX_DBGMSG_ s_dbgmsg;
static float s_table_cos[ANGLE_TABLE_NUM];
static float s_table_sin[ANGLE_TABLE_NUM];


unsigned long SfxDbg_GetDebugFlag(void)
{
    return s_dbg_flag;
}








void SfxCalc_RandInit(void)
{
    A = 0x74915435;
    B = 0xE8353554;
}







unsigned int SfxCalc_RandU32(void)
{
    A = 133 * A + B;
    B = 5 * A + 7 * B;
    return A ^ B;
}

























void SfxCalc_CosSinTableInit(void)
{
    int i;
    for (i = 0; i < ANGLE_TABLE_NUM; i++)
    {
        s_table_cos[i] = cosf(6.28318f / ANGLE_TABLE_NUM * i);
    }
    for (i = 0; i < ANGLE_TABLE_NUM; i++)
    {
        s_table_sin[i] = sinf(6.28318f / ANGLE_TABLE_NUM * i);
    }
}






float SfxCalc_Cos(float rad_)
{
    return s_table_cos[(int)(100.0f * SfxCalc_IntoAngle_0_2PI(rad_))];
}






float SfxCalc_Sin(float rad_)
{
    return s_table_sin[(int)(100.0f * SfxCalc_IntoAngle_0_2PI(rad_))];
}





















void SfxCalc_Angle2VectorZXY(float *vec, float *ang)
{
    float c0 = cosf(ang[0]);


    vec[0] = c0 * sinf(ang[1]);
    vec[1] = -sinf(ang[0]);
    vec[2] = c0 * cosf(ang[1]);

    vec[3] = 0.0f;
}
















void SfxCalc_Vector2Angle(float *ang_, float *vec_)
{
    ang_[0] = atan2f(-vec_[1], sqrtf(vec_[0] * vec_[0] + vec_[2] * vec_[2]));
    ang_[1] = atan2f(vec_[0], vec_[2]);
    ang_[2] = 0.0f;
    ang_[3] = 0.0f;
}








void SfxCalc_Vec2Ang(float *vDir_, float *pElev_, float *pAzim_)
{
    if (pAzim_) *pAzim_ = atan2f(vDir_[0], vDir_[2]);
    if (pElev_) *pElev_ = -asinf(vDir_[1]);
}








void SfxCalc_Ang2Vec(float *vDir_, float elev_, float azim_)
{
    sceVu0FMATRIX mDir;
    sceVu0RotMatrixX(mDir, MRX1, NORMALIZE_ANGLE(elev_));
    sceVu0RotMatrixY(mDir, mDir, NORMALIZE_ANGLE(azim_));
    sceVu0CopyVector(vDir_, mDir[2]);
}
















































void SfxCalc_MakeRotTransMatrix_I(sceVu0FMATRIX mrx, float *loc, float *ang, float *scl)
{
    SfxCalc_MakeMatrix_SPYRT(mrx, scl, ang, loc);
}







void SfxCalc_MakeMatrixFromDir(sceVu0FMATRIX mrx_, float *vDir_)
{
    sceVu0FVECTOR vX, vY, vZ;


    if (vDir_[0] == 0.0f && vDir_[1] == 0.0f && vDir_[2] == 0.0f)
    {
        sceVu0CopyMatrix(mrx_, MRX1);
        return;
    }

    vZ[0] = vDir_[0];
    vZ[1] = vDir_[1];
    vZ[2] = vDir_[2];
    vZ[3] = 0.0f;
    sceVu0Normalize(vZ, vZ);
    if (0.9999f < fabsf(vZ[1]))
    {
        sceVu0CopyVector(vX, VX);
    }
    else
    {
        SFX_OuterProduct(vX, VY, vZ);
    }
    sceVu0Normalize(vX, vX);
    SFX_OuterProduct(vY, vZ, vX);
    sceVu0CopyVector(mrx_[0], vX);
    sceVu0CopyVector(mrx_[1], vY);
    sceVu0CopyVector(mrx_[2], vZ);
    sceVu0CopyVector(mrx_[3], VW);
}











void SfxCalc_PYRfromRotMatrix(sceVu0FMATRIX mRot_, float *pPitch_, float *pYaw_, float *pRoll_)
{
    float pitch, yaw, roll;
    sceVu0FVECTOR vDir, vBtm, vRight;































    sceVu0Normalize(vRight, mRot_[0]);
    sceVu0Normalize(vBtm, mRot_[1]);
    sceVu0Normalize(vDir, mRot_[2]);

    yaw = -asinf(vRight[2]);

    if (cosf(yaw) != 0.0f)
    {
        roll = atan2f(vRight[1], vRight[0]);
        pitch = asinf(vBtm[2] / cosf(yaw));
        if (vDir[2] < 0.0f)
        {
            pitch = SFX_PI - pitch;
        }
    }
    else
    {
        roll = 0.0f;
        yaw = SFX_PI / 2.0f;
        pitch = asinf(vBtm[2] / cosf(yaw));
        if (vDir[2] < 0.0f)
        {
            pitch = SFX_PI - pitch;
        }
    }


    if (pYaw_) *pYaw_ = yaw;
    if (pPitch_) *pPitch_ = pitch;
    if (pRoll_) *pRoll_ = roll;

}









void SfxDbg_SetDebugMsg(unsigned char level_, char *szMsg_, char *szSrcFile_, unsigned int line_)
{
    if (0 <= level_)
    {
        strcpy(s_dbgmsg.szMsg, szMsg_);
        strcpy(s_dbgmsg.szSrcFile, szSrcFile_);
        s_dbgmsg.line = line_;
        s_dbgmsg.count++;
    }

    if (5 <= level_)
    {
        printf("[SfxMsg No.%d] %s  [File] %s : %d\n", s_dbgmsg.count, szMsg_, szSrcFile_, line_);
    }
}









int SfxCalc_CheckInsightCamera(float *pos_)
{ sceVu0FMATRIX mInvCam;
    sceVu0FVECTOR dir0, dir1;
    float dot;
    sceVu0SubVector(dir0, pos_, lpDrawMng->camPos);
    if (lpDrawMng->DrawFlag & 1) dir0[1] *= -1.0f;
    sceVu0InversMatrix(mInvCam, lpDrawMng->wvMat);

    sceVu0Normalize(dir0, dir0);
    sceVu0Normalize(dir1, mInvCam[2]);


    dot = sceVu0InnerProduct(dir0, dir1);

    return SFX_PI / 2.0f * (1.0f - dot) <= 0.5f * lpDrawMng->fov ? 1 : 0;

}









void SfxCalc_RotateVector(float *vec_, float rot_x_, float rot_y_, float rot_z_)
{
    sceVu0FMATRIX mRotX, mRotY, mRotZ;
    sceVu0RotMatrixX(mRotX, MRX1, NORMALIZE_ANGLE(rot_x_));
    sceVu0RotMatrixY(mRotY, MRX1, NORMALIZE_ANGLE(rot_y_));
    sceVu0RotMatrixZ(mRotZ, MRX1, NORMALIZE_ANGLE(rot_z_));
    sceVu0ApplyMatrix(vec_, mRotX, vec_);
    sceVu0ApplyMatrix(vec_, mRotY, vec_);
    sceVu0ApplyMatrix(vec_, mRotZ, vec_);
}





















float SfxCalc_IntoAngle_0_2PI(float rad_)
{
    rad_ = rad_ - 6.28318f * (float)(int)(rad_ / 6.28318f);
    if (rad_ < 0.0f) rad_ += 6.28318f;
    return rad_;
}









void SfxCalc_MakeMatrixFromPYR(sceVu0FMATRIX mrx_, float pitch_, float yaw_, float roll_)
{
    if (pitch_ != 0.0f) sceVu0RotMatrixX(mrx_, MRX1, NORMALIZE_ANGLE(pitch_));
    else sceVu0CopyMatrix(mrx_, MRX1);
    if (yaw_ != 0.0f) sceVu0RotMatrixY(mrx_, mrx_, NORMALIZE_ANGLE(yaw_));
    if (roll_ != 0.0f) sceVu0RotMatrixZ(mrx_, mrx_, NORMALIZE_ANGLE(roll_));
}

/* the middle of a character's height */
static void GetCharCenter(float *center, struct _mdlmng *pChar) /* derived name */
{
    sceVu0FVECTOR half = {0.0f, 0.0f, 0.0f, 0.0f};

    half[1] = 0.5f * pChar->HitHigh;
    sceVu0SubVector(center, pChar->Pos, half);
}

/* whether the map stands on a line, and where: SfxUtil_HitCheck_Line_Map without the normal */
static int HitCheckLine(float *pos, float *vec, sceVu0FVECTOR *pHitPos) /* derived name */
{
    float rate = CheckHitMapLine((sceVu0FVECTOR *)pos, (sceVu0FVECTOR *)vec);

    if (rate < 1.0f)
    {
        if (pHitPos)
            SFX_ADD_SCALED(*pHitPos, pos, vec, rate);
        return 1;
    }

    return 0;
}

/* the TeamNo of the characters looked for */
static int GetTargetTeam(int bEnemy) /* derived name */
{
    return bEnemy != 0;
}
struct _mdlmng *SfxUtil_FindChar_Corn(int bEnemy, float *pos_, float *dir_, float range_,
                                      float theta_, int bEnableObstacle_)
{
    int team = GetTargetTeam(bEnemy); /* derived name */
    float half_theta = 0.5f * theta_;
    struct _mdlmng *pChar;

    struct _mdlmng *pNearChar = NULL;
    float near_dist = -1.0f;
    float work_dist, work_ang;
    sceVu0FVECTOR work_vec, tgt_pos;


    for (pChar = &MdlMng[MDLMNG_ENEMY]; pChar != &MdlMng[MDLMNG_ENEMY_END]; pChar++)
    {

        if (pChar->TeamNo != team || !pChar->bUse)
            continue;





        if (bEnemy && !CheckEneDamage(pChar))
            continue;



        GetCharCenter(tgt_pos, pChar);


        work_dist = Math_GetDist(tgt_pos, pos_);
        if (range_ < work_dist)
            continue;

        sceVu0SubVector(work_vec, tgt_pos, pos_);
        sceVu0Normalize(work_vec, work_vec);
        work_ang = SFX_PI / 2.0f * (sceVu0InnerProduct(dir_, work_vec) - 1.0f);
        if (half_theta < fabsf(work_ang))
            continue;

        if (bEnableObstacle_)
        {
            sceVu0FVECTOR work_vec;
            int bHit;
            sceVu0SubVector(work_vec, tgt_pos, pos_);
            sceVu0Normalize(work_vec, work_vec);
            sceVu0ScaleVector(work_vec, work_vec, work_dist);
            bHit = HitCheckLine(pos_, work_vec, NULL);
            if (bHit)
                continue;
        }


        if (near_dist < 0.0f || work_dist < near_dist)
        {

            pNearChar = pChar;
            near_dist = work_dist;
        }
    }

    return pNearChar;
}













struct _mdlmng *SfxUtil_FindChar_Sphere(int bEnemy, float *pos_, float range_, int bEnableObstacle_)
{

    int team = GetTargetTeam(bEnemy); /* derived name */ int i;
    struct _mdlmng *pChar;
    struct _mdlmng *pNearChar = NULL;
    float near_dist = -1.0f;
    float work_dist;

    int start = bEnemy ? MDLMNG_ENEMY : MDLMNG_FRIEND;
    int end = bEnemy ? MDLMNG_FRIEND : MDLMNG_ENEMY_END + 1;

    for (i = start; i < end; i++) { sceVu0FVECTOR tgt_pos;
        if (i == MDLMNG_ENEMY_END)
            pChar = &MdlMng[MDLMNG_PC];
        else
            pChar = &MdlMng[i];


        if (pChar->TeamNo != team || !pChar->bUse)
            continue;

        if (bEnemy && !CheckEneDamage(pChar)) continue;




        GetCharCenter(tgt_pos, pChar);


        work_dist = Math_GetDist(pChar->Pos, pos_);
        if (range_ < work_dist)
            continue;

        if (bEnableObstacle_)
        {
            sceVu0FVECTOR work_vec;
            int bHit;
            sceVu0SubVector(work_vec, tgt_pos, pos_);
            sceVu0Normalize(work_vec, work_vec);
            sceVu0ScaleVector(work_vec, work_vec, work_dist);
            bHit = HitCheckLine(pos_, work_vec, NULL);
            if (bHit)
                continue;
        }


        if (near_dist < 0.0f || work_dist < near_dist)
        {

            pNearChar = pChar;
            near_dist = work_dist;
        }
    }

    return pNearChar;
}














struct _mdlmng *SfxUtil_FindChar_Fan(int bEnemy, float *pos_, float *dir_, float range_,
                                     float theta_, int bEnableObstacle_)
{
    int team = GetTargetTeam(bEnemy); /* derived name */
    float half_theta = 0.5f * theta_;
    struct _mdlmng *pChar;

    struct _mdlmng *pNearChar = NULL;
    float near_dist = -1.0f;
    float work_dist, work_ang;
    sceVu0FVECTOR work_vec, org_pos, tgt_pos;


    for (pChar = &MdlMng[MDLMNG_ENEMY]; pChar != &MdlMng[MDLMNG_ENEMY_END]; pChar++)
    {

        if (pChar->TeamNo != team || !pChar->bUse)
            continue;








        if (bEnemy && !CheckEneLockOn(pChar)) continue;






        sceVu0CopyVector(tgt_pos, pChar->Pos);
        sceVu0CopyVector(org_pos, pos_);
        org_pos[1] = tgt_pos[1] = 0.0f;



        work_dist = Math_GetDist(tgt_pos, org_pos);
        if (range_ < work_dist)
            continue;

        sceVu0SubVector(work_vec, tgt_pos, org_pos);
        sceVu0Normalize(work_vec, work_vec);
        work_ang = SFX_PI / 2.0f * (sceVu0InnerProduct(dir_, work_vec) - 1.0f);
        if (half_theta < fabsf(work_ang))
            continue;

        if (bEnableObstacle_)
        {
            sceVu0FVECTOR work_vec;
            int bHit;
            GetCharCenter(tgt_pos, pChar);
            sceVu0SubVector(work_vec, tgt_pos, pos_);
            sceVu0Normalize(work_vec, work_vec);
            sceVu0ScaleVector(work_vec, work_vec, work_dist);
            bHit = HitCheckLine(pos_, work_vec, NULL);
            if (bHit)
                continue;
        }


        if (near_dist < 0.0f || work_dist < near_dist)
        {

            pNearChar = pChar;
            near_dist = work_dist;
        }
    }

    return pNearChar;
}








void SfxCalc_PY_To_Dir(float pitch_, float yaw_, sceVu0FVECTOR *pDir_)
{
    float c0 = cosf(pitch_);

    (*pDir_)[0] = c0 * sinf(yaw_);
    (*pDir_)[1] = -sinf(pitch_);
    (*pDir_)[2] = c0 * cosf(yaw_);
    (*pDir_)[3] = 1.0f;
}





































int SfxUtil_HitCheck_Line_Map(float *pos_, float *vec_, sceVu0FVECTOR *pHitPos_,
                              sceVu0FVECTOR *pHitNml_, unsigned int *pHitAttr_)
{
    HIT_RESULT result;

    float rate = CheckHitMapLineGetNormal((sceVu0FVECTOR *)pos_, (sceVu0FVECTOR *)vec_, &result);
    if (rate < 1.0f)
    {
        if (pHitPos_) SFX_ADD_SCALED(*pHitPos_, pos_, vec_, rate);
        if (pHitNml_) sceVu0CopyVector(*pHitNml_, result.Normal);
        if (pHitAttr_) *pHitAttr_ = result.Hit;
        return 1;
    }


    return 0;

}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. The order of
 * the file's variables in .debug has VY, VX and VW used between here and lpDrawMng's first use, and
 * 56 lines are free before the next function. Its other text is not known.
 */
void SfxCalc_MakeMatrixFromDir_LEGACY(sceVu0FMATRIX mrx_) /* derived name */
{
    sceVu0CopyVector(mrx_[3], VW);
    sceVu0CopyVector(mrx_[0], VX);
    sceVu0CopyVector(mrx_[1], VY);
}











































void SfxCalc_MakeRotTransMatrix_I_LEGACY(sceVu0FMATRIX mrx, float *loc, float *ang, float *scl)
{
    float s0 = sinf(ang[0]), c0 = cosf(ang[0]);
    float s1 = sinf(ang[1]), c1 = cosf(ang[1]);
    float s2 = sinf(ang[2]), c2 = cosf(ang[2]);
    float s0s2 = s0 * s2;
    float s0c2 = s0 * c2;


    mrx[0][0] = scl[0] * (s0s2 * s1 + c1 * c2);
    mrx[0][1] = scl[0] * (c0 * s2);
    mrx[0][2] = scl[0] * (s0s2 * c1 - s1 * c2);
    mrx[0][3] = 0.0f;

    mrx[1][0] = scl[1] * (s0c2 * s1 - c1 * s2);
    mrx[1][1] = scl[1] * (c0 * c2);
    mrx[1][2] = scl[1] * (s0c2 * c1 + s1 * s2);
    mrx[1][3] = 0.0f;

    mrx[2][0] = scl[2] * (c0 * s1);
    mrx[2][1] = scl[2] * -s0;
    mrx[2][2] = scl[2] * (c0 * c1);
    mrx[2][3] = 0.0f;

    mrx[3][0] = loc[0];
    mrx[3][1] = loc[1];
    mrx[3][2] = loc[2];
    mrx[3][3] = 1.0f;
}








void SfxCalc_PYRfromRotMatrix_LEGACY(sceVu0FMATRIX mRot_, float *pPitch_, float *pYaw_,
                                     float *pRoll_)
{
    float pitch, yaw, roll;
    sceVu0FVECTOR vDir, vRight, vBottom;
    float temp;

    sceVu0Normalize(vDir, mRot_[2]);
    sceVu0Normalize(vRight, mRot_[0]);
    sceVu0Normalize(vBottom, mRot_[1]);


    yaw = atan2f(vDir[0], vDir[2]);
    pitch = -asinf(vDir[1]);

    temp = vRight[1] / cosf(pitch);
    if (1.0f < fabsf(temp)) {
        temp = temp / fabsf(temp);
    }
    roll = asinf(temp);

    if (vBottom[1] < 0.0f) {
        roll = SFX_PI - roll;
    }
    if (fabsf(cosf(pitch)) < 0.1f) {
        yaw = atan2f(-vRight[2], vRight[0]);
        pitch = -asinf(vDir[1]);
        roll = 0.0f;
    }



    if (pYaw_) *pYaw_ = yaw;
    if (pPitch_) *pPitch_ = pitch;
    if (pRoll_) *pRoll_ = roll;































}









void SfxUtil_CalcCutAnimST(int divH_, int divV_, int curr_cut_, sceVu0FVECTOR *pST_)
{
    int x = curr_cut_ % divH_; /* derived names */
    int y = curr_cut_ / divH_ % divV_;
    (*pST_)[0] = x * (1.0f / divH_);
    (*pST_)[1] = y * (1.0f / divV_);
    (*pST_)[2] = (*pST_)[0] + 1.0f / divH_;
    (*pST_)[3] = (*pST_)[1] + 1.0f / divV_;
}






























void SfxCalc_MakeMatrixFromQtn(sceVu0FMATRIX mrx_, float *qtn_)
{
    float norm = qtn_[0] * qtn_[0] + qtn_[1] * qtn_[1] + qtn_[2] * qtn_[2] + qtn_[3] * qtn_[3]; float xx, yy, zz, xy, xz, yz, wx, wy, wz;
    norm = norm > 0.0f ? 2.0f / norm : 0.0f;

    xx = norm * (qtn_[0] * qtn_[0]);
    yy = norm * (qtn_[1] * qtn_[1]);
    zz = norm * (qtn_[2] * qtn_[2]);
    xy = norm * (qtn_[0] * qtn_[1]);
    xz = norm * (qtn_[0] * qtn_[2]);
    yz = norm * (qtn_[1] * qtn_[2]);
    wx = norm * (qtn_[3] * qtn_[0]);
    wy = norm * (qtn_[3] * qtn_[1]);
    wz = norm * (qtn_[3] * qtn_[2]);


    mrx_[0][0] = 1.0f - (yy + zz);
    mrx_[0][1] = xy + wz;
    mrx_[0][2] = xz - wy;

    mrx_[1][0] = xy - wz;
    mrx_[1][1] = 1.0f - (xx + zz);
    mrx_[1][2] = yz + wx;

    mrx_[2][0] = xz + wy;
    mrx_[2][1] = yz - wx;
    mrx_[2][2] = 1.0f - (xx + yy);

    mrx_[3][0] = mrx_[3][1] = mrx_[3][2] = mrx_[0][3] = mrx_[1][3] = mrx_[2][3] = 0.0f;
    mrx_[3][3] = 1.0f;
}







void SfxCalc_QtnMakeFromMatrix(float *qtn_, sceVu0FMATRIX mrx_)
{
    float Tr, fourD;
    int i, j, k;
    sceVu0FMATRIX mRot;
    sceVu0FVECTOR vQ;






    sceVu0CopyMatrix(mRot, mrx_);
    sceVu0CopyVector(vQ, qtn_);
    /* the bytes have this partial sum as a value of its own, and .debug lists no other local for it */ fourD = mrx_[0][0] + mrx_[1][1];
    Tr = fourD + mrx_[2][2] + mrx_[3][3];

    if (Tr >= 1.0f)
    {
        fourD = 2.0f * sqrtf(Tr);
        vQ[3] = fourD / 4.0f;
        vQ[0] = (mRot[1][2] - mRot[2][1]) / fourD;
        vQ[1] = (mRot[2][0] - mRot[0][2]) / fourD;
        vQ[2] = (mRot[0][1] - mRot[1][0]) / fourD;
    }






    else
    {
        i = mRot[0][0] > mRot[1][1] ? 0 : 1;

        if (mRot[2][2] > mRot[i][i])
        {
            i = 2;
        }

        j = (i + 1) % 3;
        k = (j + 1) % 3;

        fourD = 2.0f * sqrtf(mRot[i][i] - mRot[j][j] - mRot[k][k] + 1.0f);

        vQ[i] = fourD / 4.0f;

        vQ[j] = (mRot[j][i] + mRot[i][j]) / fourD;
        vQ[k] = (mRot[k][i] + mRot[i][k]) / fourD;
        vQ[3] = (mRot[j][k] - mRot[k][j]) / fourD;
    }

    sceVu0CopyMatrix(mrx_, mRot);
    sceVu0CopyVector(qtn_, vQ);
}









void SfxCalc_QtnMakeFromPYR(float *qtn_, float pitch_, float yaw_, float roll_)
{
    float a = sinf(0.5f * yaw_) * sinf(0.5f * pitch_);
    float b = cosf(0.5f * yaw_) * cosf(0.5f * pitch_);
    float c = sinf(0.5f * yaw_) * cosf(0.5f * pitch_);
    float d = cosf(0.5f * yaw_) * sinf(0.5f * pitch_);
    qtn_[0] = d * cosf(0.5f * roll_) - c * sinf(0.5f * roll_);
    qtn_[1] = d * sinf(0.5f * roll_) + c * cosf(0.5f * roll_);
    qtn_[2] = b * sinf(0.5f * roll_) - a * cosf(0.5f * roll_);
    qtn_[3] = b * cosf(0.5f * roll_) + a * sinf(0.5f * roll_);
}







void SfxCalc_QtnMakeFromDir(float *qtn_, float *dir_)
{
    float pitch = atan2f(-dir_[1], sqrtf(dir_[0] * dir_[0] + dir_[2] * dir_[2]));
    float yaw = atan2f(dir_[0], dir_[2]);

    SfxCalc_QtnMakeFromPYR(qtn_, pitch, yaw, 0.0f);
}









































void SfxCalc_QtnSLerp(float *qOut_, float *qtn0_, float *qtn1_, float t_)
{
    sceVu0FVECTOR qTemp;
    float dot = qtn0_[0] * qtn1_[0] + qtn0_[1] * qtn1_[1] + qtn0_[2] * qtn1_[2] + qtn0_[3] * qtn1_[3]; float angle, sina, sinat, sinaomt;
    if (dot < 0.0f)
    {
        dot = -dot;
        sceVu0ScaleVector(qTemp, qtn1_, -1.0f);
    }
    else
    {
        sceVu0CopyVector(qTemp, qtn1_);
    }






















    angle = acosf(dot);
    sina = sinf(angle);
    sinat = sinf(angle * t_);
    sinaomt = sinf(angle * (1.0f - t_));

    sceVu0ScaleVector(qOut_, qtn0_, sinaomt);
    SFX_ADD_SCALED(qOut_, qOut_, qTemp, sinat);
    sceVu0ScaleVector(qOut_, qOut_, 1.0f / sina);


}







void SfxCalc_QtnMult(float *qtn_, float *qtn0_, float *qtn1_)
{
    qtn_[0] = qtn0_[1] * qtn1_[2] - qtn0_[2] * qtn1_[1] + qtn0_[3] * qtn1_[0] + qtn0_[0] * qtn1_[3];
    qtn_[1] = qtn0_[2] * qtn1_[0] - qtn0_[0] * qtn1_[2] + qtn0_[3] * qtn1_[1] + qtn0_[1] * qtn1_[3];
    qtn_[2] = qtn0_[0] * qtn1_[1] - qtn0_[1] * qtn1_[0] + qtn0_[3] * qtn1_[2] + qtn0_[2] * qtn1_[3];
    qtn_[3] = qtn0_[3] * qtn1_[3] - qtn0_[0] * qtn1_[0] - qtn0_[1] * qtn1_[1] - qtn0_[2] * qtn1_[2];
}

/* polar: the radius, the azimuth and the elevation */
static void SetPolarPos(float *pos, float *polar) /* derived name */
{
    pos[0] = polar[0] * cosf(polar[1]) * cosf(polar[2]);
    pos[1] = polar[0] * sinf(polar[2]);
    pos[2] = polar[0] * sinf(polar[1]) * cosf(polar[2]);
    pos[3] = 1.0f;
}



void SfxUtil_CalcRndPos(float *pos_, int type_, float *area_)
{
    switch (type_)
    {
    case 1:
    {
        float polar[3]; /* derived name */
        polar[0] = 0.5f * area_[0];
        polar[1] = 2.0f * SFX_PI * RAND_01();
        polar[2] = 2.0f * SFX_PI * RAND_01();

        SetPolarPos(pos_, polar);

        break;
    }

    case 2:
        pos_[0] = area_[0];
        pos_[1] = area_[1];
        pos_[2] = area_[2];
        pos_[3] = 0.0f;
        sceVu0ScaleVector(pos_, pos_, RAND_01());

        break;

    default:

        pos_[0] = area_[0] * (RAND_01() - 0.5f);
        pos_[1] = area_[1] * (RAND_01() - 0.5f);
        pos_[2] = area_[2] * (RAND_01() - 0.5f);
        break;
    }

    pos_[3] = 1.0f;
}









void SfxCalc_MakeMatrix_SPYRT(sceVu0FMATRIX mrx_, float *scl_, float *pyr_, float *pos_)
{
    sceVu0FMATRIX mScl, mPYRT;
    SFX_SCALE_MATRIX(mScl, scl_);
    MakeMatrixFromAngPos(mPYRT, pyr_, pos_);
    SFX_MUL_MATRIX(mrx_, mPYRT, mScl);
}







void SfxCalc_DirMakeFromQtn(float *dir_, float *qtn_)
{
    float norm = qtn_[0] * qtn_[0] + qtn_[1] * qtn_[1] + qtn_[2] * qtn_[2] + qtn_[3] * qtn_[3]; float xx, yy, xz, yz, wx, wy;
    norm = norm > 0.0f ? 2.0f / norm : 0.0f;

    xx = norm * (qtn_[0] * qtn_[0]);
    yy = norm * (qtn_[1] * qtn_[1]);
    xz = norm * (qtn_[0] * qtn_[2]);
    yz = norm * (qtn_[1] * qtn_[2]);
    wx = norm * (qtn_[3] * qtn_[0]);
    wy = norm * (qtn_[3] * qtn_[1]);

    dir_[0] = xz + wy;
    dir_[1] = yz - wx;
    dir_[2] = 1.0f - (xx + yy);
    dir_[3] = 0.0f;
}








void SfxCalc_VecTransformByQtn(float *vOut_, float *qtn_, float *vIn_)
{
    sceVu0FMATRIX mRot;
    SfxCalc_MakeMatrixFromQtn(mRot, qtn_);
    sceVu0ApplyMatrix(vOut_, mRot, vIn_);
}



























void SfxCalc_VecHermite(float *vOut_, float *v0_, float *v1_, float *v2_, float *v3_, float ratio_)
{
    sceVu0FVECTOR vec0, vec1;
    float t2, t3;


    if (v0_) sceVu0SubVector(vec0, v1_, v0_);
    else sceVu0CopyVector(vec0, V0);
    sceVu0AddVector(vec0, vec0, v2_);
    sceVu0SubVector(vec0, vec0, v1_);
    sceVu0ScaleVector(vec0, vec0, 0.5f);


    sceVu0SubVector(vec1, v2_, v1_);
    if (v3_)
    {
        sceVu0AddVector(vec1, vec1, v3_);
        sceVu0SubVector(vec1, vec1, v2_);
    }
    sceVu0ScaleVector(vec1, vec1, 0.5f);



    t2 = ratio_ * ratio_;
    t3 = t2 * ratio_;






    sceVu0ScaleVector(vOut_, v1_, 2.0f * t3 - 3.0f * t2 + 1.0f);
    SFX_ADD_SCALED(vOut_, vOut_, vec0, t3 - 2.0f * t2 + ratio_);
    SFX_ADD_SCALED(vOut_, vOut_, vec1, t3 - t2);
    SFX_ADD_SCALED(vOut_, vOut_, v2_, -2.0f * t3 + 3.0f * t2);
    vOut_[3] = 1.0f;

}





























































void NM_GetPcHeadPos(float *pos_)
{
    DMY_POLY *pDmyPoly = GetDummyPolyData(MdlMng[MDLMNG_PC].lpMdlData, 0, 0);
    sceVu0ApplyMatrix(pos_, MdlMng[MDLMNG_PC].lpObjMat[pDmyPoly->ObjectId], pDmyPoly->Pos);
}
