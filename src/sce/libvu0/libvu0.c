/* libvu0.a(libvu0.o): vector and matrix arithmetic on VU0 in macro mode.  Each
   function holds the interrupts off, since handlers use VU0's registers too. */
#include <eekernel.h>
#include <eeregs.h>
#include <libvu0.h>

typedef int quad __attribute__((mode(TI))); /* derived name */

static char __ps2_libinfo__[16] = "PsIIlibvu0  2800";

void sceVu0ApplyMatrix(sceVu0FVECTOR dst, sceVu0FMATRIX m, sceVu0FVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x10(%1)\n"
                         "lqc2 $vf6, 0x20(%1)\n"
                         "lqc2 $vf7, 0x30(%1)\n"
                         "lqc2 $vf8, 0x00(%2)\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                         "sqc2 $vf9, 0x00(%0)"
                         :
                         : "r"(dst), "r"(m), "r"(src)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0MulMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x10(%1)\n"
                         "lqc2 $vf6, 0x20(%1)\n"
                         "lqc2 $vf7, 0x30(%1)\n"
                         "li $7, 4\n"
                         "_loopMulMatrix:\n"
                         "lqc2 $vf8, 0x00(%2)\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                         "sqc2 $vf9, 0x00(%0)\n"
                         "addi $7, $7, -1\n"
                         "addi %2, %2, 0x10\n"
                         "bne $0, $7, _loopMulMatrix\n"
                         "addi %0, %0, 0x10\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(m0), "r"(m1)
                         : "$7", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0OuterProduct(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "vopmula.xyz ACC, $vf4, $vf5\n"
                         "vopmsub.xyz $vf6, $vf5, $vf4\n"
                         "vsub.w $vf6, $vf6, $vf6\n"
                         "sqc2 $vf6, 0x00(%0)"
                         :
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

float sceVu0InnerProduct(sceVu0FVECTOR a, sceVu0FVECTOR b)
{
    int eie;
    float ret;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "vmul.xyz $vf5, $vf4, $vf5\n"
                         "vaddy.x $vf5, $vf5, $vf5y\n"
                         "vaddz.x $vf5, $vf5, $vf5z\n"
                         "qmfc2 $2, $vf5\n"
                         "mtc1 $2, %0\n"
                         ".set reorder"
                         : "=f"(ret)
                         : "r"(a), "r"(b)
                         : "$2");
    if (eie) {
        EIntr();
    }
    return ret;
}

void sceVu0Normalize(sceVu0FVECTOR dst, sceVu0FVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "vmul.xyz $vf5, $vf4, $vf4\n"
                         "vaddy.x $vf5, $vf5, $vf5y\n"
                         "vaddz.x $vf5, $vf5, $vf5z\n"
                         "vsqrt Q, $vf5x\n"
                         "vwaitq\n"
                         "vaddq.x $vf5, $vf0, Q\n"
                         "vnop\n"
                         "vnop\n"
                         "vdiv Q, $vf0w, $vf5x\n"
                         "vsub.xyzw $vf6, $vf0, $vf0\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf6, $vf4, Q\n"
                         "sqc2 $vf6, 0x00(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0TransposeMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lq $8, 0x00(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "lq $11, 0x30(%1)\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "sq $8, 0x00(%0)\n"
                         "sq $9, 0x10(%0)\n"
                         "sq $10, 0x20(%0)\n"
                         "sq $11, 0x30(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    if (eie) {
        EIntr();
    }
}

/* inverts a rotation with a translation */
void sceVu0InversMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lq $8, 0x00(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "lqc2 $vf4, 0x30(%1)\n"
                         "vmove.xyzw $vf5, $vf4\n"
                         "vsub.xyz $vf4, $vf4, $vf4\n"
                         "vmove.xyzw $vf9, $vf4\n"
                         "qmfc2 $11, $vf4\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "qmtc2 $8, $vf6\n"
                         "qmtc2 $9, $vf7\n"
                         "qmtc2 $10, $vf8\n"
                         "vmulax.xyz ACC, $vf6, $vf5x\n"
                         "vmadday.xyz ACC, $vf7, $vf5y\n"
                         "vmaddz.xyz $vf4, $vf8, $vf5z\n"
                         "vsub.xyz $vf4, $vf9, $vf4\n"
                         "sq $8, 0x00(%0)\n"
                         "sq $9, 0x10(%0)\n"
                         "sq $10, 0x20(%0)\n"
                         "sqc2 $vf4, 0x30(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src)
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0DivVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float q)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf5\n"
                         "vdiv Q, $vf0w, $vf5x\n"
                         "vwaitq\n"
                         "vmulq.xyzw $vf4, $vf4, Q\n"
                         "sqc2 $vf4, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(q)
                         : "$8", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0DivVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src, float q)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf5\n"
                         "vdiv Q, $vf0w, $vf5x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf4, $vf4, Q\n"
                         "sqc2 $vf4, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(q)
                         : "$8", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0InterVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b, float t)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2 $8, $vf6\n"
                         "vaddw.x $vf7, $vf0, $vf0w\n"
                         "vsub.x $vf8, $vf7, $vf6\n"
                         "vmulax.xyzw ACC, $vf4, $vf6x\n"
                         "vmaddx.xyzw $vf9, $vf5, $vf8x\n"
                         "sqc2 $vf9, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0AddVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "vadd.xyzw $vf6, $vf4, $vf5\n"
                         "sqc2 $vf6, 0x00(%0)"
                         :
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0SubVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "vsub.xyzw $vf6, $vf4, $vf5\n"
                         "sqc2 $vf6, 0x00(%0)"
                         :
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0MulVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "vmul.xyzw $vf6, $vf4, $vf5\n"
                         "sqc2 $vf6, 0x00(%0)"
                         :
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0ScaleVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float scale)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf5\n"
                         "vmulx.xyzw $vf6, $vf4, $vf5x\n"
                         "sqc2 $vf6, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(scale)
                         : "$8", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0TransMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, sceVu0FVECTOR tv)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%2)\n"
                         "lqc2 $vf5, 0x30(%1)\n"
                         "lq $7, 0x00(%1)\n"
                         "lq $8, 0x10(%1)\n"
                         "lq $9, 0x20(%1)\n"
                         "vadd.xyz $vf5, $vf5, $vf4\n"
                         "sq $7, 0x00(%0)\n"
                         "sq $8, 0x10(%0)\n"
                         "sq $9, 0x20(%0)\n"
                         "sqc2 $vf5, 0x30(%0)"
                         :
                         : "r"(dst), "r"(src), "r"(tv)
                         : "$7", "$8", "$9", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0CopyVector(sceVu0FVECTOR dst, sceVu0FVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lq $6, 0x00(%1)\n"
                         "sq $6, 0x00(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "$6", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0CopyMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lq $6, 0x00(%1)\n"
                         "lq $7, 0x10(%1)\n"
                         "lq $8, 0x20(%1)\n"
                         "lq $9, 0x30(%1)\n"
                         "sq $6, 0x00(%0)\n"
                         "sq $7, 0x10(%0)\n"
                         "sq $8, 0x20(%0)\n"
                         "sq $9, 0x30(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "$6", "$7", "$8", "$9", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0FTOI4Vector(sceVu0IVECTOR dst, sceVu0FVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "vftoi4.xyzw $vf5, $vf4\n"
                         "sqc2 $vf5, 0x00(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0FTOI0Vector(sceVu0IVECTOR dst, sceVu0FVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "vftoi0.xyzw $vf5, $vf4\n"
                         "sqc2 $vf5, 0x00(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0ITOF4Vector(sceVu0FVECTOR dst, sceVu0IVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "vitof4.xyzw $vf5, $vf4\n"
                         "sqc2 $vf5, 0x00(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0ITOF0Vector(sceVu0FVECTOR dst, sceVu0IVECTOR src)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("lqc2 $vf4, 0x00(%1)\n"
                         "vitof0.xyzw $vf5, $vf4\n"
                         "sqc2 $vf5, 0x00(%0)"
                         :
                         : "r"(dst), "r"(src)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0UnitMatrix(sceVu0FMATRIX m)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__("vsub.xyzw $vf4, $vf0, $vf0\n"
                         "vadd.w $vf4, $vf4, $vf0\n"
                         "vmr32.xyzw $vf5, $vf4\n"
                         "vmr32.xyzw $vf6, $vf5\n"
                         "vmr32.xyzw $vf7, $vf6\n"
                         "sqc2 $vf4, 0x30(%0)\n"
                         "sqc2 $vf5, 0x20(%0)\n"
                         "sqc2 $vf6, 0x10(%0)\n"
                         "sqc2 $vf7, 0x00(%0)"
                         :
                         : "r"(m)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

/* the sine and cosine of vf6x, an angle less than a quarter turn from zero, in
   vf4x and vf4y, by the odd Taylor terms up to the ninth; a3 is not 0 when the
   cosine is negative.  Called by the statements of the three functions below,
   which keep ra in a2.  S5432 is the coefficients -1/3!, 1/5!, -1/7! and 1/9!,
   the last first. */
static void _sceVu0ecossin(void)
{
    __asm__ __volatile__(".set noreorder\n"
                         ".data\n"
                         ".align 4\n"
                         "S5432:\n"
                         ".float 2.601887e-06, -0.00019807414, 0.0083330255, -0.16666657\n"
                         ".text\n"
                         "la $8, S5432\n"
                         "lqc2 $vf5, 0x00($8)\n"
                         "vmr32.w $vf6, $vf6\n"
                         "vaddx.x $vf4, $vf0, $vf6x\n"
                         "vmul.x $vf6, $vf6, $vf6\n"
                         "vmulx.yzw $vf4, $vf4, $vf0x\n"
                         "vmulw.xyzw $vf8, $vf5, $vf6w\n"
                         "vsub.xyzw $vf5, $vf0, $vf0\n"
                         "vmulx.xyzw $vf8, $vf8, $vf6x\n"
                         "vmulx.xyz $vf8, $vf8, $vf6x\n"
                         "vaddw.x $vf4, $vf4, $vf8w\n"
                         "vmulx.xy $vf8, $vf8, $vf6x\n"
                         "vaddz.x $vf4, $vf4, $vf8z\n"
                         "vmulx.x $vf8, $vf8, $vf6x\n"
                         "vaddy.x $vf4, $vf4, $vf8y\n"
                         "vaddx.x $vf4, $vf4, $vf8x\n"
                         "vaddx.xy $vf4, $vf5, $vf4x\n"
                         "vmul.x $vf7, $vf4, $vf4\n"
                         "vsubx.w $vf7, $vf0, $vf7x\n"
                         "vsqrt Q, $vf7w\n"
                         "vwaitq\n"
                         "bnez $7, _ecossin_01\n"
                         "vaddq.x $vf7, $vf0, Q\n"
                         "b _ecossin_02\n"
                         "vaddx.x $vf4, $vf5, $vf7x\n"
                         "_ecossin_01:\n"
                         "vsubx.x $vf4, $vf5, $vf7x\n"
                         "_ecossin_02:\n"
                         ".set reorder"
                         :
                         :
                         : "$8");
}

void sceVu0RotMatrixZ(sceVu0FMATRIX dst, sceVu0FMATRIX src, float rz)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "mtc1 $0, $f0\n"
                         "c.lt.s %2, $f0\n"
                         "li.s $f0, 1.57079637\n"
                         "bc1f _RotMatrixZ_01\n"
                         "nop\n"
                         "add.s %2, $f0, %2\n"
                         "j _RotMatrixZ_02\n"
                         "li $7, 1\n"
                         "_RotMatrixZ_01:\n"
                         "sub.s %2, $f0, %2\n"
                         "move $7, $0\n"
                         "_RotMatrixZ_02:\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf6\n"
                         "move $6, $31\n"
                         "jal _sceVu0ecossin\n"
                         "nop\n"
                         "move $31, $6\n"
                         "vmove.xyzw $vf6, $vf5\n"
                         "vmove.xyzw $vf7, $vf5\n"
                         "vmove.xyzw $vf9, $vf0\n"
                         "vsub.xyz $vf9, $vf9, $vf9\n"
                         "vmr32.xyzw $vf8, $vf9\n"
                         "vsub.zw $vf4, $vf4, $vf4\n"
                         "vaddx.y $vf6, $vf5, $vf4x\n"
                         "vaddy.x $vf6, $vf5, $vf4y\n"
                         "vsubx.x $vf7, $vf5, $vf4x\n"
                         "vaddy.y $vf7, $vf5, $vf4y\n"
                         "li $7, 4\n"
                         "_loopRotMatrixZ:\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "vmulax.xyzw ACC, $vf6, $vf4x\n"
                         "vmadday.xyzw ACC, $vf7, $vf4y\n"
                         "vmaddaz.xyzw ACC, $vf8, $vf4z\n"
                         "vmaddw.xyzw $vf5, $vf9, $vf4w\n"
                         "sqc2 $vf5, 0x00(%0)\n"
                         "addi $7, $7, -1\n"
                         "addi %1, %1, 0x10\n"
                         "bne $0, $7, _loopRotMatrixZ\n"
                         "addi %0, %0, 0x10\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(rz)
                         : "$6", "$7", "$8", "$f0", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0RotMatrixX(sceVu0FMATRIX dst, sceVu0FMATRIX src, float rx)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "mtc1 $0, $f0\n"
                         "c.lt.s %2, $f0\n"
                         "li.s $f0, 1.57079637\n"
                         "bc1f _RotMatrixX_01\n"
                         "nop\n"
                         "add.s %2, $f0, %2\n"
                         "j _RotMatrixX_02\n"
                         "li $7, 1\n"
                         "_RotMatrixX_01:\n"
                         "sub.s %2, $f0, %2\n"
                         "move $7, $0\n"
                         "_RotMatrixX_02:\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf6\n"
                         "move $6, $31\n"
                         "jal _sceVu0ecossin\n"
                         "nop\n"
                         "move $31, $6\n"
                         "vmove.xyzw $vf6, $vf5\n"
                         "vmove.xyzw $vf7, $vf5\n"
                         "vmove.xyzw $vf8, $vf5\n"
                         "vmove.xyzw $vf9, $vf5\n"
                         "vaddw.x $vf6, $vf5, $vf0w\n"
                         "vaddw.w $vf9, $vf5, $vf0w\n"
                         "vsub.zw $vf4, $vf4, $vf4\n"
                         "vaddx.z $vf7, $vf5, $vf4x\n"
                         "vaddy.y $vf7, $vf5, $vf4y\n"
                         "vsubx.y $vf8, $vf5, $vf4x\n"
                         "vaddy.z $vf8, $vf5, $vf4y\n"
                         "li $7, 4\n"
                         "_loopRotMatrixX:\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "vmulax.xyzw ACC, $vf6, $vf4x\n"
                         "vmadday.xyzw ACC, $vf7, $vf4y\n"
                         "vmaddaz.xyzw ACC, $vf8, $vf4z\n"
                         "vmaddw.xyzw $vf5, $vf9, $vf4w\n"
                         "sqc2 $vf5, 0x00(%0)\n"
                         "addi $7, $7, -1\n"
                         "addi %1, %1, 0x10\n"
                         "bne $0, $7, _loopRotMatrixX\n"
                         "addi %0, %0, 0x10\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(rx)
                         : "$6", "$7", "$8", "$f0", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0RotMatrixY(sceVu0FMATRIX dst, sceVu0FMATRIX src, float ry)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "mtc1 $0, $f0\n"
                         "c.lt.s %2, $f0\n"
                         "li.s $f0, 1.57079637\n"
                         "bc1f _RotMatrixY_01\n"
                         "nop\n"
                         "add.s %2, $f0, %2\n"
                         "j _RotMatrixY_02\n"
                         "li $7, 1\n"
                         "_RotMatrixY_01:\n"
                         "sub.s %2, $f0, %2\n"
                         "move $7, $0\n"
                         "_RotMatrixY_02:\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf6\n"
                         "move $6, $31\n"
                         "jal _sceVu0ecossin\n"
                         "nop\n"
                         "move $31, $6\n"
                         "vmove.xyzw $vf6, $vf5\n"
                         "vmove.xyzw $vf7, $vf5\n"
                         "vmove.xyzw $vf8, $vf5\n"
                         "vmove.xyzw $vf9, $vf5\n"
                         "vaddw.y $vf7, $vf5, $vf0w\n"
                         "vaddw.w $vf9, $vf5, $vf0w\n"
                         "vsub.zw $vf4, $vf4, $vf4\n"
                         "vsubx.z $vf6, $vf5, $vf4x\n"
                         "vaddy.x $vf6, $vf5, $vf4y\n"
                         "vaddx.x $vf8, $vf5, $vf4x\n"
                         "vaddy.z $vf8, $vf5, $vf4y\n"
                         "li $7, 4\n"
                         "_loopRotMatrixY:\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "vmulax.xyzw ACC, $vf6, $vf4x\n"
                         "vmadday.xyzw ACC, $vf7, $vf4y\n"
                         "vmaddaz.xyzw ACC, $vf8, $vf4z\n"
                         "vmaddw.xyzw $vf5, $vf9, $vf4w\n"
                         "sqc2 $vf5, 0x00(%0)\n"
                         "addi $7, $7, -1\n"
                         "addi %1, %1, 0x10\n"
                         "bne $0, $7, _loopRotMatrixY\n"
                         "addi %0, %0, 0x10\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(ry)
                         : "$6", "$7", "$8", "$f0", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0RotMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, sceVu0FVECTOR rot)
{
    sceVu0RotMatrixZ(dst, src, rot[2]);
    sceVu0RotMatrixY(dst, dst, rot[1]);
    sceVu0RotMatrixX(dst, dst, rot[0]);
}

void sceVu0ClampVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float min, float max)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "mfc1 $8, %2\n"
                         "mfc1 $9, %3\n"
                         "lqc2 $vf6, 0x00(%1)\n"
                         "qmtc2 $8, $vf4\n"
                         "qmtc2 $9, $vf5\n"
                         "vmaxx.xyzw $vf6, $vf6, $vf4x\n"
                         "vminix.xyzw $vf6, $vf6, $vf5x\n"
                         "sqc2 $vf6, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(min), "f"(max)
                         : "$8", "$9", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd)
{
    sceVu0FMATRIX t;
    sceVu0FVECTOR xd;

    sceVu0UnitMatrix(t);
    sceVu0OuterProduct(xd, yd, zd);
    sceVu0Normalize(t[0], xd);
    sceVu0Normalize(t[2], zd);
    sceVu0OuterProduct(t[1], t[2], t[0]);
    sceVu0TransMatrix(t, t, p);
    sceVu0InversMatrix(m, t);
}

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)
{
    sceVu0FVECTOR t;

    sceVu0ScaleVector(t, l0, -1.0f);
    sceVu0Normalize(m[0], t);
    sceVu0ScaleVector(t, l1, -1.0f);
    sceVu0Normalize(m[1], t);
    sceVu0ScaleVector(t, l2, -1.0f);
    sceVu0Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2,
                            sceVu0FVECTOR a)
{
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}

void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
                            float zmin, float zmax, float nearz, float farz)
{
    sceVu0FMATRIX t;
    float p;
    float q;

    q = ((-zmax) * nearz + zmin * farz) / (-nearz + farz);
    p = ((farz * nearz) * (-zmin + zmax)) / (-nearz + farz);

    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    sceVu0UnitMatrix(t);
    t[0][0] = ax;
    t[1][1] = ay;
    t[2][2] = p;
    t[3][0] = cx;
    t[3][1] = cy;
    t[3][2] = q;
    sceVu0MulMatrix(m, t, m);
}

void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, int mode, float a, float b, float c)
{
    if (mode != 0) {
        float p0 = lp[0];
        float p1 = lp[1];
        float p2 = lp[2];
        float d;

        d = 1.0f - (a * p0 + b * p1 + c * p2);
        m[0][0] = a * p0 + d;
        m[1][0] = b * p0;
        m[2][0] = c * p0;
        m[3][0] = -p0;
        m[0][1] = a * p1;
        m[1][1] = b * p1 + d;
        m[2][1] = c * p1;
        m[3][1] = -p1;
        m[0][2] = a * p2;
        m[1][2] = b * p2;
        m[2][2] = c * p2 + d;
        m[3][2] = -p2;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - 1.0f;
    } else {
        float p0 = lp[0];
        float p1 = lp[1];
        float p2 = lp[2];
        float d = a * p0 + b * p1 + c * p2;
        float k = -1.0f / d;
        m[0][0] = k * (a * p0 - d);
        m[1][0] = k * (b * p0);
        m[2][0] = k * (c * p0);
        m[3][0] = k * (-p0);
        m[0][1] = k * (a * p1);
        m[1][1] = k * (b * p1 - d);
        m[2][1] = k * (c * p1);
        m[3][1] = k * (-p1);
        m[0][2] = k * (a * p2);
        m[1][2] = k * (b * p2);
        m[2][2] = k * (c * p2 - d);
        m[3][2] = k * (-p2);
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = k * (-d);
    }
}

/* transforms n points and divides by w, to fixed point with 4 fraction bits;
   z and w to integers when mode is set */
void sceVu0RotTransPersN(sceVu0IVECTOR *dst, sceVu0FMATRIX m, sceVu0FVECTOR *src, int n, int mode)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x10(%1)\n"
                         "lqc2 $vf6, 0x20(%1)\n"
                         "lqc2 $vf7, 0x30(%1)\n"
                         "_rotTPN_loop:\n"
                         "lqc2 $vf8, 0x00(%2)\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                         "vdiv Q, $vf0w, $vf9w\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf9, $vf9, Q\n"
                         "beqz %4, _rotTPN\n"
                         "vftoi4.xyzw $vf10, $vf9\n"
                         "vftoi0.zw $vf10, $vf9\n"
                         "_rotTPN:\n"
                         "sqc2 $vf10, 0x00(%0)\n"
                         "addi %3, %3, -1\n"
                         "addi %2, %2, 0x10\n"
                         "bne $0, %3, _rotTPN_loop\n"
                         "addi %0, %0, 0x10\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(m), "r"(src), "r"(n), "r"(mode)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

/* the same for one point */
void sceVu0RotTransPers(sceVu0IVECTOR dst, sceVu0FMATRIX m, sceVu0FVECTOR src, int mode)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x10(%1)\n"
                         "lqc2 $vf6, 0x20(%1)\n"
                         "lqc2 $vf7, 0x30(%1)\n"
                         "lqc2 $vf8, 0x00(%2)\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                         "vdiv Q, $vf0w, $vf9w\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf9, $vf9, Q\n"
                         "beqz %3, _rotTP\n"
                         "vftoi4.xyzw $vf10, $vf9\n"
                         "vftoi0.zw $vf10, $vf9\n"
                         "_rotTP:\n"
                         "sqc2 $vf10, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(m), "r"(src), "r"(mode)
                         : "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0CopyVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void sceVu0InterVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b, float t)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "lqc2 $vf5, 0x00(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2 $8, $vf6\n"
                         "vmove.w $vf9, $vf4\n"
                         "vaddw.x $vf7, $vf0, $vf0w\n"
                         "vsub.x $vf8, $vf7, $vf6\n"
                         "vmulax.xyz ACC, $vf4, $vf6x\n"
                         "vmaddx.xyz $vf9, $vf5, $vf8x\n"
                         "sqc2 $vf9, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
    if (eie) {
        EIntr();
    }
}

void sceVu0ScaleVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src, float scale)
{
    int eie;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf4, 0x00(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2 $8, $vf5\n"
                         "vmulx.xyz $vf4, $vf4, $vf5x\n"
                         "sqc2 $vf4, 0x00(%0)\n"
                         ".set reorder"
                         :
                         : "r"(dst), "r"(src), "f"(scale)
                         : "$8", "memory");
    if (eie) {
        EIntr();
    }
}

/* answers whether a screen point is off the 4096 by 4096 screen, by the sticky
   sign and zero flags of VU0's status */
int sceVu0ClipScreen(sceVu0FVECTOR v)
{
    int eie;
    int ret;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "vsub.xyzw $vf4, $vf0, $vf0\n"
                         "lui %0, 0x4580\n"
                         "dsll %0, %0, 16\n"
                         "ori %0, %0, 0x4580\n"
                         "dsll %0, %0, 16\n"
                         "lqc2 $vf7, 0x00(%1)\n"
                         "qmtc2 %0, $vf6\n"
                         "ctc2 $0, $vi16\n"
                         "vsub.xyw $vf5, $vf7, $vf4\n"
                         "vsub.xy $vf5, $vf6, $vf7\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "cfc2 %0, $vi16\n"
                         "andi %0, %0, 0xC0\n"
                         ".set reorder"
                         : "=&r"(ret)
                         : "r"(v));
    if (eie) {
        EIntr();
    }
    return ret;
}

/* the same for the three points of a triangle */
int sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
    int eie;
    int ret;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "vsub.xyzw $vf4, $vf0, $vf0\n"
                         "lui %0, 0x4580\n"
                         "dsll %0, %0, 16\n"
                         "ori %0, %0, 0x4580\n"
                         "dsll %0, %0, 16\n"
                         "lqc2 $vf6, 0x00(%1)\n"
                         "lqc2 $vf8, 0x00(%2)\n"
                         "lqc2 $vf9, 0x00(%3)\n"
                         "qmtc2 %0, $vf7\n"
                         "ctc2 $0, $vi16\n"
                         "vsub.xyw $vf5, $vf6, $vf4\n"
                         "vsub.xy $vf5, $vf7, $vf6\n"
                         "vsub.xyw $vf5, $vf8, $vf4\n"
                         "vsub.xy $vf5, $vf7, $vf8\n"
                         "vsub.xyw $vf5, $vf9, $vf4\n"
                         "vsub.xy $vf5, $vf7, $vf9\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "cfc2 %0, $vi16\n"
                         "andi %0, %0, 0xC0\n"
                         ".set reorder"
                         : "=&r"(ret)
                         : "r"(v0), "r"(v1), "r"(v2));
    if (eie) {
        EIntr();
    }
    return ret;
}

/* answers 1 when none of n points is inside the clip box */
int sceVu0ClipAll(sceVu0FVECTOR min, sceVu0FVECTOR max, sceVu0FMATRIX m, sceVu0FVECTOR *v, int n)
{
    int eie;
    int ret;

    eie = DIntr();
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 $vf8, 0x00(%4)\n"
                         "lqc2 $vf4, 0x00(%3)\n"
                         "lqc2 $vf5, 0x10(%3)\n"
                         "lqc2 $vf6, 0x20(%3)\n"
                         "lqc2 $vf7, 0x30(%3)\n"
                         "lqc2 $vf9, 0x00(%1)\n"
                         "lqc2 $vf10, 0x00(%2)\n"
                         "lqc2 $vf11, 0x00(%1)\n"
                         "lqc2 $vf12, 0x00(%2)\n"
                         "loop_clip_all:\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf8, $vf7, $vf8w\n"
                         "vmulw.xyz $vf11, $vf9, $vf8w\n"
                         "vmulw.xyz $vf12, $vf10, $vf8w\n"
                         "vnop\n"
                         "vnop\n"
                         "ctc2 $0, $vi16\n"
                         "vsub.xyw $vf11, $vf8, $vf11\n"
                         "vsub.xyw $vf12, $vf12, $vf8\n"
                         "vmove.w $vf11, $vf9\n"
                         "vmove.w $vf12, $vf10\n"
                         "vnop\n"
                         "addi %4, %4, 0x10\n"
                         "lqc2 $vf8, 0x00(%4)\n"
                         "addi %5, %5, -1\n"
                         "cfc2 %0, $vi16\n"
                         "andi %0, %0, 0xC0\n"
                         "beqz %0, end_clip_all\n"
                         "nop\n"
                         "bne $0, %5, loop_clip_all\n"
                         "nop\n"
                         "addi %0, $0, 1\n"
                         "end_clip_all:\n"
                         ".set reorder"
                         : "=&r"(ret)
                         : "r"(min), "r"(max), "r"(m), "r"(v), "r"(n));
    if (eie) {
        EIntr();
    }
    return ret;
}

/* resets VIF0 and VU0.  The packet it writes to VIF0 is STCYCL with both lengths
   4, STMASK, whose operand is the next word, STMOD 0 and ITOP 0, then NOPs. */
void sceVpu0Reset(void)
{
    static unsigned int init_vif_regs[8] __attribute__((aligned(16))) = {
        0x01000404, 0x20000000, 0x00000000, 0x05000000,
        0x04000000, 0x00000000, 0x00000000, 0x00000000,
    };
    int eie;

    eie = DIntr();
    *VIF0_MARK = 0;
    *VIF0_ERR = 0;
    *VIF0_FBRST = 1;
    __asm__ __volatile__("cfc2 $8, $vi28\n\tori $8, $8, 0x2\n\tctc2 $8, $vi28\n\tsync.p"
                         :
                         :
                         : "$8", "memory");
    /* volatile: the FIFO takes each quadword as it is written */
    *(volatile quad *)VIF0_FIFO = ((quad *)init_vif_regs)[0];
    *(volatile quad *)VIF0_FIFO = ((quad *)init_vif_regs)[1]; /* volatile: the same */
    if (eie) {
        EIntr();
    }
}
