/*
 * eestruct.h: the GS registers a drawing packet carries, as bit fields.
 */
#pragma once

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
} sceGsTex0;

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
} sceGsTex1;
