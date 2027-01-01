/*
 * sghMap.h
 *
 * The sugoroku board. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghMap.c).
 */
#ifndef SEIMEI_SGHMAP_H
#define SEIMEI_SGHMAP_H

#include "SndVoice.h"
#include "sce/libvu0.h"

#define MAP_NUM 25 /* derived name: a player's squares, 0 is off the board */

typedef struct {
    unsigned char knum[MAP_NUM]; /* 0 */
    unsigned char dummy[7];      /* 25 */
} SGHKNUM;                       /* derived name */

typedef struct {
    SGHKNUM map[2]; /* 0 */
} SGHKNUMLIST;      /* derived name */

typedef struct {
    SGHKNUMLIST knumlist;            /* 0 */
    sceVu0FVECTOR kposlist[MAP_NUM]; /* 64 */
} SGHMAP;                            /* derived name */

SGHMAP *sghMap_GetMainTblMap(void);
void sghMap_Update(unsigned char koma_, unsigned char spots_);
void sghMap_MainInit(void);
SGHKNUMLIST sghMap_Eval(SGHKNUM *map_, unsigned char ktgt_, unsigned char spots_,
                        unsigned char player_);

#endif /* SEIMEI_SGHMAP_H */
