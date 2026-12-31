/*
 * SfxDomanString.h
 *
 * The expanding circle that strikes what it reaches. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxDomanString.c).
 */
#ifndef SEIMEI_SFXDOMANSTRING_H
#define SEIMEI_SFXDOMANSTRING_H

void SfxDomanString_SetPos(float *pos_);
void SfxDomanString_SetAzim(float azim_);
void SfxDomanString_Start(float max_time_, unsigned short dmg_id_);
void SfxDomanString_Init(void);
void SfxDomanString_Act(float dt_);
void SfxDomanString_Draw(void);

#endif /* SEIMEI_SFXDOMANSTRING_H */
