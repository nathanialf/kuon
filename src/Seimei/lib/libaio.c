#include "sce/eekernel.h"
#include "sce/sifdev.h"
#include "sce/libcdvd.h"
#include "sce/string.h"
#include "libaio.h"

extern void *_gp;

static AIO aio;
static int tid;
static int ssid;
static int esid;












































































int AioCmdSync(int mode, int *cmd, int *result)
{
    int r;
    switch (mode) {
    case 0:
        WaitSema(esid);
        if (cmd) *cmd = aio.lcmd;
        if (result) *result = aio.result;
        return 1;

    case 1:
        r = PollSema(esid);
        if (cmd) {
            if (aio.ccmd) *cmd = aio.ccmd;
            else *cmd = aio.lcmd;
        }
        if (result) *result = aio.result;
        if (r == -1) return 0;
        return 1;
    }
    return -1;
}

/* takes the command slot for command, or returns the command that holds it, negated */
static int AioSetCommand(AIO_COMMAND command) /* derived name */
{
    int r = 0;

    DIntr();
    if (aio.ccmd) {
        r = -aio.ccmd;
        scePrintf("aio: overlapped operation %d, while %d\n", command, aio.ccmd);
    } else {
        aio.ccmd = command;
    }
    EIntr();
    return r;
}

/* takes the command slot, or leaves the function with the refusal; derived name */
#define AIO_SET_COMMAND(command)                                                                   \
    {                                                                                              \
        int r = AioSetCommand(command);                                                            \
        if (r < 0)                                                                                 \
            return r;                                                                              \
    }




































































































































































































































/*
 * The link removed this function: nothing refers to it. .debug has the records sce_dirent and
 * sce_stat, which nothing left here has a parameter or a variable of, so a function took the first,
 * which holds the second. threadmain reads the directory entry's address for AIOC_DREAD from a[1],
 * and what stood in the free lines above AioCdSearchFile stored it there. It has the one use that
 * lists the records; the rest of its text is not known.
 */
void AioDread(struct sce_dirent *buf) /* derived name */
{
    aio.a[1] = (int)buf;
}

int AioCdSearchFile(char *filename, sceCdlFILE *buf)
{

    AIO_SET_COMMAND(AIOC_CD_SEARCHFILE)
    strcpy(aio.name0, filename);
    aio.a[0] = (int)buf;
    SignalSema(ssid);
    return 0;
}

static void threadmain(void *param)
{
    int r;
    AIO *p = param;

    for (;;) {
        if (WaitSema(ssid) < 0) ExitDeleteThread();

        switch (p->ccmd) { case AIOC_NONE:
            r = 0;
            break;
        case AIOC_OPEN:
            r = sceOpen(p->name0, p->a[0], (unsigned int)p->a[1]); break;
        case AIOC_CLOSE:
            r = sceClose(p->a[0]); break;
        case AIOC_READ:
            r = sceRead(p->a[0], (void *)p->a[1], p->a[2]); break;
        case AIOC_WRITE:
            r = sceWrite(p->a[0], (void *)p->a[1], p->a[2]); break;
        case AIOC_LSEEK:
            r = sceLseek(p->a[0], p->a[1], p->a[2]); break;
        case AIOC_LSEEK64:
            r = sceLseek64(p->a[0], p->al, p->a[1]); break;
        case AIOC_CHSTAT:
            r = sceChstat(p->name0, (struct sce_stat *)p->a[0], p->a[1]);
            break;
        case AIOC_GETSTAT:
            r = sceGetstat(p->name0, (struct sce_stat *)p->a[0]); break;
        case AIOC_RENAME:
            r = sceRename(p->name0, p->name1); break;
        case AIOC_REMOVE:
            r = sceRemove(p->name0); break;
        case AIOC_READLINK:
            r = sceReadlink(p->name0, (char *)p->a[0], p->a[1]);
            break;
        case AIOC_SYMLINK:
            r = sceSymlink(p->name0, p->name1); break;
        case AIOC_CHDIR:
            r = sceChdir(p->name0); break;
        case AIOC_MKDIR:
            r = sceMkdir(p->name0, p->a[0]); break;
        case AIOC_RMDIR:
            r = sceRmdir(p->name0); break;
        case AIOC_DOPEN:
            r = sceDopen(p->name0); break;
        case AIOC_DCLOSE:
            r = sceDclose(p->a[0]); break;
        case AIOC_DREAD:
            r = sceDread(p->a[0], (struct sce_dirent *)p->a[1]); break;
        case AIOC_SYNC:
            r = sceSync(p->name0, p->a[0]); break;
        case AIOC_FORMAT:
            r = sceFormat(p->name0, (char *)p->a[0], (void *)p->a[1], p->a[2]);
            break;
        case AIOC_MOUNT:
            r = sceMount(p->name0, (char *)p->a[0], p->a[1], (void *)p->a[2], p->a[3]);
            break;
        case AIOC_UMOUNT:
            r = sceUmount(p->name0); break;
        case AIOC_DEVCTL:
            r = sceDevctl(p->name0, p->a[0], (void *)p->a[1], p->a[2], (void *)p->a[3], p->a[4]);

            break;
        case AIOC_IOCTL2:
            r = sceIoctl2(p->a[0], p->a[1], (void *)p->a[2], p->a[3], (void *)p->a[4], p->a[5]);

            break;
        case AIOC_CD_SEARCHFILE:
            r = sceCdSearchFile((sceCdlFILE *)p->a[0], p->name0); break;
        default: r = -1;
            scePrintf("aio: unknown i/o operation.\n");
            break;
        }

        p->result = r;
        p->lcmd = p->ccmd;
        p->ccmd = AIOC_NONE;
        SignalSema(esid);
    }
}

int AioInit(int priority)
{
    struct SemaParam sp;
    struct ThreadParam tp;
    static unsigned char stack[8192];

    sp.initCount = 0;
    sp.maxCount = 1;
    sp.option = 0;
    ssid = CreateSema(&sp);

    sp.initCount = 0;
    sp.maxCount = 1;
    sp.option = 0;
    esid = CreateSema(&sp);

    tp.entry = threadmain;
    tp.stack = stack;
    tp.stackSize = sizeof(stack);
    tp.initPriority = priority;
    tp.gpReg = &_gp;
    tid = CreateThread(&tp);

    memset(&aio, 0, sizeof(aio));
    StartThread(tid, &aio);
    return 0;
}

/*
 * The link removed this function: nothing refers to it. .debug names esid and ssid before the
 * variables of AioInit, which only a last function that uses these two, ssid first, gives. The form
 * of the statements is derived; the rest of its text is not known.
 */
void AioExit(void) /* derived name */
{
    ssid = 0;
    esid = 0;
}
