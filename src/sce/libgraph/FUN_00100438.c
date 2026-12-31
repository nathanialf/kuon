/* libgraph.a: which member holds this is not known; its caller is
   sceGsSetDefDispEnv, just after it. */
#include <eekernel.h>
#include <sifdev.h>
#include <stdlib.h>

/* Whether the ROMVER date, the eight digits before the last newline, is later
   than 2001-06-08.  -1 when it cannot be read. */
int checkModelVersion(void)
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
