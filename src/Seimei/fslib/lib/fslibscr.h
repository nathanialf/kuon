/*
 * fslibscr.h: declarations of fslibscr.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef FSLIBSCR_H
#define FSLIBSCR_H

/* a value: what it is, and its bits */
typedef struct {
    int kind;
    int val;
} SCR_VALUE; /* derived name */

/* a script function being run: its number, its arguments and its work */
typedef struct {
    int kind;
    SCR_VALUE arg[16];
    int wkL[7];
    float wkF[8];
} SCR_FIFO; /* derived name */

int fsScr_ScriptInit(unsigned char *pBuf, int size);
void fsScr_ScriptProc(void);
int fsScr_ScriptStart(unsigned int num);
void fsScr_SetPointerData(SCR_VALUE *Rp, int data);
void fsScr_SetPointerDataF(SCR_VALUE *Rp, float data);
void fsScr_SetGameVal(int id, void *addr);
void fsScr_SetScrFunc(int id, void (*func)());
void SCR_NoUse(SCR_FIFO *ss);
void SCR_Wait(SCR_FIFO *ss);
void SCR_CallScript(SCR_FIFO *ss);

#endif /* FSLIBSCR_H */
