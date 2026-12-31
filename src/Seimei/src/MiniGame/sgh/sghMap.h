/*
 * sghMap.h
 *
 * The sugoroku board. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghMap.c).
 */
#ifndef SEIMEI_SGHMAP_H
#define SEIMEI_SGHMAP_H

#include "sce/libvu0.h"

typedef struct {
    unsigned char knum[25]; /* 0 */
    unsigned char dummy[7]; /* 25 */
} SGHKNUM;                  /* derived name */

typedef struct {
    SGHKNUM map[2]; /* 0 */
} SGHKNUMLIST;      /* derived name */

typedef struct {
    SGHKNUMLIST knumlist;       /* 0 */
    sceVu0FVECTOR kposlist[25]; /* 64 */
} SGHMAP;                       /* derived name */

/* Of Sound/SndVoice.c, whose header is not in the tree yet. */
int SND_Play2D(int iSndId, short sVol, short sPitch);

SGHMAP *sghMap_GetMainTblMap(void);
void sghMap_Update(unsigned char koma_, unsigned char spots_);
void sghMap_MainInit(void);
SGHKNUMLIST sghMap_Eval(SGHKNUM *map_, unsigned char ktgt_, unsigned char spots_,
                        unsigned char player_);

#endif /* SEIMEI_SGHMAP_H */
