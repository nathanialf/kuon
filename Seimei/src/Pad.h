/*
 * Pad.h
 *
 * Pad records and vibration (Pad.c). The image does not name its headers: this one's name is derived from the source
 * it declares for.
 */
#ifndef SEIMEI_PAD_H
#define SEIMEI_PAD_H

typedef struct {
    unsigned short select : 1; /* 0 */
    unsigned short L3 : 1;
    unsigned short R3 : 1;
    unsigned short start : 1;
    unsigned short Lup : 1;
    unsigned short Lright : 1;
    unsigned short Ldown : 1;
    unsigned short Lleft : 1;
    unsigned short L2 : 1;
    unsigned short R2 : 1;
    unsigned short L1 : 1;
    unsigned short R1 : 1;
    unsigned short Rup : 1;
#ifdef VERSION_KOR
    unsigned short Rright : 1;
#elif defined(VERSION_JPN)
    unsigned short Rright : 1; /* the pad's own order */
#endif
    unsigned short Rdown : 1;
#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
    unsigned short Rright : 1;
#endif
    unsigned short Rleft : 1;
} PADBIT; /* derived name */

typedef union {
    PADBIT bit;         /* 0 */
    unsigned short set; /* 0 */
} PADBUTTON;            /* derived name */

typedef struct {
    unsigned char Lright; /* 0 */
    unsigned char Lleft;  /* 1 */
    unsigned char Lup;    /* 2 */
    unsigned char Ldown;  /* 3 */
    unsigned char Rup;    /* 4 */
    unsigned char Rright; /* 5 */
    unsigned char Rdown;  /* 6 */
    unsigned char Rleft;  /* 7 */
    unsigned char L1;     /* 8 */
    unsigned char R1;     /* 9 */
    unsigned char L2;     /* 10 */
    unsigned char R2;     /* 11 */
} PADPRESS;               /* derived name */

typedef struct {
    unsigned char success;    /* 0 */
    unsigned char data_len;   /* 1 */
    PADBUTTON button;         /* 2 */
    unsigned char r3h;        /* 4 */
    unsigned char r3v;        /* 5 */
    unsigned char l3h;        /* 6 */
    unsigned char l3v;        /* 7 */
    unsigned char apress[12]; /* 8 */
    PADPRESS press;           /* 20 */
    PADBUTTON edge;           /* 32 */
    PADBUTTON repeat;         /* 34 */
} PADDATA;                    /* derived name */

/* The stick and buttons a character is driven by. */
typedef struct {
    PADDATA *lpPad;         /* 0 */
    char L3H;               /* 4 */
    char L3V;               /* 5 */
    char R3H;               /* 6 */
    char R3V;               /* 7 */
    unsigned int unused[2]; /* 8 */
} PADKEY;                   /* derived name */

extern PADDATA *lpPadData[2];

void InitPad(void);
void SetPadDefaultRepeat(void);
void SetPadVibFlag(unsigned char bFlag);
void PadVibAllClear(void);
void PadSetVib(int port, float frame, float power, unsigned char addtype, unsigned char vibtype,
               int TimeLag);
void PadUpdate(void);
void PadControl(void);
void GetAnalogPad(PADDATA *lpPadData, unsigned short *stick);
int CheckResetPad(void);
int CheckPadEnable(unsigned char port);
void SetPadVibHeart(void);

#endif /* SEIMEI_PAD_H */
