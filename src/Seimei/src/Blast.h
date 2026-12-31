/*
 * Blast.h (header name derived: the image names only Blast.c)
 *
 * The blasts that push characters and cloth, and the phantom filter drawn over them.
 */
#ifndef SEIMEI_BLAST_H
#define SEIMEI_BLAST_H

void InitBlast(void);
void SetBlast(float power, float frame, float *Pos0, float *Pos1, int HeartAdd);
void UpdateBlast(void);
void DrawPhantomFilter(void);

#endif /* SEIMEI_BLAST_H */
