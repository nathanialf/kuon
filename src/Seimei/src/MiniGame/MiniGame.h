/*
 * MiniGame.h
 *
 * The minigame mode. The image does not name its headers: this one's name is
 * derived from the source it declares for (MiniGame.c).
 */
#ifndef SEIMEI_MINIGAME_H
#define SEIMEI_MINIGAME_H

typedef struct {
    unsigned char ctrlID;   /* 0 */
    unsigned char sgmodeID; /* 1 */
} MGPRCSTATUS;              /* derived name */

MGPRCSTATUS *GetMGPrcStatus(void);

#endif /* SEIMEI_MINIGAME_H */
