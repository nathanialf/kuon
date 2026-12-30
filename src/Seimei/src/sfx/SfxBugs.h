/*
 * SfxBugs.h
 *
 * The swarms of insects. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxBugs.c).
 */
#ifndef SEIMEI_SFXBUGS_H
#define SEIMEI_SFXBUGS_H

#include "sce/libvu0.h"

struct SFXBUGS_CREATEPRM_ST_ {
    unsigned char form;      /* 0 */
    sceVu0FVECTOR pos;       /* 16 */
    float azim;              /* 32 */
    float radius;            /* 36 */
    float scale;             /* 40 */
    float speed;             /* 44 */
    float rnd_range;         /* 48 */
    unsigned short tex_no;   /* 52 */
    unsigned short num_bugs; /* 54 */
    unsigned int rgba;       /* 56 */
    float life;              /* 60 */
    float width_limit;       /* 64 */
    float height_limit;      /* 68 */
    float wall_r;            /* 72 */
    float wall_l;            /* 76 */
    unsigned char bWallR;    /* 80 */
    unsigned char bWallL;    /* 81 */
};

unsigned short SfxBugs_Create(struct SFXBUGS_CREATEPRM_ST_ *pParam_);

#endif /* SEIMEI_SFXBUGS_H */
