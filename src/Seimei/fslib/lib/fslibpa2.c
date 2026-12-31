#include "sce/libpad.h"
#include "fslibpa2.h"

#define PAD_PORT_MAX 2 /* derived name */
#define PAD_SLOT_MAX 4 /* derived name */
#define PAD_ACT_MAX 6  /* derived name */
#define PAD_KEY_MAX 16 /* derived name */

#define PAD_STICK_LOW 15   /* derived name */
#define PAD_STICK_HIGH 240 /* derived name */
#define PAD_STICK_MAX 255  /* derived name */

#define PAD_LEFT_KEYS 0x00f0  /* derived name */
#define PAD_RIGHT_KEYS 0xf000 /* derived name */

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

/* type: what a pad can do (derived names) */
#define PAD_TYPE_MODE 1
#define PAD_TYPE_ACT 2
#define PAD_TYPE_PRESS 4

/* mode, modechg: the mode a pad is in, and the one it has to change to (derived names) */
#define PAD_MODE_DIGITAL 0
#define PAD_MODE_ANALOG 1
#define PAD_MODE_PRESS 2
#define PAD_MODE_NONE 255

/* analog_edge: the sticks that also press the keys (derived names) */
#define PAD_EDGE_LEFT 1
#define PAD_EDGE_RIGHT 2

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

static PADMNG __PADMNG;

#define PAD_GET_SDATA(port, slot)                                                                  \
    (&__PADMNG.sdata[(port) * PAD_SLOT_MAX + (slot)]) /* derived name */

static int _fspad_SetButtonData(PAD_SDATA *sdp, int port, int slot)
{
    int oterm_id;
    PADDATA data;

    oterm_id = sdp->term_id;

    if (scePadRead(port, slot, &data) == 0)
        return 0;

    if (data.success == 0) {
        sdp->term_id = data.data_len >> 4;

        if (oterm_id != 0 && sdp->term_id != oterm_id)
            return -1;

        sdp->pdata = data;

        sdp->pdata.button.set = ~sdp->pdata.button.set;

        if (sdp->analog_edge) {
            if (sdp->analog_edge & PAD_EDGE_LEFT) {
                if (sdp->pdata.button.set & PAD_LEFT_KEYS) {
                    if (sdp->pdata.button.bit.Lleft)
                        sdp->pdata.l3h = 0;
                    if (sdp->pdata.button.bit.Lright)
                        sdp->pdata.l3h = PAD_STICK_MAX;
                    if (sdp->pdata.button.bit.Lup)
                        sdp->pdata.l3v = 0;
                    if (sdp->pdata.button.bit.Ldown)
                        sdp->pdata.l3v = PAD_STICK_MAX;
                } else {
                    if (sdp->pdata.l3h < PAD_STICK_LOW)
                        sdp->pdata.button.bit.Lleft = 1;
                    if (sdp->pdata.l3h > PAD_STICK_HIGH)
                        sdp->pdata.button.bit.Lright = 1;
                    if (sdp->pdata.l3v < PAD_STICK_LOW)
                        sdp->pdata.button.bit.Lup = 1;
                    if (sdp->pdata.l3v > PAD_STICK_HIGH)
                        sdp->pdata.button.bit.Ldown = 1;
                }
            }
            if (sdp->analog_edge & PAD_EDGE_RIGHT) {
                if (sdp->pdata.button.set & PAD_RIGHT_KEYS) {
                    if (sdp->pdata.button.bit.Rleft)
                        sdp->pdata.r3h = 0;
                    if (sdp->pdata.button.bit.Rright)
                        sdp->pdata.r3h = PAD_STICK_MAX;
                    if (sdp->pdata.button.bit.Rup)
                        sdp->pdata.r3v = 0;
                    if (sdp->pdata.button.bit.Rdown)
                        sdp->pdata.r3v = PAD_STICK_MAX;
                } else {
                    if (sdp->pdata.r3h < PAD_STICK_LOW)
                        sdp->pdata.button.bit.Rleft = 1;
                    if (sdp->pdata.r3h > PAD_STICK_HIGH)
                        sdp->pdata.button.bit.Rright = 1;
                    if (sdp->pdata.r3v < PAD_STICK_LOW)
                        sdp->pdata.button.bit.Rup = 1;
                    if (sdp->pdata.r3v > PAD_STICK_HIGH)
                        sdp->pdata.button.bit.Rdown = 1;
                }
            }
        }
    }

    return 1;
}

static void _fspad_SetRepeatData(PAD_SDATA *sdp)
{
    PAD_REPEAT_KEY *krdp;
    unsigned short key;
    int i;

    sdp->pdata.repeat.set = 0;
    for (i = 0; i < PAD_KEY_MAX; i++) {
        key = 1 << i;

        if (!(sdp->repeat_state.repeat_key & key))
            continue;

        krdp = &sdp->repeat_state.key[i];

        if (!(sdp->pdata.button.set & key)) {
            krdp->flag = 0;
            continue;
        }

        if (sdp->pdata.edge.set & key) {
            sdp->pdata.repeat.set |= key;
            krdp->flag = 1;
            krdp->frame_ct = krdp->delay;
            continue;
        }

        if (--krdp->frame_ct <= 0) {
            sdp->pdata.repeat.set |= key;
            krdp->flag = 2;
            krdp->frame_ct = krdp->interval;
        }
    }
}

int fspad_PadInit(int mode)
{
    int i; /* derived name */
    PAD_SDATA *sdp;

    __PADMNG.open_slot[0] = 0;
    __PADMNG.open_slot[1] = 0;

    for (i = 0; i < PAD_PORT_MAX * PAD_SLOT_MAX; i++) {
        sdp = &__PADMNG.sdata[i];
        sdp->pdata.edge.set = 0;
        sdp->pdata.repeat.set = 0;
        sdp->repeat_state.repeat_key = 0;
        sdp->phase = PAD_PHASE_INIT;
        sdp->term_id = 0;
        sdp->mode = PAD_MODE_NONE;
        sdp->modechg = PAD_MODE_NONE;
        sdp->modelock = 0;
        sdp->vibrasep_mode = 0;
    }

    return scePadInit(mode);
}

int fspad_PadPortOpen(int port, int slot)
{
    __PADMNG.open_slot[port] |= 1 << slot;

    return scePadPortOpen(port, slot, PAD_GET_SDATA(port, slot)->work);
}

void fspad_PadUpdate(void)
{
    PAD_SDATA *sdp;
    int port;
    int slot;
    unsigned short opad;
    int id;
    int exid;
    int i;
    unsigned char data[PAD_ACT_MAX];
    int result;

    for (port = 0; port < PAD_PORT_MAX; port++) {
        for (slot = 0; slot < PAD_SLOT_MAX; slot++) {
            if (!(__PADMNG.open_slot[port] & (1 << slot)))
                continue;

            sdp = PAD_GET_SDATA(port, slot);

            sdp->state = scePadGetState(port, slot);
            if (sdp->state == scePadStateDiscon)
                sdp->phase = PAD_PHASE_INIT;

            sdp->req_state = scePadGetReqState(port, slot);

            switch (sdp->phase) {
            case PAD_PHASE_INIT:
                sdp->mode = PAD_MODE_NONE;

                if (sdp->state == scePadStateDiscon)
                    continue;

                id = scePadInfoMode(port, slot, InfoModeCurID, 0);
                if (id == 0)
                    continue;

                exid = scePadInfoMode(port, slot, InfoModeCurExID, 0);
                if (exid > 0)
                    id = exid;

                sdp->type = 0;
                sdp->sent_align = 0;

                switch (id) {
                case 2:
                case 3:
                case 5:
                case 6:
                case 0x100:
                case 0x300:
                    break;

                case 4:
                    sdp->phase = PAD_PHASE_STANDARD;
                    break;
                case 7:
                    sdp->phase = PAD_PHASE_ANALOG;
                    break;
                }
                continue;

            case PAD_PHASE_STANDARD:
            case PAD_PHASE_ANALOG:
                if (sdp->phase == PAD_PHASE_STANDARD) {
                    if (scePadInfoMode(port, slot, InfoModeIdTable, -1))
                        sdp->type |= PAD_TYPE_MODE;
                } else {
                    sdp->type |= PAD_TYPE_MODE;
                }

                if ((sdp->act_no = scePadInfoAct(port, slot, -1, 0)))
                    sdp->type |= PAD_TYPE_ACT;

                if (scePadInfoPressMode(port, slot) == 1)
                    sdp->type |= PAD_TYPE_PRESS;

                if (sdp->type & PAD_TYPE_MODE)
                    if (sdp->modechg == PAD_MODE_ANALOG || sdp->modechg == PAD_MODE_PRESS) {
                        sdp->phase = PAD_PHASE_SET_ANALOG;
                        continue;
                    }

                if (sdp->modechg == PAD_MODE_DIGITAL) {
                    sdp->phase = PAD_PHASE_SET_DIGITAL;
                    continue;
                }

                if (sdp->phase == PAD_PHASE_STANDARD)
                    sdp->phase = PAD_PHASE_DIGITAL_STABLE;
                else
                    sdp->phase = PAD_PHASE_ANALOG_STABLE;
                continue;

            case PAD_PHASE_SET_DIGITAL:
                if (scePadSetMainMode(port, slot, 0, sdp->modelock) == 1)
                    sdp->phase = PAD_PHASE_WAIT_DIGITAL;
                continue;

            case PAD_PHASE_WAIT_DIGITAL:
                if (sdp->req_state == scePadReqStateFaild)
                    sdp->phase = PAD_PHASE_SET_DIGITAL;
                if (sdp->req_state == scePadReqStateComplete) {
                    if (sdp->state == scePadStateStable || sdp->state == scePadStateFindCTP1) {
                        sdp->sent_align = 0;
                        sdp->phase = PAD_PHASE_DIGITAL_STABLE;
                    }
                }
                continue;

            case PAD_PHASE_SET_ANALOG:
                if (scePadSetMainMode(port, slot, 1, sdp->modelock) == 1)
                    sdp->phase = PAD_PHASE_WAIT_ANALOG;
                continue;

            case PAD_PHASE_WAIT_ANALOG:
                if (sdp->req_state == scePadReqStateFaild)
                    sdp->phase = PAD_PHASE_SET_ANALOG;
                if (sdp->req_state == scePadReqStateComplete) {
                    if (sdp->state == scePadStateStable || sdp->state == scePadStateFindCTP1) {
                        sdp->sent_align = 0;
                        if (scePadInfoPressMode(port, slot) == 1)
                            sdp->type |= PAD_TYPE_PRESS;
                        sdp->phase = PAD_PHASE_ANALOG_STABLE;
                    }
                }
                continue;

            case PAD_PHASE_ENTER_PRESS:
                if (scePadEnterPressMode(port, slot) == 1)
                    sdp->phase = PAD_PHASE_WAIT_ENTER_PRESS;
                continue;

            case PAD_PHASE_WAIT_ENTER_PRESS:
                if (sdp->req_state == scePadReqStateFaild)
                    sdp->phase = PAD_PHASE_ENTER_PRESS;
                if (sdp->req_state == scePadReqStateComplete) {
                    if (sdp->state == scePadStateStable || sdp->state == scePadStateFindCTP1) {
                        sdp->phase = PAD_PHASE_PRESS_STABLE;
                    }
                }
                continue;

            case PAD_PHASE_EXIT_PRESS:
                if (scePadExitPressMode(port, slot) == 1)
                    sdp->phase = PAD_PHASE_WAIT_EXIT_PRESS;
                continue;

            case PAD_PHASE_WAIT_EXIT_PRESS:
                if (sdp->req_state == scePadReqStateFaild)
                    sdp->phase = PAD_PHASE_EXIT_PRESS;
                if (sdp->req_state == scePadReqStateComplete) {
                    if (sdp->state == scePadStateStable || sdp->state == scePadStateFindCTP1) {
                        sdp->phase = PAD_PHASE_ANALOG_STABLE;
                    }
                }
                continue;

            case PAD_PHASE_SET_ALIGN:
                for (i = 0; i < PAD_ACT_MAX; i++) {
                    data[i] = 255;
                    sdp->act_data[i] = 0;
                }

                for (i = 0; i < sdp->act_no; i++)
                    data[i] = i;

                if (scePadSetActAlign(port, slot, (char *)data) == 1)
                    sdp->phase++;
                continue;

            case PAD_PHASE_WAIT_ALIGN:
                if (sdp->req_state == scePadReqStateFaild)
                    sdp->phase--;
                if (sdp->req_state == scePadReqStateComplete) {
                    sdp->sent_align = 1;
                    sdp->phase = sdp->ret_phase;
                }
                continue;

            case PAD_PHASE_PRESS_STABLE:
                if (sdp->modechg == PAD_MODE_PRESS)
                    sdp->modechg = PAD_MODE_NONE;

                if (sdp->modechg == PAD_MODE_DIGITAL || sdp->modechg == PAD_MODE_ANALOG) {
                    sdp->mode = PAD_MODE_NONE;
                    sdp->phase = PAD_PHASE_EXIT_PRESS;
                    continue;
                }

                sdp->mode = PAD_MODE_PRESS;

                if (sdp->sent_align == 0) {
                    if (sdp->type & PAD_TYPE_ACT) {
                        sdp->ret_phase = sdp->phase;
                        sdp->phase = PAD_PHASE_SET_ALIGN;
                        continue;
                    }
                }
                break;

            case PAD_PHASE_ANALOG_STABLE:
                result = scePadInfoMode(port, slot, InfoModeCurID, 0);
                if (result == 4 && sdp->modelock == 3) {
                    sdp->modechg = PAD_MODE_ANALOG;
                    sdp->mode = PAD_MODE_NONE;
                    sdp->phase = PAD_PHASE_INIT;
                    continue;
                }

                if (sdp->modechg == PAD_MODE_ANALOG)
                    sdp->modechg = PAD_MODE_NONE;

                if (sdp->modechg == PAD_MODE_DIGITAL) {
                    sdp->mode = PAD_MODE_NONE;
                    sdp->phase = PAD_PHASE_INIT;
                    continue;
                }

                if (sdp->modechg == PAD_MODE_PRESS) {
                    if (sdp->type & PAD_TYPE_PRESS) {
                        sdp->mode = PAD_MODE_NONE;
                        sdp->phase = PAD_PHASE_ENTER_PRESS;
                        continue;
                    }
                }

                sdp->mode = PAD_MODE_ANALOG;

                if (sdp->sent_align == 0) {
                    if (sdp->type & PAD_TYPE_ACT) {
                        sdp->ret_phase = sdp->phase;
                        sdp->phase = PAD_PHASE_SET_ALIGN;
                        continue;
                    }
                }
                break;

            case PAD_PHASE_DIGITAL_STABLE:
                if (sdp->modechg == PAD_MODE_DIGITAL)
                    sdp->modechg = PAD_MODE_NONE;

                if (sdp->modechg == PAD_MODE_ANALOG || sdp->modechg == PAD_MODE_PRESS) {
                    sdp->mode = PAD_MODE_NONE;
                    sdp->phase = PAD_PHASE_INIT;
                    continue;
                }

                sdp->mode = PAD_MODE_DIGITAL;

                if (sdp->sent_align == 0) {
                    if (sdp->type & PAD_TYPE_ACT) {
                        sdp->ret_phase = sdp->phase;
                        sdp->phase = PAD_PHASE_SET_ALIGN;
                        continue;
                    }
                }
                break;

            default:
                continue;
            }

            opad = sdp->pdata.button.set;

            result = _fspad_SetButtonData(sdp, port, slot);
            if (result == 0)
                continue;
            if (result == -1)
                sdp->phase = PAD_PHASE_INIT;

            sdp->pdata.edge.set = sdp->pdata.button.set & ~opad;

            _fspad_SetRepeatData(sdp);

            if (sdp->type & PAD_TYPE_ACT) {
                if (sdp->state == scePadStateStable)
                    scePadSetActDirect(port, slot, sdp->act_data);
            }
        }
    }
}

PADDATA *fspad_PadRead(int port, int slot)
{
    return &PAD_GET_SDATA(port, slot)->pdata;
}

void fspad_PadSetRepeat(int port, int slot, unsigned short key, unsigned short delay,
                        unsigned short interval)
{
    int ct;
    PAD_SDATA *sdp = PAD_GET_SDATA(port, slot);

    sdp->repeat_state.repeat_key |= key;
    for (ct = 0; ct < PAD_KEY_MAX; ct++) {
        if (key & (1 << ct)) {
            sdp->repeat_state.key[ct].delay = delay;
            sdp->repeat_state.key[ct].interval = interval;
            sdp->repeat_state.key[ct].frame_ct = 0;
            sdp->repeat_state.key[ct].flag = 0;
        }
    }
}

void fspad_PadSetVibra(int port, int slot, unsigned char pow)
{
    PAD_SDATA *sdp = PAD_GET_SDATA(port, slot);

    if (sdp->vibrasep_mode == 0) {
        if (pow > 0) {
            sdp->act_data[0] = 1;
        } else {
            sdp->act_data[0] = 0;
        }
    }

    sdp->act_data[1] = pow;
}

void fspad_PadSetSmallVibra(int port, int slot, unsigned short on)
{
    PAD_SDATA *sdp = PAD_GET_SDATA(port, slot);

    if (sdp->vibrasep_mode)
        sdp->act_data[0] = on;
}

void fspad_PadSetVibraSepMode(int port, int slot, unsigned short vibrasep_mode)
{
    PAD_SDATA *sdp = PAD_GET_SDATA(port, slot);

    sdp->vibrasep_mode = vibrasep_mode;
}

int fspad_PadModeAnalog(int port, int slot, int lock)
{
    PAD_SDATA *sdp = PAD_GET_SDATA(port, slot);

    if (!(sdp->type & PAD_TYPE_MODE))
        return 0;

    sdp->modechg = PAD_MODE_ANALOG;
    sdp->modelock = lock;

    return 1;
}

int fspad_PadSetAnalogEdgeMode(int port, int slot, unsigned char mode)
{
    PAD_SDATA *sdp = PAD_GET_SDATA(port, slot);

    sdp->analog_edge = mode;
    return 1;
}
