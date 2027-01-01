/*
 * SndReverb.h: declarations of SndReverb.c. The image does not name the header; its name is
 * derived from the source file's.
 */
#ifndef SNDREVERB_H
#define SNDREVERB_H

void SND_SetReverbOff(void);
void SND_SetReverbStudioC(int iVol);
void SND_ReverbProc(void);
void SND_InitReverb(void);

#endif /* SNDREVERB_H */
