/*
 * fslibpa2.h: declarations of fslibpa2.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef FSLIBPA2_H
#define FSLIBPA2_H

#include "Pad.h" /* PADDATA */
#include "sce/libpad.h"

/*
 * The library's own records and phases. Their place is derived: fslibpa2.c has 23 lines above its
 * first function, which needs the records, and no free lines for the phases before their first use.
 */
#define PAD_PORT_MAX 2 /* derived name */
#define PAD_SLOT_MAX 4 /* derived name */
#define PAD_ACT_MAX 6  /* derived name */
#define PAD_KEY_MAX 16 /* derived name */

/* phase: what the update does next with a pad (derived names) */
enum {
    PAD_PHASE_INIT = 0,
    PAD_PHASE_STANDARD = 40,
    PAD_PHASE_ANALOG = 70,
    PAD_PHASE_SET_DIGITAL = 100,
    PAD_PHASE_WAIT_DIGITAL,
    PAD_PHASE_SET_ANALOG = 110,
    PAD_PHASE_WAIT_ANALOG,
    PAD_PHASE_ENTER_PRESS = 120,
    PAD_PHASE_WAIT_ENTER_PRESS,
    PAD_PHASE_EXIT_PRESS = 130,
    PAD_PHASE_WAIT_EXIT_PRESS,
    PAD_PHASE_SET_ALIGN = 200,
    PAD_PHASE_WAIT_ALIGN,
    PAD_PHASE_DIGITAL_STABLE = 253,
    PAD_PHASE_ANALOG_STABLE,
    PAD_PHASE_PRESS_STABLE
};

typedef struct {
    unsigned char delay;
    unsigned char interval;
    unsigned char frame_ct;
    unsigned char flag;
} PAD_REPEAT_KEY; /* derived name */

typedef struct {
    PAD_REPEAT_KEY key[PAD_KEY_MAX];
    unsigned short repeat_key;
    unsigned short sdummy;
} PAD_REPEAT; /* derived name */

typedef struct {
    u_long128 work[16] __attribute__((aligned(64))); /* scePadPortOpen takes it on 64 bytes */
    PADDATA pdata;
    PAD_REPEAT repeat_state;
    int state;
    int req_state;
    int act_no;
    unsigned char act_data[PAD_ACT_MAX];
    unsigned char phase;
    unsigned char ret_phase;
    unsigned char term_id;
    unsigned char type;
    unsigned char mode;
    unsigned char modechg;
    unsigned char modelock;
    unsigned char sent_align;
    unsigned char vibrasep_mode;
    unsigned char analog_edge;
    unsigned char cdummy;
} PAD_SDATA; /* derived name */

typedef struct {
    PAD_SDATA sdata[PAD_PORT_MAX * PAD_SLOT_MAX];
    unsigned char open_slot[PAD_PORT_MAX];
} PADMNG; /* derived name */

int fspad_PadInit(int mode);
int fspad_PadPortOpen(int port, int slot);
void fspad_PadUpdate(void);
#ifdef VERSION_PAL
int fspad_PadGetState(int port, int slot); /* derived name */
#endif
PADDATA *fspad_PadRead(int port, int slot);
void fspad_PadSetRepeat(int port, int slot, unsigned short key, unsigned short delay,
                        unsigned short interval);
void fspad_PadSetVibra(int port, int slot, unsigned char pow);
void fspad_PadSetSmallVibra(int port, int slot, unsigned short on);
void fspad_PadSetVibraSepMode(int port, int slot, unsigned short vibrasep_mode);
int fspad_PadModeAnalog(int port, int slot, int lock);
int fspad_PadSetAnalogEdgeMode(int port, int slot, unsigned char mode);

#endif /* FSLIBPA2_H */
