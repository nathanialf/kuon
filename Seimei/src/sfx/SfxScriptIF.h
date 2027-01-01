/*
 * SfxScriptIF.h
 *
 * What the event scripts call of the effects. The image does not name its headers: this one's name
 * is derived from the source it declares for (SfxScriptIF.c).
 */
#ifndef SEIMEI_SFXSCRIPTIF_H
#define SEIMEI_SFXSCRIPTIF_H

void SfxScriptIF_SetBugColor(int red_, int green_, int blue_, int alpha_);
void SfxScriptIF_Initialize(void);
void SfxScriptIF_GenerateBugs(float posX_, float posY_, float posZ_, float azim_, int num_,
                              float life_, float speed_, float wallR_, float wallL_, int bWallR_,
                              int bWallL_);

#endif /* SEIMEI_SFXSCRIPTIF_H */
