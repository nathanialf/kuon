/*
 * MGLoad.h
 *
 * The minigame's textures and models. The image does not name its headers: this one's name is
 * derived from the source it declares for (MGLoad.c).
 */
#ifndef SEIMEI_MGLOAD_H
#define SEIMEI_MGLOAD_H

void MGLoadTexture(void);
void MGLoadSetTexId(void *lpSpriteDraw);
void MGFreeTexture(void);
void MGLoadModel(void);
void MGFreeModel(void);

#endif /* SEIMEI_MGLOAD_H */
