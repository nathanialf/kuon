/* libgraph.a member graph003.o */
#include <eekernel.h>
#include <eestruct.h>
#include <libgraph.h>
#include <sifdev.h>
#include <stdlib.h>

/* the magnification that brings a line of w pixels to 2560 dots */
#define MAGH(w) (((w) + 2559) / (w)) /* derived name */

/* a DISPLAY register's value; dx is a sum in 64 bits, dy in 32 */
#define DISPLAY(magh, dh, dx, dy, dw) /* derived name */                                           \
    (((long long)(magh) << 23) | ((long long)(dh) << 44) | ((long long)dx & 0xFFF) |               \
     ((long long)((dy) & 0xFFF) << 12) | ((long long)(dw) << 32))

/* Whether the ROMVER date, the eight digits before the last newline, is later
   than 2001-06-08.  -1 when it cannot be read. */
static int checkModelVersion(void)
{
    char ver[256];
    int fd;
    unsigned int n;

    fd = sceOpen("rom0:ROMVER", 1);
    if (fd < 0) {
        return -1;
    }
    for (n = 0; n < 256; n++) {
        sceRead(fd, &ver[n], 1);
        if (ver[n] == 0) {
            break;
        }
    }
    sceClose(fd);
    return atoi(&ver[n - 9]) > 20010608;
}

/* the kernel's system call 128: the offsets of a display mode */
static void _GetGsDxDyOffset(int omode, int *dx, int *dy, int *dw, int *dh)
{
    __asm__ __volatile__("li $3, 128\n\tsyscall");
}

/* The display environment of a w by h picture in the mode sceGsResetGraph set;
   dx and dy move it, in pixels. */
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam *gp = sceGsGetGParam();
    int odx, ody, odw, odh;

    if (gp->omode != 2 && gp->omode != 3 && checkModelVersion()) {
        _GetGsDxDyOffset(gp->omode, &odx, &ody, &odw, &odh);
    } else {
        odx = ody = odw = odh = 0;
    }

    *(long *)&disp->pmode = 0x66;
    if (gp->inter != 0) {
        if (gp->ffmd != 0) {
            *(long *)&disp->smode2 = 3;
        } else {
            *(long *)&disp->smode2 = 1;
        }
    } else {
        *(long *)&disp->smode2 = 2;
    }
    *(long *)&disp->dispfb =
        ((long long)(psm & 0xF) << 15) | ((long long)(((w + 63) >> 6) & 0x3F) << 9);

    if (gp->omode == 2) { /* NTSC */
        if (gp->inter == 1) {
            *(long *)&disp->display =
                DISPLAY(MAGH(w) - 1, (gp->ffmd != 0 ? h * 2 : h) - 1, 636 + dx * MAGH(w) + odx,
                        dy + ody + 50, MAGH(w) * w - 1);
        } else {
            *(long *)&disp->display = DISPLAY(MAGH(w) - 1, h - 1, 636 + dx * MAGH(w) + odx,
                                              dy + ody + 25, MAGH(w) * w - 1);
        }
    } else if (gp->omode == 3) { /* PAL */
        if (gp->inter == 1) {
            *(long *)&disp->display =
                DISPLAY(MAGH(w) - 1, (gp->ffmd != 0 ? h * 2 : h) - 1, 656 + dx * MAGH(w) + odx,
                        dy + ody + 72, MAGH(w) * w - 1);
        } else {
            *(long *)&disp->display = DISPLAY(MAGH(w) - 1, h - 1, 656 + dx * MAGH(w) + odx,
                                              dy + ody + 36, MAGH(w) * w - 1);
        }
    } else if (gp->omode == 0x50) { /* 480 lines, progressive */
        *(long *)&disp->display =
            DISPLAY(1, h - 1, 232 + (720 - w) / 2 * 2 + dx * 2 + odx, dy + ody + 35, w * 2 - 1);
    } else {
        scePrintf("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n", gp->omode);
    }
    *(long *)&disp->bgcolor = 0;
}
