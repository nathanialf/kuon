#include "fslibvu0.h"













































void fsvu0_CopyVectorF(float *v0, const float *v1)
{
    asm("
        lq $6, 0(%1)
        sq $6, 0(%0)
        " : : "r"(v0), "r"(v1));
}


























































































































































































































































































































































































































































void fsvu0_MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2)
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












void fsvu0_ApplyMatrix(float *v0, sceVu0FMATRIX m0, const float *v1)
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











































































































void fsvu0_AddVector(float *v0, const float *v1, const float *v2)
{
    asm("
        lqc2 $vf16, 0x00(%1)
        lqc2 $vf17, 0x00(%2)
        vadd.xyz $vf16, $vf16, $vf17
        sqc2 $vf16, 0x00(%0)
        " : : "r"(v0), "r"(v1), "r"(v2));
}































void fsvu0_SubVector(float *v0, const float *v1, const float *v2)
{
    asm("
        lqc2 $vf16, 0x00(%1)
        lqc2 $vf17, 0x00(%2)
        vsub.xyz $vf16, $vf16, $vf17
        sqc2 $vf16, 0x00(%0)
        " : : "r"(v0), "r"(v1), "r"(v2));
}
































void fsvu0_ScaleVector(float *v0, const float *v1, float s)
{
    asm("
        lqc2 $vf16, 0x00(%1)
        qmtc2 %2, $vf31
        vmulx.xyz $vf16, $vf16, $vf31x
        sqc2 $vf16, 0x00(%0)
        " : : "r"(v0), "r"(v1), "r"(s));
}

































void fsvu0_OuterProduct(float *op, const float *v0, const float *v1)
{
    asm("
        lqc2 $vf16, 0x00(%1)
        lqc2 $vf17, 0x00(%2)
        vopmula.xyz ACC, $vf16, $vf17
        vopmsub.xyz $vf16, $vf17, $vf16
        sqc2 $vf16, 0x00(%0)
        " : : "r"(op), "r"(v0), "r"(v1));
}









































void fsvu0_Normalize(float *v0, const float *v1)
{
    asm("
        lqc2 $vf16, 0x00(%1)
        vmul.xyz $vf17, $vf16, $vf16
        vaddx.z $vf17, $vf17, $vf17x
        vaddy.z $vf17, $vf17, $vf17y
        vsqrt Q, $vf17z
        vwaitq
        vmulq.xyzw $vf17, $vf0, Q
        vdiv Q, $vf0w, $vf17w
        vwaitq
        vmulq.xyz $vf16, $vf16, Q
        sqc2 $vf16, 0x00(%0)
        " : : "r"(v0), "r"(v1));
}
