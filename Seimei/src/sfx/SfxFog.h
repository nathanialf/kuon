/*
 * SfxFog.h
 *
 * The fog of the dramas. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxFog.c).
 */
#ifndef SEIMEI_SFXFOG_H
#define SEIMEI_SFXFOG_H

int SfxFog_CheckActive(void);
void SfxFog_Initialize(void);
void SfxFog_Action(float dt_);
void SfxFog_AddDramaSetting(unsigned short scene_id_, unsigned short drama_id_, float alpha_);
void SfxFog_StartDrama(unsigned short scene_id_, unsigned short drama_id_);
void SfxFog_EndDrama(void);

#endif /* SEIMEI_SFXFOG_H */
