/*
 * SfxFlicker.h
 *
 * The flickering sprites of the effects. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxFlicker.c).
 */
#ifndef SEIMEI_SFXFLICKER_H
#define SEIMEI_SFXFLICKER_H

int SfxFlicker_Initialize(void);
int SfxFlicker_Action(unsigned short hFlicker_, float sec_);
int SfxFlicker_Draw(unsigned short hFlicker_);
unsigned short SfxFlicker_Create(unsigned short type_);
int SfxFlicker_Delete(unsigned short hFlicker_);
int SfxFlicker_SetPos(unsigned short hObj_, float *pos_);
int SfxFlicker_SetScale(unsigned short hObj_, float scale_);
int SfxFlicker_SetAmplitude(unsigned short hObj_, float amp_);
int SfxFlicker_SetCycle(unsigned short hObj_, float cycle_);

#endif /* SEIMEI_SFXFLICKER_H */
