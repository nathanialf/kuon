/*
 * Vram.h
 *
 * The allocation of the GS local memory.
 * The image does not name its headers: this one's name is derived
 * from the source's.
 */
#ifndef SEIMEI_VRAM_H
#define SEIMEI_VRAM_H

typedef struct {
    int base;
    int addr;
    int unused[2];
} VRAMMNG; /* derived name */

extern VRAMMNG *lpVramMng;

void InitVramMng(int w, int h, int psm, int zpsm);
int GetTexSize(int w, int h, int psm);
int GetClutSize(int psm, int cpsm);
int GetVramAddr(int align);
void SetNextVramAddr(int size);
void ResetVramAddr(void);
void ClearZBuffer(void);

#endif /* SEIMEI_VRAM_H */
