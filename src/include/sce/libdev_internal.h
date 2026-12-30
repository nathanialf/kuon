/*
 * libdev_internal.h  (derived name: the file name is ours)
 *
 * What the VU1 device functions share. VU1's registers are read and written
 * through VU0, in whose memory they appear from quadword 1024 up.
 */
#ifndef SCE_LIBDEV_LIBDEV_INTERNAL_H
#define SCE_LIBDEV_LIBDEV_INTERNAL_H

typedef unsigned int u_long128 __attribute__((mode(TI)));

/* a quadword of VU0 memory, by the width it is read at */
typedef union { /* field names derived */
    u_long128 q;
    unsigned long d[2];
    unsigned int w[4];
    unsigned short h[8];
} VuQword; /* derived name */

/* where VU1's registers are in VU0 memory, in quadwords */
#define VU1_VF 1024     /* derived name */
#define VU1_VI 1056     /* derived name */
#define VU1_STATUS 1072 /* derived name */
#define VU1_MAC 1073    /* derived name */
#define VU1_CLIP 1074   /* derived name */
#define VU1_R 1076      /* derived name */
#define VU1_I 1077      /* derived name */
#define VU1_Q 1078      /* derived name */
#define VU1_TPC 1079    /* derived name */

/* VU1's registers as sceDevVu1GetCnd saves them */
typedef struct {           /* field names derived */
    VuQword vf[32];        /* 0x000 */
    unsigned int status;   /* 0x200 */
    unsigned int mac;      /* 0x204 */
    unsigned int clip;     /* 0x208 */
    unsigned int r;        /* 0x20C */
    unsigned int i;        /* 0x210 */
    unsigned int q;        /* 0x214 */
    unsigned int tpc;      /* 0x218 */
    unsigned short vi[16]; /* 0x21C */
} Vu1State;                /* derived name */

int sceVuCheckBusy(void);
void sceVu0MemWriteQ(unsigned short addr, VuQword val);
VuQword sceVu0MemReadQ(unsigned short addr);

void sceDevVu1Reset(void);
int sceDevVu1Pause(void);
int sceDevVu1Continue(void);
void sceDevVu1PutDBit(int on);
void sceDevVu1PutTBit(int on);
int sceDevVu1GetDBit(void);
int sceDevVu1GetTBit(void);
void sceDevVu1Exec(unsigned short addr);
unsigned short sceDevVu1GetTpc(void);
int sceDevVu1GetCnd(Vu1State *st);
int sceDevVu1PutCnd(Vu1State *st);

#endif /* SCE_LIBDEV_LIBDEV_INTERNAL_H */
