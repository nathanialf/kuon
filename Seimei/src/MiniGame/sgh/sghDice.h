/*
 * sghDice.h
 *
 * The sugoroku dice. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghDice.c).
 */
#ifndef SEIMEI_SGHDICE_H
#define SEIMEI_SGHDICE_H

#include "../../Model.h"

#define SPOTS_NONE 255 /* derived name: a die that is not used */

typedef struct {
    unsigned char spots[2]; /* 0 */
} SGHDICE;                  /* derived name */

void sghDice_Init(void);
void sghDice_SetDiceSpots(unsigned char id_, unsigned char spots_);
SGHDICE sghDice_GetDiceSpotsList(void);
unsigned char sghDice_IsUsed(void);
unsigned char sghDice_EraseSpots(unsigned char spots_);
unsigned char sghDice_UseSpots(unsigned char spots_);
void sghDice_SetAnimeInit(unsigned char modeID_, unsigned char playerID_);
void sghDice_AnimeExecute(struct _mdlmng *lpMdlMng);
void sghDice_CastStart(unsigned char modeID_, unsigned char playerID_);
void sghDice_SetMdlSpots(unsigned char komaID_, unsigned char spots_);

#endif /* SEIMEI_SGHDICE_H */
