/* libcdvd.a: sceCdMmode. */
#include <eekernel.h>
#include <sifrpc.h>
#include <libcdvd_internal.h>
#include <libcdvd.h>

/* the member's .data: the S command, and the byte counts it sends and gets */
static int rpc_mmode = 34;
static int outcnt_mmode = 4;
static int incnt_mmode = 4;

int sceCdMmode(int media)
{
    int *sd = _sceCd_scmdsdata;
    int v;
    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
    sd[0] = media;
    sceSifWriteBackDCache(sd, 4);

    if (sceSifCallRpc(&_sceCd_cd_scmd, rpc_mmode, 0, sd, outcnt_mmode, _sceCd_scmdrdata,
                      incnt_mmode, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    v = *(int *)((int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return v;
}
