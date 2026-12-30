/*
 * sghPad.h
 *
 * The sugoroku game's pad. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghPad.c).
 */
#ifndef SEIMEI_SGHPAD_H
#define SEIMEI_SGHPAD_H

typedef struct {
    int curposID;          /* 0 */
    int itemposID;         /* 4 */
    int tutorialID;        /* 8 */
    unsigned char komaID;  /* 12 */
    unsigned char spotsID; /* 13 */
} SGH_PAD_INFO;            /* derived name */

void sghPad_Execute(void);
SGH_PAD_INFO *sghPad_GetPadInfo(void);

#endif /* SEIMEI_SGHPAD_H */
