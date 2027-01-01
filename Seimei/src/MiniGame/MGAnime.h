/*
 * MGAnime.h
 *
 * The minigame's dice and piece animations. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGAnime.c).
 */
#ifndef SEIMEI_MGANIME_H
#define SEIMEI_MGANIME_H

#include "sce/libvu0.h"
#include "../Model.h"

typedef struct {
    unsigned char IndexAnim; /* 0 */
    float height;            /* 4 */
    float move_speed;        /* 8 */
    float frame_num;         /* 12 */
    float tilt;              /* 16 */
    float freq_ang;          /* 20 */
    float amp_rate;          /* 24 */
    sceVu0FVECTOR start_pos; /* 32 */
    sceVu0FVECTOR end_pos;   /* 48 */
    float tilt_z;            /* 64 */
    unsigned char key_count; /* 68 */
    unsigned char num;       /* 69 */
    char direction;          /* 70 */
} MGPIECEANIME;              /* derived name */

typedef struct {
    unsigned char IndexAnim;  /* 0 */
    float height;             /* 4 */
    float move_speed;         /* 8 */
    float frame_num;          /* 12 */
    float tilt;               /* 16 */
    float angle_speed;        /* 20 */
    sceVu0FVECTOR local_ang;  /* 32 */
    float offset;             /* 48 */
    unsigned char count;      /* 52 */
    unsigned char num;        /* 53 */
    sceVu0FVECTOR quaternion; /* 64 */
} MGDIEANIME;                 /* derived name */

MGDIEANIME *GetDieAnimeInfo(void);
void SetDieAnimeInfoNum(unsigned char DieID, unsigned char SetNum);
MGPIECEANIME *GetPieceAnimeInfo(void);
void InitCatchUpMode(void);
void MGDiceAnimeInit(unsigned int DieAniID, unsigned char DieState);
void MGDieAnimMain(struct _mdlmng *lpMdlMng);
void MGDiceAnimeStart(unsigned char die_num, unsigned char DieState);
void MGPieceAnimeMain(struct _mdlmng *lpMdlMng);
void MGPieceSelectAnimeInit(unsigned int PieceID);
void MGPieceSelectAnimeExit(unsigned int PieceID);
void MGPieceMoveAnimeFirstInit(unsigned char DieID, unsigned int PieceID);
void MGPieceMoveAnimeInit(unsigned int AniID);

#endif /* SEIMEI_MGANIME_H */
