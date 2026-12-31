/*
 * DrawOT.h (header name derived: the image names only DrawOT.c)
 *
 * The ordering table: what is drawn from the farthest to the nearest.
 */
#ifndef SEIMEI_DRAWOT_H
#define SEIMEI_DRAWOT_H

#include "Model.h"
#include "Sprite.h"

/* What is drawn first (the map), last but one, and the priority that means the first after it. */
#define DRAWOT_PRIORITY_NUM 8     /* derived name */
#define DRAWOT_PRIORITY_FIRST 100 /* derived name */

/* What an entry draws. */
#define DRAWOT_TYPE_MODEL 0   /* derived name */
#define DRAWOT_TYPE_PTCL 1    /* derived name */
#define DRAWOT_TYPE_EMITTER 2 /* derived name */

struct DRAW_OT_ST_tag {
    unsigned char Use;       /* 0 */
    unsigned char Type;      /* 1 */
    unsigned char unused[2]; /* 2 */
    float Dist2;             /* 4 */

    union {
        struct _mdlmng *lpMdlMng;
        SPRITE *lpSprite;
    }; /* 8 */
    struct DRAW_OT_ST_tag *lpNextOT; /* 12 */
};

void ClearDrawOT(void);
int SetDrawOTModel(struct _mdlmng *lpMdlMng, float *WorldPos, unsigned char Priority);
int SetDrawOTSprite(SPRITE *lpSprite, float *WorldPos, unsigned char Priority);
void DrawByOT(void);
void DrawReverseByOT(void);

/* Of Tex.c and SfxTracer.c, declared here until their headers declare them: Tex.h gives
   TransMapTexPacket without its first, unused, parameter. */
unsigned int *TransMapTexPacket(struct _mdlmng *lpMdlMng, unsigned int *lpCurDMA, int index);
int SfxTracer_DrawAll(void);

#endif /* SEIMEI_DRAWOT_H */
