/*
 * sghEneThk.h
 *
 * The sugoroku opponent's choice of moves. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghEneThk.c).
 */
#ifndef SEIMEI_SGHENETHK_H
#define SEIMEI_SGHENETHK_H

#include "sghDice.h"
#include "sghMap.h"

#define POS_END 255 /* derived name: ends a list of positions */
#define POS_GOAL 19 /* derived name: the first position of the goal */

typedef struct {
    unsigned char spots;  /* 0 */
    unsigned char komaID; /* 1 */
} SGHACT;                 /* derived name */

typedef struct {
    SGHACT act[2]; /* 0 */
} SGHACTLIST;      /* derived name */

typedef struct {
    unsigned char pos[MAP_NUM]; /* 0 */
} SGHPOSLIST;                   /* derived name */

unsigned int sghEneThk_ScoreInit(void);
void sghEneThk_SetActList(SGHACTLIST *actlist_);
SGHACTLIST sghEneThk_GetActList(void);
void sghEneThk_SetPlayerID(unsigned char playerID);
void sghEneThk_SetMap(SGHKNUMLIST *maplist_);
SGHACTLIST sghEneThk_ThinkNomal(SGHDICE *dice_);
SGHACTLIST sghEneThk_ThinkOutSideOnce(SGHDICE *dice_);
SGHACTLIST sghEneThk_ThinkOutSide(SGHDICE *dice_);
unsigned int sghEneThk_GetOutSideKomaNum(void);
SGHDICE sghEneThk_DiceShake(unsigned char spots0_, unsigned char spots1_);
SGHPOSLIST sghEneThk_IsKoma(int tgt_);
SGHPOSLIST sghEneThk_GetActIsPossible(SGHPOSLIST *pList_, unsigned int spots_);

#endif /* SEIMEI_SGHENETHK_H */
