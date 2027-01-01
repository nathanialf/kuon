/* osdsrc: the settings calls and ExecPS2 of a later kernel, linked at
   0x80074000. The routine is linked into the image as bytes without symbols:
   its functions, variables, types and macros have derived names. */
#include "kpatch.h"

typedef struct { /* field names derived */
    unsigned int spdif : 1;
    unsigned int aspect : 2;
    unsigned int video : 1;
    unsigned int language0 : 1;
    unsigned int ps1 : 8;
    unsigned int version : 3;
    unsigned short extra;
} OsdConfig; /* derived name */

/* the first words of the console's configuration in ROM */
typedef struct { /* field names derived */
    unsigned int pad0 : 6;
    unsigned int version : 3;
    unsigned int pad9 : 23;
    unsigned int pad32 : 8;
    unsigned int format : 1;
    unsigned int pad41 : 1;
    unsigned int daylight : 2;
    unsigned int size : 4;
    unsigned int pad48 : 16;
} RomConfig; /* derived name */

/* the kernel's record of a thread */
typedef struct { /* field names derived */
    int next;
    int prev;
    int status;
    void *entry;
    int stack;
    void *gp;
    short currentPriority;
    short initPriority;
    int waitType;
    int waitId;
    int wakeup;
    int attr;
    int option;
    void *func;
    int argc;
    char *argv;
    int pad60[4];
} Thread; /* derived name */

typedef union { /* field names derived */
    RomConfig c;
    char b[40];
} Rom; /* derived name */

/* not a call's number: InitExecPS2 has this entry written over the kernel's
   jump to its own ExecPS2, so what it is given is an instruction */
#define _EXECPS2_ENTRY 0xFFFFC402 /* derived name */
#define JAL 0x0C000000

#define INTC_STAT ((volatile int *)0x1000F000)
#define INTC_VBLANK_S 4

#define THREADS 256
#define THREAD_DORMANT 16

static void *GetEntryAddress(int num);
static void GetConfig(OsdConfig *config);
static void SetConfig(OsdConfig *config);
static void ReadRom();
static int GetConfig2(char *buf, unsigned int size, unsigned int offset);
static void SetConfig2(char *buf, unsigned int size, unsigned int offset);
static void ResetDevices(void);
static void *ExecPS2(void *entry, void *gp, int argc, char **argv);

static Rom rom = {{0, 1}};

/* the kernel's own functions and data */
static int *pCurrent = (int *)0x800125ec;
static int *D_800125f4 = (int *)0x800125f4;
static int (*FUN_80004970)(int) = (void *)0x80004970;
static int (*FUN_80004288)(int, int) = (void *)0x80004288;
static int (*FUN_800021b0)(void) = (void *)0x800021b0;
static int (*FUN_80004e68)(void) = (void *)0x80004e68;
static int (*FUN_80003f00)(int) = (void *)0x80003f00;
static int (*FUN_80003e00)(int) = (void *)0x80003e00;
static Thread *threads = (Thread *)0x80017400;
static void (*FUN_8000b8d0)(int) = (void *)0x8000b8d0;
static void (*FUN_8000b900)(void) = (void *)0x8000b900;
static void (*FUN_8000b7a8)(void) = (void *)0x8000b7a8;
static void (*FUN_8000b840)(void) = (void *)0x8000b840;
static void (*FUN_8000ad68)(int) = (void *)0x8000ad68;
static void (*FUN_8000aa60)(void) = (void *)0x8000aa60;
static void (*FUN_8000a060)(int, int, int) = (void *)0x8000a060;
static void (*FUN_80002a80)(void) = (void *)0x80002a80;
static void (*FUN_80002ac0)(void) = (void *)0x80002ac0;
static char *(*FUN_80005560)(char *, char *) = (void *)0x80005560;
static int *D_80012600 = (int *)0x80012600;
static char *args = (char *)0x80012608;

static SyscallEntry SysEntry[5] = {{74, SetConfig},
                                   {75, GetConfig},
                                   {110, SetConfig2},
                                   {111, GetConfig2},
                                   {_EXECPS2_ENTRY, ExecPS2}};

static OsdConfig osd;
static char config2[128];

/* system call 91 */
static void *GetEntryAddress(int num)
{
    unsigned int i;

    ReadRom(&rom, 38);
    for (i = 0; i < 5; i++) {
        if (num == SysEntry[i].num) {
            if (num == _EXECPS2_ENTRY) {
                return (void *)((((unsigned int)SysEntry[i].func >> 2) & 0x3FFFFFF) | JAL);
            }
            return SysEntry[i].func;
        }
    }
    return 0;
}

static void GetConfig(OsdConfig *config)
{
    config->spdif = osd.spdif;
    config->aspect = osd.aspect;
    config->video = osd.video;
    config->language0 = osd.language0;
    config->ps1 = osd.ps1;
    config->version = osd.version;
    config->extra = osd.extra;
}

static void SetConfig(OsdConfig *config)
{
    osd.spdif = config->spdif;
    osd.aspect = config->aspect;
    osd.video = config->video;
    osd.language0 = config->language0;
    osd.ps1 = config->ps1;
    osd.version = config->version;
    osd.extra = config->extra;
}

/* reads the configuration's words; an old console's have no version */
static void ReadRom()
{
    char *src;
    char *dst;
    int i;

    src = *(char **)0xBC0003C0;
    if (src != 0) {
        src += 0xBC000000;
        src += 15;
        dst = (char *)&rom;
        for (i = 0; i < 38; i++) {
            dst[i] = src[i];
        }
    }
    if (rom.c.version == 0) {
        rom.c.format = 0;
        rom.c.daylight = 0;
        rom.c.size = 0;
    }
}

static int GetConfig2(char *buf, unsigned int size, unsigned int offset)
{
    unsigned int i;
    int n;

    if (size + offset > 128) {
        if (offset < 128) {
            size = 128 - offset;
        } else {
            offset = 128;
            size = 0;
        }
    }
    n = 0;
    for (i = offset; i < size + offset; i++) {
        buf[n++] = config2[i];
    }
    if (rom.c.version == 0) {
        return 0;
    }
    return rom.c.size;
}

static void SetConfig2(char *buf, unsigned int size, unsigned int offset)
{
    unsigned int i;
    int n;

    if (size + offset > 128) {
        if (offset < 128) {
            size = 128 - offset;
        } else {
            offset = 128;
            size = 0;
        }
    }
    n = 0;
    for (i = offset; i < size + offset; i++) {
        config2[i] = buf[n++];
    }
}

/* waits for a vertical blank and sets the devices back */
static void ResetDevices(void)
{
    *INTC_STAT = INTC_VBLANK_S;
    while ((*INTC_STAT & INTC_VBLANK_S) == 0) {}
    *INTC_STAT = INTC_VBLANK_S;
    FUN_8000aa60();
    FUN_8000a060(1, 2, 1);
    FUN_8000b8d0(0xDFFD);
    FUN_8000b900();
    FUN_8000ad68(127);
    FUN_8000b7a8();
    FUN_8000b840();
}

/* ends every other thread and starts the caller's again at entry */
static void *ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    int id;
    int i;
    char *p;

    id = *pCurrent;
    FUN_80004970(id);
    FUN_80004288(id, 0);
    for (i = 1; i < THREADS; i++) {
        if (threads[i].status == 0 || i == id) {
            continue;
        }
        if (threads[i].status == THREAD_DORMANT) {
            FUN_80003f00(i);
        } else {
            FUN_80003e00(i);
            FUN_80003f00(i);
        }
    }
    FUN_80004e68();
    FUN_800021b0();
    *D_800125f4 = 0;
    ResetDevices();
    p = args;
    for (i = 0; i < argc; i++) {
        p = FUN_80005560(p, argv[i]);
    }
    threads[id].entry = entry;
    threads[id].func = entry;
    threads[id].gp = gp;
    threads[id].initPriority = 0;
    threads[id].currentPriority = 0;
    threads[id].wakeup = 0;
    threads[id].waitType = 0;
    threads[id].waitId = 0;
    threads[id].argc = argc;
    threads[id].argv = args;
    FUN_80002ac0();
    FUN_80002a80();
    return entry;
}
