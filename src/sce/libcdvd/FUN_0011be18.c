/* libcdvd.a: S command 5, one word sent, a result and a word returned. */
#include <eekernel.h>
#include <sifrpc.h>
#include <libcdvd_internal.h>
#include <libcdvd.h>

int FUN_0011be18(int arg, int *out)
{
    int *sd = _sceCd_scmdsdata;
    int *p;
    int v;

    if (_sceCd_scmd_prechk(26) == 0) {
        return -1;
    }
    sd[0] = arg;
    sceSifWriteBackDCache(sd, 4);
    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 5, 0, sd, 4, p, 8, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }
    if (out != 0) {
        *out = *(int *)((int)(p + 1) | 0x20000000);
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return v;
}
