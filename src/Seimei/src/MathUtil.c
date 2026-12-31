#include "MathUtil.h"
#include "sce/libvu0.h"
#include "sce/math.h"

#define PI 3.14159265f /* derived name */

sceVu0FVECTOR V1 = {1.0f, 1.0f, 1.0f, 1.0f};
sceVu0FVECTOR VX = {1.0f, 0.0f, 0.0f, 0.0f};
sceVu0FVECTOR VY = {0.0f, 1.0f, 0.0f, 0.0f};
sceVu0FVECTOR VZ = {0.0f, 0.0f, 1.0f, 0.0f};
sceVu0FVECTOR VW = {0.0f, 0.0f, 0.0f, 1.0f};
sceVu0FMATRIX MRX1 = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
sceVu0FVECTOR V0;
sceVu0FMATRIX MRX0;

/* Brings an angle back into -PI to PI.  Derived name. */
#define NORM_ANGLE(ang)                                                                            \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

float Math_VectorToAngle(float xx, float zz)
{
    float Angle;

    if (zz != 0.0f) {
        Angle = atanf(xx / -zz);

        if (-zz > 0.0f) {
            if (xx > 0.0f)
                Angle -= PI;
            else
                Angle += PI;
        }
    } else {
        if (xx > 0.0f)
            Angle = -PI / 2.0f;
        else
            Angle = PI / 2.0f;
    }

    return NORM_ANGLE(-Angle);
}

void Math_VectorToAngleXY(float *Ang, float *Vec)
{
    float dist = sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]);

    if (dist == 0.0f) {
        if (Vec[1] < 0.0f)
            Ang[0] = PI / 2.0f;
        else if (Vec[1] > 0.0f)
            Ang[0] = -PI / 2.0f;
        else
            Ang[0] = 0.0f;
    } else {
        Ang[0] = atanf(-Vec[1] / dist);
    }

    Ang[1] = atan2f(Vec[0], Vec[2]);
    Ang[2] = 0.0f, Ang[3] = 0.0f;
}

float Math_GotoAngle(float FromAngle, float ToAngle, float Rate)
{
    float GoAngle = ToAngle - FromAngle;

    if (GoAngle > PI) {
        GoAngle -= PI * 2.0f;
    } else if (GoAngle < -PI) {
        GoAngle += PI * 2.0f;
    }

    if (GoAngle > Rate) {
        FromAngle += Rate;
        if (FromAngle > PI)
            FromAngle -= PI * 2.0f;
    } else if (GoAngle < -Rate) {
        FromAngle -= Rate;
        if (FromAngle < -PI)
            FromAngle += PI * 2.0f;
    } else {
        FromAngle = ToAngle;
    }

    return FromAngle;
}

float Math_GetDist(float *v1, float *v2)
{
    sceVu0FVECTOR ret;

    __asm__ __volatile__("
        lqc2     vf16, 0x0(%1)
        lqc2     vf17, 0x0(%2)
        vsub.xyz vf16, vf17, vf16
        vmul.xyz vf17, vf16, vf16
        vaddx.z  vf17, vf17, vf17x
        vaddy.z  vf17, vf17, vf17y
        vsqrt    Q, vf17z
        vwaitq
        vaddq.x  vf16, vf00, Q
        sqc2     vf16, 0x0(%0)
        " : : "r"(ret), "r"(v1), "r"(v2));

    return ret[0];
}

float Math_GetDist2(float *v1, float *v2)
{
    float dx, dy, dz;

    dx = v2[0] - v1[0];
    dy = v2[1] - v1[1];
    dz = v2[2] - v1[2];

    return dx * dx + dy * dy + dz * dz;
}

float Math_GetDistXZ(float *v1, float *v2)
{
    float dx, dz, dd;

    dx = v2[0] - v1[0];
    dz = v2[2] - v1[2];
    dd = sqrtf(dx * dx + dz * dz);

    return dd;
}

float Math_GetAngle360(float ang)
{
    return ang >= 0.0f ? ang : PI * 2.0f + ang;
}

float Math_GetAngleDist(float ang1, float ang2)
{
    float AngDist;

    AngDist = NORM_ANGLE(ang1) - NORM_ANGLE(ang2);

    return NORM_ANGLE(AngDist);
}

/* Holds a stepped coordinate at the target once it has passed it.  Derived name. */
#define CLAMP_STEP(now, old, end)                                                                  \
    if ((now > old && now > end) || (now < old && now < end))                                      \
        now = end;

unsigned int Math_GotoVectorXZ(float *now, float *end, float add)
{
    float Vec[4];
    float dd;
    float addxz;
    float rx, ry;
    float Old[4];

    Vec[0] = now[0] - end[0];
    Vec[2] = now[2] - end[2];

    if (Vec[0] == 0.0f && Vec[1] == 0.0f && Vec[2] == 0.0f)
        return 2;
    dd = sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]);
    if (dd <= add) {
        now[0] = end[0];
        now[2] = end[2];
        return 1;
    }

    rx = atan2f(0.0f, sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]));
    ry = atan2f(Vec[0], Vec[2]);

    Old[0] = now[0];
    Old[2] = now[2];

    addxz = add * cosf(rx);
    now[0] -= addxz * sinf(ry);
    now[2] -= addxz * cosf(ry);

    CLAMP_STEP(now[0], Old[0], end[0]);
    CLAMP_STEP(now[2], Old[2], end[2]);

    return 0;
}

unsigned int Math_GotoVector(float *now, float *end, float add)
{
    float Vec[4];
    float dd;
    float addxz;
    float rx, ry;
    float Old[4];

    Vec[0] = now[0] - end[0];
    Vec[1] = now[1] - end[1];
    Vec[2] = now[2] - end[2];

    if (Vec[0] == 0.0f && Vec[2] == 0.0f)
        return 2;
    dd = sqrtf(Vec[0] * Vec[0] + Vec[1] * Vec[1] + Vec[2] * Vec[2]);
    if (dd <= add) {
        now[0] = end[0];
        now[1] = end[1];
        now[2] = end[2];
        return 1;
    }

    rx = atan2f(Vec[1], sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]));
    ry = atan2f(Vec[0], Vec[2]);

    Old[0] = now[0];
    Old[1] = now[1];
    Old[2] = now[2];

    addxz = add * cosf(rx);
    now[0] -= addxz * sinf(ry);
    now[2] -= addxz * cosf(ry);
    now[1] -= add * sinf(rx);

    CLAMP_STEP(now[0], Old[0], end[0]);
    CLAMP_STEP(now[1], Old[1], end[1]);
    CLAMP_STEP(now[2], Old[2], end[2]);

    return 0;
}

unsigned int Math_GotoVector2(float *now, float *end, float per, float min, float max)
{
    float Vec[4];
    float dd;
    float add, addxz;
    float rx, ry;
    float Old[4];

    Vec[0] = now[0] - end[0];
    Vec[1] = now[1] - end[1];
    Vec[2] = now[2] - end[2];

    if (Vec[0] == 0.0f && Vec[1] == 0.0f && Vec[2] == 0.0f)
        return 2;
    dd = sqrtf(Vec[0] * Vec[0] + Vec[1] * Vec[1] + Vec[2] * Vec[2]);
    if (dd <= min) {
        now[0] = end[0];
        now[1] = end[1];
        now[2] = end[2];
        return 1;
    }

    add = dd * per;
    if (add < min)
        add = min;
    if (add > max)
        add = max;

    rx = atan2f(Vec[1], sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]));
    ry = atan2f(Vec[0], Vec[2]);

    Old[0] = now[0];
    Old[1] = now[1];
    Old[2] = now[2];

    addxz = add * cosf(rx);
    now[0] -= addxz * sinf(ry);
    now[2] -= addxz * cosf(ry);
    now[1] -= add * sinf(rx);

    CLAMP_STEP(now[0], Old[0], end[0]);
    CLAMP_STEP(now[1], Old[1], end[1]);
    CLAMP_STEP(now[2], Old[2], end[2]);

    return 0;
}

/* Brings an angle back into -PI to PI.
   Derived name: the image has no copy of this function. */
static float NormalizeAngle(float ang)
{
    if (ang > PI)
        ang -= PI * 2.0f * (int)((PI + ang) / (PI * 2.0f));
    if (ang <= -PI)
        ang += PI * 2.0f * (int)((PI - ang) / (PI * 2.0f));

    return ang;
}

float Math_GetPosToAngle(float *pos1, float *pos2)
{
    return NormalizeAngle(atan2f(pos2[0] - pos1[0], pos2[2] - pos1[2]));
}
