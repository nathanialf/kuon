/*
 * sghPad.h
 *
 * The sugoroku game's pad. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghPad.c).
 */
#ifndef SEIMEI_SGHPAD_H
#define SEIMEI_SGHPAD_H

#include "sghEneThk.h"

typedef struct {
    int curposID;          /* 0 */
    int itemposID;         /* 4 */
    int tutorialID;        /* 8 */
    unsigned char komaID;  /* 12 */
    unsigned char spotsID; /* 13 */
} SGH_PAD_INFO;            /* derived name */

typedef struct {
    SGHPOSLIST klist;   /* 0 */
    unsigned char knum; /* 25 */
    SGHPOSLIST dlist;   /* 26 */
    unsigned char dnum; /* 51 */
} SGHPADCUR;            /* derived name */

void sghPad_Execute(void);
void sghPad_Init(void);
SGH_PAD_INFO *sghPad_GetPadInfo(void);
SGHPADCUR *sghPad_GetCurInfo(void);

#endif /* SEIMEI_SGHPAD_H */
