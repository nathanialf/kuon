/*
 * sghSprite.h
 *
 * The sugoroku screen's sprites. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghSprite.c).
 */
#ifndef SEIMEI_SGHSPRITE_H
#define SEIMEI_SGHSPRITE_H

void sghSprite_BackGround(void);
void sghSprite_Frontend(void);
void sghSprite_Tutorial(void);
void sghDrawSprite(unsigned int spriteID_, int fadeID_);

#endif /* SEIMEI_SGHSPRITE_H */
