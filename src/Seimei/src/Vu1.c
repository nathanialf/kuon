#include "Vu1.h"
#include "sce/eeregs.h"

/* libdma.h and libdev.h, as far as this file uses them. */
typedef struct _sceDmaTag {
    unsigned short qwc;
    unsigned char mark;
    unsigned char id;
    struct _sceDmaTag *next;
    unsigned int p[2];
} sceDmaTag;

typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
    unsigned int p1 : 7;
    unsigned int TAG : 16;
} tD_CHCR;

typedef struct {
    tD_CHCR chcr;
    unsigned int p0[3];
    void *madr;
    unsigned int p1[3];
    unsigned int qwc;
    unsigned int p2[3];
    sceDmaTag *tadr;
    unsigned int p3[3];
    void *as0;
    unsigned int p4[3];
    void *as1;
    unsigned int p5[3];
    unsigned int p6[4];
    unsigned int p7[4];
    void *sadr;
    unsigned int p8[3];
} sceDmaChan;

sceDmaChan *sceDmaGetChan(int id);
void sceDmaSend(sceDmaChan *d, void *tag);
void sceDevVif1Reset(void);
void sceDevVu1Reset(void);
void sceDevVu1PutTBit(int val);

void Vu1Init(void)
{
    sceDevVif1Reset();
    sceDevVu1Reset();
    sceDevVu1PutTBit(1);
}

void Vu1SendProg(void)
{
    sceDmaChan *chVif1;

    chVif1 = sceDmaGetChan(1);
    chVif1->chcr.TTE = 1;

    sceDmaSend(chVif1, Vu1ProgMCMatrix);
    sceDmaSend(chVif1, Vu1ProgMCClipAmbi);
    sceDmaSend(chVif1, Vu1ProgMCClipAmbiPLight);
    sceDmaSend(chVif1, Vu1ProgMCJointLight);
    sceDmaSend(chVif1, Vu1ProgMCClipJointLight);
    sceDmaSend(chVif1, Vu1ProgMCShadowMake);
    sceDmaSend(chVif1, Vu1ProgMCShadowDraw);
    sceDmaSend(chVif1, Vu1ProgMCClipJointAmbi);

    while (*D1_CHCR & 0x100) {}
}

unsigned short GetMicroCodeMPG(unsigned int *lpMicroCode)
{
    if (lpMicroCode == Vu1ProgMCClipAmbi) {
        return 0x40;
    }
    if (lpMicroCode == Vu1ProgMCScrollClipAmbi) {
        return 0x40;
    }
    if (lpMicroCode == Vu1ProgMCEnvClipAmbi) {
        return 0x40;
    }
    if (lpMicroCode == Vu1ProgMCClipAmbiPLight) {
        return 0x100;
    }
    if (lpMicroCode == Vu1ProgMCScrollClipAmbiPLight) {
        return 0x100;
    }
    if (lpMicroCode == Vu1ProgMCEnvClipAmbiPLight) {
        return 0x100;
    }
    if (lpMicroCode == Vu1ProgMCClipJointAmbi) {
        return 0x700;
    }
    if (lpMicroCode == Vu1ProgMCClipJointAmbiPLight) {
        return 0x500;
    }
    if (lpMicroCode == Vu1ProgMCJointLight) {
        return 0x200;
    }
    if (lpMicroCode == Vu1ProgMCScrollJointLight) {
        return 0x200;
    }
    if (lpMicroCode == Vu1ProgMCClipJointLight) {
        return 0x300;
    }
    if (lpMicroCode == Vu1ProgMCScrollClipJointLight) {
        return 0x300;
    }
    if (lpMicroCode == Vu1ProgMCMorphClipJointLight) {
        return 0x300;
    }
    if (lpMicroCode == Vu1ProgMCBase) {
        return 0x400;
    }
    if (lpMicroCode == Vu1ProgMCShadowMake) {
        return 0x500;
    }
    if (lpMicroCode == Vu1ProgMCShadowDraw) {
        return 0x600;
    }
    if (lpMicroCode == Vu1ProgMCScissor) {
        return 0x400;
    }
    if (lpMicroCode == Vu1ProgMCScissorTriangle) {
        return 0x700;
    }
    if (lpMicroCode == Vu1ProgMCMulti) {
        return 0x700;
    }

    return 0;
}
