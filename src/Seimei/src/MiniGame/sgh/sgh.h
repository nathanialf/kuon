/*
 * sgh.h
 *
 * The sugoroku minigame's common state. The image does not name its headers: this one's name is
 * derived from the source it declares for (sgh.c).
 */
#ifndef SEIMEI_SGH_H
#define SEIMEI_SGH_H

typedef struct {
    unsigned char modeID;         /* 0 */
    unsigned char ctrlID;         /* 1 */
    unsigned char gameID;         /* 2 */
    unsigned char dbgID;          /* 3 */
    unsigned char nowPlayerID;    /* 4 */
    unsigned char aPlayerType[2]; /* 5 */
    unsigned char anWin_num[2];   /* 7 */
} SGHINFO;                        /* derived name */

SGHINFO *sghGetGameInfo(void);

#endif /* SEIMEI_SGH_H */
