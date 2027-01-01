/*
 * sce/libpad.h
 *
 * The library's declarations, under the public name of the header for them
 * (libpad.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBPAD_LIBPAD_H
#define SCE_LIBPAD_LIBPAD_H

/* a quadword, as the pad library's work area is counted */
typedef unsigned int u_long128 __attribute__((mode(TI)));

/* what scePadGetState returns */
#define scePadStateDiscon 0
#define scePadStateFindCTP1 2
#define scePadStateStable 6

/* what scePadGetReqState returns */
#define scePadReqStateComplete 0
#define scePadReqStateFaild 1

/* term of scePadInfoMode */
#define InfoModeCurID 1
#define InfoModeCurExID 2
#define InfoModeIdTable 4

int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadGetState(int port, int slot);
int scePadInfoAct(int port, int slot, int act, int term);
int scePadInfoMode(int port, int slot, int term, int index);
int scePadInfoPressMode(int port, int slot);
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, void *addr);
int scePadRead(int port, int slot, void *data);
int scePadSetActAlign(int port, int slot, char *act);
int scePadSetActDirect(int port, int slot, unsigned char *act);
int scePadSetMainMode(int port, int slot, int mode, int option);

#endif /* SCE_LIBPAD_LIBPAD_H */
