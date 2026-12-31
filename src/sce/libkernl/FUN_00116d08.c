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
} OsdConfig; /* derived name */

/* the replacement code and the calls it serves */
extern unsigned int D_00225418[490];

static SyscallEntry patchEntries[3] = {
    {90, FUN_00116cc0}, {91, (void *)0x80074000}, {-15358, 0}}; /* derived name */

/* answers whether the kernel is one that cannot keep a version */
int PatchIsNeeded(void)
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
        FUN_00116ca0(patchEntries[0].num, patchEntries[0].func);
        FUN_00116cb0((void *)0x80074000, D_00225418, sizeof(D_00225418));
        FlushCache(0);
        FlushCache(2);
        FUN_00116ca0(patchEntries[1].num, patchEntries[1].func);
        for (i = 2; i < 3; i++) {
            FUN_00116ca0(patchEntries[i].num, FUN_00116cf8(patchEntries[i].num));
        }
    }
}
