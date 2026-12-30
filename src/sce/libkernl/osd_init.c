/* libkernl.a */
#include <eekernel.h>
#include <libkernl_internal.h>

/* the word the kernel keeps of the console's settings; a kernel without
   later calls leaves the version field zero whatever is stored */
typedef struct { /* field names derived */
    unsigned int spdif : 1;
    unsigned int aspect : 2;
    unsigned int video : 1;
    unsigned int language0 : 1;
    unsigned int ps1 : 8;
    unsigned int version : 3;
    unsigned int language : 5;
    unsigned int timezone : 11;
} OsdConfig;

/* the replacement code and the calls it serves */
extern unsigned int osdsrc[490];

SyscallEntry SysExecPS2Entry[3] = {{90, osd_kCopy}, {91, (void *)0x80074000}, {-15358, 0}};

/* answers whether the kernel is one that cannot keep a version */
static int PatchIsNeeded(void)
{
    OsdConfig saved;
    OsdConfig config;

    GetOsdConfigParam(&saved);
    config = saved;
    config.version = 1;
    SetOsdConfigParam(&config);
    GetOsdConfigParam(&config);
    SetOsdConfigParam(&saved);
    return config.version == 0;
}

/* on such a kernel, copies the replacement code in and points its calls at
   it */
void InitExecPS2(void)
{
    unsigned int i;

    if (PatchIsNeeded()) {
        osd_setup(SysExecPS2Entry[0].num, SysExecPS2Entry[0].func);
        osd_Copy((void *)0x80074000, osdsrc, sizeof(osdsrc));
        FlushCache(0);
        FlushCache(2);
        osd_setup(SysExecPS2Entry[1].num, SysExecPS2Entry[1].func);
        for (i = 2; i < 3; i++) {
            osd_setup(SysExecPS2Entry[i].num, osd_GetEntryAddress(SysExecPS2Entry[i].num));
        }
    }
}
