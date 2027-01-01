/*
 * sghKoma.h
 *
 * The sugoroku pieces. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghKoma.c).
 */
#ifndef SEIMEI_SGHKOMA_H
#define SEIMEI_SGHKOMA_H

#include "../../Model.h"

#define KOMA_NUM 32      /* derived name */
#define KOMA_HIGH 0.027f /* derived name: a piece on another piece */
#define KOMA_WIDTH 0.1f  /* derived name: a piece before another piece */
#define KOMA_STACK 4     /* derived name: the pieces side by side */

void sghKoma_Init(void);
void sghKoma_AnimeExecute(struct _mdlmng *lpMdlMng);
void sghKoma_SetMoveAnimeInit(unsigned char startID_, unsigned char endID_,
                              unsigned char playerID_);
void sghKoma_UpdatePos(void);
int sghKoma_MapIDtoKomaID(unsigned char mapID_, unsigned char playerID_);
void sghKoma_SetAnime(unsigned char animeID_, unsigned char mapID_, unsigned char playerID_);

#endif /* SEIMEI_SGHKOMA_H */
