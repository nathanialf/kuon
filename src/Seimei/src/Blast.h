/*
 * Blast.h (header name derived: the image names only Blast.c)
 *
 * The blasts that push characters and cloth, and the phantom filter drawn over them.
 */
#ifndef SEIMEI_BLAST_H
#define SEIMEI_BLAST_H

#include "sce/libvu0.h"

typedef struct {
    unsigned char bUse;
    unsigned char Dizzy;
    unsigned short HeartAdd;
    float Frame;
    float MaxFrame;
    float Power;
    sceVu0FVECTOR Dir;
} BLAST_MNG; /* derived name */

extern BLAST_MNG BlastMng[8];

void InitBlast(void);
void SetBlast(float power, float frame, float *Pos0, float *Pos1, int HeartAdd);
void UpdateBlast(void);
BLAST_MNG *GetFirstBlastDir(void);
void DrawPhantomFilter(void);

#endif /* SEIMEI_BLAST_H */
