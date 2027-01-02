/*
 * eestruct.h: the GS's general purpose registers as bit fields, in the alphabet's order, and the
 * tag of a GIF packet. The registers this program does not use are here because the places of the
 * used ones in the base's type records ask for them (docs/DECISIONS.md, "What a header held"). Their
 * member names are derived: the hardware's public names of the fields, in the spelling of the rest.
 */
#ifndef SCE_EESTRUCT_H
#define SCE_EESTRUCT_H

typedef struct {
    unsigned long A : 2;
    unsigned long B : 2;
    unsigned long C : 2;
    unsigned long D : 2;
    unsigned long pad08 : 24;
    unsigned long FIX : 8;
    unsigned long pad40 : 24;
} sceGsAlpha;

typedef struct {
    unsigned long SBP : 14;
    unsigned long pad14 : 2;
    unsigned long SBW : 6;
    unsigned long pad22 : 2;
    unsigned long SPSM : 6;
    unsigned long pad30 : 2;
    unsigned long DBP : 14;
    unsigned long pad46 : 2;
    unsigned long DBW : 6;
    unsigned long pad54 : 2;
    unsigned long DPSM : 6;
    unsigned long pad62 : 2;
} sceGsBitbltbuf;

typedef struct {
    unsigned long WMS : 2;
    unsigned long WMT : 2;
    unsigned long MINU : 10;
    unsigned long MAXU : 10;
    unsigned long MINV : 10;
    unsigned long MAXV : 10;
    unsigned long pad44 : 20;
} sceGsClamp;

typedef struct {
    unsigned long CLAMP : 1;
    unsigned long pad01 : 63;
} sceGsColclamp;

typedef struct {
    unsigned long DM00 : 3;
    unsigned long pad03 : 1;
    unsigned long DM01 : 3;
    unsigned long pad07 : 1;
    unsigned long DM02 : 3;
    unsigned long pad11 : 1;
    unsigned long DM03 : 3;
    unsigned long pad15 : 1;
    unsigned long DM10 : 3;
    unsigned long pad19 : 1;
    unsigned long DM11 : 3;
    unsigned long pad23 : 1;
    unsigned long DM12 : 3;
    unsigned long pad27 : 1;
    unsigned long DM13 : 3;
    unsigned long pad31 : 1;
    unsigned long DM20 : 3;
    unsigned long pad35 : 1;
    unsigned long DM21 : 3;
    unsigned long pad39 : 1;
    unsigned long DM22 : 3;
    unsigned long pad43 : 1;
    unsigned long DM23 : 3;
    unsigned long pad47 : 1;
    unsigned long DM30 : 3;
    unsigned long pad51 : 1;
    unsigned long DM31 : 3;
    unsigned long pad55 : 1;
    unsigned long DM32 : 3;
    unsigned long pad59 : 1;
    unsigned long DM33 : 3;
    unsigned long pad63 : 1;
} sceGsDimx;

typedef struct {
    unsigned long DTHE : 1;
    unsigned long pad01 : 63;
} sceGsDthe;

typedef struct {
    unsigned long FBA : 1;
    unsigned long pad01 : 63;
} sceGsFba;

typedef struct {
    unsigned long pad00;
} sceGsFinish;

typedef struct {
    unsigned long pad00 : 56;
    unsigned long F : 8;
} sceGsFog;

typedef struct {
    unsigned long FCR : 8;
    unsigned long FCG : 8;
    unsigned long FCB : 8;
    unsigned long pad24 : 40;
} sceGsFogcol;

typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} sceGsFrame;

typedef struct {
    unsigned long TBP1 : 14;
    unsigned long TBW1 : 6;
    unsigned long TBP2 : 14;
    unsigned long TBW2 : 6;
    unsigned long TBP3 : 14;
    unsigned long TBW3 : 6;
    unsigned long pad60 : 4;
} sceGsMiptbp1;

typedef struct {
    unsigned long TBP4 : 14;
    unsigned long TBW4 : 6;
    unsigned long TBP5 : 14;
    unsigned long TBW5 : 6;
    unsigned long TBP6 : 14;
    unsigned long TBW6 : 6;
    unsigned long pad60 : 4;
} sceGsMiptbp2;

typedef struct {
    unsigned long PABE : 1;
    unsigned long pad01 : 63;
} sceGsPabe;

typedef struct {
    unsigned long PRIM : 3;
    unsigned long IIP : 1;
    unsigned long TME : 1;
    unsigned long FGE : 1;
    unsigned long ABE : 1;
    unsigned long AA1 : 1;
    unsigned long FST : 1;
    unsigned long CTXT : 1;
    unsigned long FIX : 1;
    unsigned long pad11 : 53;
} sceGsPrim;

typedef struct {
    unsigned long pad00 : 3;
    unsigned long IIP : 1;
    unsigned long TME : 1;
    unsigned long FGE : 1;
    unsigned long ABE : 1;
    unsigned long AA1 : 1;
    unsigned long FST : 1;
    unsigned long CTXT : 1;
    unsigned long FIX : 1;
    unsigned long pad11 : 53;
} sceGsPrmode;

typedef struct {
    unsigned long AC : 1;
    unsigned long pad01 : 63;
} sceGsPrmodecont;

typedef struct {
    unsigned int R : 8;
    unsigned int G : 8;
    unsigned int B : 8;
    unsigned int A : 8;
    float Q;
} sceGsRgbaq;

typedef struct {
    unsigned long MSK : 2;
    unsigned long pad02 : 62;
} sceGsScanmsk;

typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} sceGsScissor;

typedef struct {
    unsigned long ID : 32;
    unsigned long IDMSK : 32;
} sceGsSignal;

typedef struct {
    unsigned long S : 32;
    unsigned long T : 32;
} sceGsSt;

typedef struct {
    unsigned long ATE : 1;
    unsigned long ATST : 3;
    unsigned long AREF : 8;
    unsigned long AFAIL : 2;
    unsigned long DATE : 1;
    unsigned long DATM : 1;
    unsigned long ZTE : 1;
    unsigned long ZTST : 2;
    unsigned long pad19 : 45;
} sceGsTest;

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

typedef struct {
    unsigned long pad00 : 20;
    unsigned long PSM : 6;
    unsigned long pad26 : 11;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
} sceGsTex2;

typedef struct {
    unsigned long TA0 : 8;
    unsigned long pad08 : 7;
    unsigned long AEM : 1;
    unsigned long pad16 : 16;
    unsigned long TA1 : 8;
    unsigned long pad40 : 24;
} sceGsTexa;

typedef struct {
    unsigned long CBW : 6;
    unsigned long COU : 6;
    unsigned long COV : 10;
    unsigned long pad22 : 42;
} sceGsTexclut;

typedef struct {
    unsigned long XDR : 2;
    unsigned long pad02 : 62;
} sceGsTrxdir;

typedef struct {
    unsigned long SSAX : 11;
    unsigned long pad11 : 5;
    unsigned long SSAY : 11;
    unsigned long pad27 : 5;
    unsigned long DSAX : 11;
    unsigned long pad43 : 5;
    unsigned long DSAY : 11;
    unsigned long DIR : 2;
    unsigned long pad61 : 3;
} sceGsTrxpos;

typedef struct {
    unsigned long RRW : 12;
    unsigned long pad12 : 20;
    unsigned long RRH : 12;
    unsigned long pad44 : 20;
} sceGsTrxreg;

typedef struct {
    unsigned long U : 14;
    unsigned long pad14 : 2;
    unsigned long V : 14;
    unsigned long pad30 : 34;
} sceGsUv;

typedef struct {
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} sceGsXyoffset;

typedef struct {
    unsigned long X : 16;
    unsigned long Y : 16;
    unsigned long Z : 32;
} sceGsXyz;

typedef struct {
    unsigned long X : 16;
    unsigned long Y : 16;
    unsigned long Z : 24;
    unsigned long F : 8;
} sceGsXyzf;

typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} sceGsZbuf;

typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} sceGifTag;

#endif /* SCE_EESTRUCT_H */
