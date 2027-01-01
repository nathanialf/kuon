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

/* SGHINFO.ctrlID.  Derived names. */
#define SGH_CTRL_PLAY 0
#define SGH_CTRL_PAUSE 1
#define SGH_CTRL_END 2

/* SGHINFO.aPlayerType.  Derived names. */
#define SGH_TYPE_USER 0
#define SGH_TYPE_CPU 1

/* SGHINFO.nowPlayerID. */
typedef enum { SGH_PLAYER_1, SGH_PLAYER_2 } SGHPLAYER; /* derived names */

SGHINFO *sghGetGameInfo(void);

#endif /* SEIMEI_SGH_H */
