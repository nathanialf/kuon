/* libcdvd.a: sceCdMmode. */
#include <eekernel.h>
#include <sifrpc.h>
#include <libcdvd_internal.h>
#include <libcdvd.h>

/* the member's .data: the S command, and the byte counts it sends and gets */
static int mmodeCmd = 34;  /* derived name */
static int mmodeSsize = 4; /* derived name */
static int mmodeRsize = 4; /* derived name */

int sceCdMmode(int media)
{
    int *sd = _sceCd_scmdsdata;
    int v;
    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
    sd[0] = media;
    sceSifWriteBackDCache(sd, 4);

    if (sceSifCallRpc(&_sceCd_cd_scmd, mmodeCmd, 0, sd, mmodeSsize, _sceCd_scmdrdata, mmodeRsize, 0,
                      0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    v = *(int *)((int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return v;
}
