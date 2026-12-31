#include "fslibvu0.h"

void fsvu0_CopyVectorF(float *v0, const float *v1)
{
    asm("lq $6, 0(%1)\n"
        "sq $6, 0(%0)\n"
        :
        : "r"(v0), "r"(v1));
}

void fsvu0_MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4])
{
    asm("lqc2 $vf1, 0x00(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "lqc2 $vf22, 0x00(%2)\n"
        "lqc2 $vf23, 0x10(%2)\n"
        "lqc2 $vf24, 0x20(%2)\n"
        "lqc2 $vf25, 0x30(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf22x\n"
        "vmadday.xyzw ACC, $vf2, $vf22y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf22z\n"
        "vmaddw.xyzw $vf22, $vf4, $vf22w\n"
        "vmulax.xyzw ACC, $vf1, $vf23x\n"
        "vmadday.xyzw ACC, $vf2, $vf23y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf23z\n"
        "vmaddw.xyzw $vf23, $vf4, $vf23w\n"
        "vmulax.xyzw ACC, $vf1, $vf24x\n"
        "vmadday.xyzw ACC, $vf2, $vf24y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf24z\n"
        "vmaddw.xyzw $vf24, $vf4, $vf24w\n"
        "vmulax.xyzw ACC, $vf1, $vf25x\n"
        "vmadday.xyzw ACC, $vf2, $vf25y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf25z\n"
        "vmaddw.xyzw $vf25, $vf4, $vf25w\n"
        "sqc2 $vf22, 0x00(%0)\n"
        "sqc2 $vf23, 0x10(%0)\n"
        "sqc2 $vf24, 0x20(%0)\n"
        "sqc2 $vf25, 0x30(%0)\n"
        :
        : "r"(m0), "r"(m1), "r"(m2));
}

void fsvu0_ApplyMatrix(float *v0, float (*m0)[4], const float *v1)
{
    asm("lqc2 $vf1, 0x00(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "lqc2 $vf16, 0x00(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf16x\n"
        "vmadday.xyzw ACC, $vf2, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf4, $vf16w\n"
        "sqc2 $vf16, 0x00(%0)\n"
        :
        : "r"(v0), "r"(m0), "r"(v1));
}

void fsvu0_AddVector(float *v0, const float *v1, const float *v2)
{
    asm("lqc2 $vf16, 0x00(%1)\n"
        "lqc2 $vf17, 0x00(%2)\n"
        "vadd.xyz $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x00(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(v2));
}

void fsvu0_SubVector(float *v0, const float *v1, const float *v2)
{
    asm("lqc2 $vf16, 0x00(%1)\n"
        "lqc2 $vf17, 0x00(%2)\n"
        "vsub.xyz $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x00(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(v2));
}

void fsvu0_ScaleVector(float *v0, const float *v1, float s)
{
    asm("lqc2 $vf16, 0x00(%1)\n"
        "qmtc2 %2, $vf31\n"
        "vmulx.xyz $vf16, $vf16, $vf31x\n"
        "sqc2 $vf16, 0x00(%0)\n"
        :
        : "r"(v0), "r"(v1), "r"(s));
}

void fsvu0_OuterProduct(float *op, const float *v0, const float *v1)
{
    asm("lqc2 $vf16, 0x00(%1)\n"
        "lqc2 $vf17, 0x00(%2)\n"
        "vopmula.xyz ACC, $vf16, $vf17\n"
        "vopmsub.xyz $vf16, $vf17, $vf16\n"
        "sqc2 $vf16, 0x00(%0)\n"
        :
        : "r"(op), "r"(v0), "r"(v1));
}

void fsvu0_Normalize(float *v0, const float *v1)
{
    asm("lqc2 $vf16, 0x00(%1)\n"
        "vmul.xyz $vf17, $vf16, $vf16\n"
        "vaddx.z $vf17, $vf17, $vf17x\n"
        "vaddy.z $vf17, $vf17, $vf17y\n"
        "vsqrt Q, $vf17z\n"
        "vwaitq\n"
        "vmulq.xyzw $vf17, $vf0, Q\n"
        "vdiv Q, $vf0w, $vf17w\n"
        "vwaitq\n"
        "vmulq.xyz $vf16, $vf16, Q\n"
        "sqc2 $vf16, 0x00(%0)\n"
        :
        : "r"(v0), "r"(v1));
}
