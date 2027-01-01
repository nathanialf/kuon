/*
 * SfxMatrix.h
 *
 * Functions on a matrix that the effects and the enemies expand in place. Name derived. That they are
 * not in SfxCommon.h is read from .debug: a static function lists its parameters' types in every file
 * that includes it, and SfxFileIO.c, SfxPLight.c and SfxScriptIF.c have no float[4] of a matrix.
 */
#ifndef SEIMEI_SFXMATRIX_H
#define SEIMEI_SFXMATRIX_H

#include "sce/libvu0.h"
#include "SfxCommon.h"

/* Derived name: the text is fslibvu0.c's. */
static void SFX_ApplyMatrix(float *v0, sceVu0FMATRIX m0, const float *v1)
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

/* A matrix from pitch, yaw and roll, and a position. */
static void MakeMatrixFromAngPos(sceVu0FMATRIX mrx_, const float *ang_,
                                 float *pos_) /* derived name */
{
    SfxCalc_MakeMatrixFromPYR(mrx_, ang_[0], ang_[1], ang_[2]);
    sceVu0CopyVector(mrx_[3], pos_);
}

#endif /* SEIMEI_SFXMATRIX_H */
