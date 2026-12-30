/* libkernl.a(glue.o) */
#include <eeregs.h>
#include <eekernel.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <unistd.h>
#include <libkernl_internal.h>

/* whether the tty is open: write and read open it on first use */
static int ttyinit = 0;

/* sbrk's current break, a static of sbrk's that starts at the end of the
   program's bss.  It is not defined there yet: its initialiser is the
   linker's _end, which tools/gen_link.py does not resolve. */
extern char *heap_ptr;

void sceResetttyinit(void)
{
    ttyinit = 0;
}

/* COP0 Status ($12), bit 16 = interrupts enabled */
#define STATUS_EIE 0x10000

/* the VBLANK-start bit of INTC_STAT, cleared by writing it back */
#define INTC_STAT_VBLANK 4

void VSync(void)
{
    int eie;

    eie = DIntr();
    *INTC_STAT = INTC_STAT_VBLANK;
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    while ((*INTC_STAT & INTC_STAT_VBLANK) == 0) {}
    eie = DIntr();
    *INTC_STAT = INTC_STAT_VBLANK;
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
}

long long VSync2(void)
{
    volatile int flag;      /* the kernel's vertical-blank handler writes both */
    volatile long long val; /* volatile: as flag */
    int eie;

    flag = 0;
    SetVSyncFlag((void *)&flag, (void *)&val);
    eie = DIntr();
    *INTC_STAT = INTC_STAT_VBLANK;
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    while ((*INTC_STAT & INTC_STAT_VBLANK) == 0 && flag == 0) {}
    eie = DIntr();
    *INTC_STAT = INTC_STAT_VBLANK;
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    return val;
}

int write(int fd, const void *buf, int size)
{
    if (fd - 1 < 2U) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) {
                return -1;
            }
            ttyinit = 1;
        }
        return sceTtyWrite(buf, size);
    }
    return -1;
}

int read(int fd, void *buf, int size)
{
    if (fd == 0) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) {
                return -1;
            }
            ttyinit = 1;
        }
        return sceTtyRead(buf, size);
    }
    return -1;
}

int open(void)
{
    *(int *)__errno() = 5;
    return -1;
}

int close(int fd)
{
    return -1;
}

int ioctl(void)
{
    return -1;
}

long lseek(int fd, long offset, int whence)
{
    return -1;
}

void *sbrk(int incr)
{
    int eie;
    int st;
    char *old;
    char *new;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        do {
            __asm__ __volatile__("di");
            __asm__ __volatile__("sync.p");
            __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
            st &= STATUS_EIE;
        } while (st);
    }
    new = heap_ptr + incr;
    if (new > (char *)EndOfHeap()) {
        *(int *)__errno() = 12;
        if (eie) {
            __asm__ __volatile__("ei");
        }
        return (void *)0xFFFFFFFF;
    }
    old = heap_ptr;
    heap_ptr = new;
    if (eie) {
        __asm__ __volatile__("ei");
    }
    return old;
}

int isatty(int fd)
{
    return 1;
}

int fstat(int fd, struct stat *st)
{
    st->st_blksize = 0;
    st->st_mode = S_IFCHR;
    return 0;
}

int getpid(void)
{
    return 1;
}

int kill(int pid, int sig)
{
    if (pid == 1) {
        Exit(sig);
    }
    return 0;
}

int stat(void)
{
    *(int *)__errno() = 5;
    return -1;
}

int unlink(void)
{
    *(int *)__errno() = 5;
    return -1;
}
