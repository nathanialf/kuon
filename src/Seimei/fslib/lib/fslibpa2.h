/*
 * fslibpa2.h: declarations of fslibpa2.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef FSLIBPA2_H
#define FSLIBPA2_H

#include "Pad.h" /* PADDATA */

int fspad_PadInit(int mode);
int fspad_PadPortOpen(int port, int slot);
void fspad_PadUpdate(void);
PADDATA *fspad_PadRead(int port, int slot);
void fspad_PadSetRepeat(int port, int slot, unsigned short key, unsigned short delay,
                        unsigned short interval);
void fspad_PadSetVibra(int port, int slot, unsigned char pow);
void fspad_PadSetSmallVibra(int port, int slot, unsigned short on);
void fspad_PadSetVibraSepMode(int port, int slot, unsigned short vibrasep_mode);
int fspad_PadModeAnalog(int port, int slot, int lock);
int fspad_PadSetAnalogEdgeMode(int port, int slot, unsigned char mode);

#endif /* FSLIBPA2_H */
