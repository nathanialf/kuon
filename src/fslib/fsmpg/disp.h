/*
 * src/fslib/fsmpg/disp.h
 *
 * The movie's display: the packets that draw a picture and the interrupt
 * handlers that send them.  The file and parameter names are derived.
 */

#ifndef DISP_H
#define DISP_H

/* volatile: vblankHandler writes it, the threads read it */
extern volatile int g_mpg_oddeven;
/* volatile: vblankHandler counts it up, the threads read it */
extern volatile int g_mpg_vblankCount;

void clearGsMem(void *packet, int r, int g, int b, int width, int height);
void setImageTag(char *tag, char *image, int field, int width, int height, unsigned long **color);
int vblankHandler(int cause);
int handler_endimage(int channel);
void startDisplay(int field);
void endDisplay(void);
void mpg_DefMain(void *arg);

#endif /* DISP_H */
