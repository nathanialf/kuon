/* libkernl.a(reboot.o): the functions the IOP's reset calls */
#include <eekernel.h>
#include <gpreg.h>
#include <libkernl_internal.h>
#include <string.h>

/* a function to run when the IOP is reset */
typedef struct { /* field names derived */
    void (*func)(int arg0, void *arg);
    void *arg;
    unsigned int gp; /* the gp it was given under */
    int pad;
} ResetEntry; /* derived name */

#define RESET_ENTRIES 32 /* derived name */

/* bit 31 of an index: the library's table, not the program's */
#define RESET_SYSTEM 0x80000000 /* derived name */

/* the program's table and its length, and the library's own */
static ResetEntry *g_pUserRebootBuf = 0;
static int g_iUserRebootSize = 0;

static ResetEntry g_SysRebootBuf[RESET_ENTRIES];

void sceSifInitRebootNotify(void)
{
    g_pUserRebootBuf = 0;
    g_iUserRebootSize = 0;
    memset(g_SysRebootBuf, 0, sizeof(g_SysRebootBuf));
}

/* gives the program's table; answers the one before */
ResetEntry *sceSifSetRebootNotifyBuffer(ResetEntry *table, int count)
{
    ResetEntry *old;
    int eie;

    eie = DIntr();
    old = g_pUserRebootBuf;
    g_pUserRebootBuf = table;
    g_iUserRebootSize = count;
    memset(table, 0, count * sizeof(ResetEntry));
    if (eie) {
        EIntr();
    }
    return old;
}

/* puts a function in a table at the index given */
int sceSifAddRebootNotifyHandler(int index, void (*func)(int, void *), void *arg)
{
    ResetEntry *table;
    unsigned int count;
    int eie;

    if (index < 0) {
        index &= ~RESET_SYSTEM;
        table = g_SysRebootBuf;
        count = RESET_ENTRIES;
    } else {
        table = g_pUserRebootBuf;
        count = g_iUserRebootSize;
    }
    if ((unsigned int)index >= count) {
        return 0x80000069;
    }
    eie = DIntr();
    table[index].func = func;
    table[index].arg = arg;
    table[index].gp = GetGp();
    if (eie) {
        EIntr();
    }
    return 0;
}

/* takes a function out of a table: the library's when bit 31 of the index is
   set, else the program's */
int sceSifRemoveRebootNotifyHandler(int index)
{
    ResetEntry *table;
    unsigned int count;

    if (index < 0) {
        index &= ~RESET_SYSTEM;
        table = g_SysRebootBuf;
        count = RESET_ENTRIES;
    } else {
        table = g_pUserRebootBuf;
        count = g_iUserRebootSize;
    }
    if ((unsigned int)index >= count) {
        return -105;
    }
    table[index].func = 0;
    return 0;
}

/* runs the functions of the library's table, or of the program's, each under
   its own gp */
void sceSifExecNotifyHandler(int system, int arg0)
{
    ResetEntry *table;
    int count;
    unsigned int gp;
    int i;

    if (system) {
        table = g_SysRebootBuf;
        count = RESET_ENTRIES;
    } else {
        table = g_pUserRebootBuf;
        count = g_iUserRebootSize;
    }
    gp = GetGp();
    for (i = 0; i < count; i++) {
        if (table[i].func != 0) {
            SetGp(table[i].gp);
            table[i].func(arg0, table[i].arg);
        }
    }
    SetGp(gp);
}
