/*
 * Vu1.h
 *
 * The VU1 micro programs and their transfer. The image does not name its headers: this one's name
 * is derived from the source's.
 */
#ifndef SEIMEI_VU1_H
#define SEIMEI_VU1_H

/* The programs, each a chain of VIF transfers. They are not C. */
extern unsigned int Vu1ProgMCClipAmbi[];
extern unsigned int Vu1ProgMCClipJointAmbi[];
extern unsigned int Vu1ProgMCClipJointLight[];
extern unsigned int Vu1ProgMCScissor[];
extern unsigned int Vu1ProgMCShadowMake[];

void Vu1Init(void);
void Vu1SendProg(void);
unsigned short GetMicroCodeMPG(unsigned int *lpMicroCode);

#endif /* SEIMEI_VU1_H */
