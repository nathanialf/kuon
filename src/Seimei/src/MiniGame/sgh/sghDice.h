/*
 * sghDice.h
 *
 * The sugoroku dice. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghDice.c).
 */
#ifndef SEIMEI_SGHDICE_H
#define SEIMEI_SGHDICE_H

#include "../../Model.h"

typedef struct {
    unsigned char spots[2]; /* 0 */
} SGHDICE;                  /* derived name */

void sghDice_AnimeExecute(struct _mdlmng *lpMdlMng);

#endif /* SEIMEI_SGHDICE_H */
