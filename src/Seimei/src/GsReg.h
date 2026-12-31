/*
 * GsReg.h
 *
 * GS registers as records of 32-bit fields (TEX0's TH is cut in two at the word boundary). The
 * image does not name its headers: this one's name is derived from its contents.
 */
#ifndef SEIMEI_GSREG_H
#define SEIMEI_GSREG_H

typedef struct {
    unsigned long TBP0 : 14;
    unsigned long TBW : 6;
    unsigned long PSM : 6;
    unsigned long TW : 4;
    unsigned long TH : 4;
    unsigned long TCC : 1;
    unsigned long TFX : 2;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
} GSTEX0; /* derived name */

typedef struct {
    unsigned long LCM : 1;
    unsigned long pad01 : 1;
    unsigned long MXL : 3;
    unsigned long MMAG : 1;
    unsigned long MMIN : 3;
    unsigned long MTBA : 1;
    unsigned long pad10 : 9;
    unsigned long L : 2;
    unsigned long pad21 : 11;
    unsigned long K : 12;
    unsigned long pad44 : 20;
} GSTEX1; /* derived name */

typedef struct {
    unsigned int A : 2;
    unsigned int B : 2;
    unsigned int C : 2;
    unsigned int D : 2;
    unsigned int pad8 : 24;
    unsigned int FIX : 8;
    unsigned int pad40 : 24;
} GSALPHA; /* derived name */

#endif /* SEIMEI_GSREG_H */
