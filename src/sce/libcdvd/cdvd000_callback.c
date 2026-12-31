/* libcdvd.a(cdvd000): the end of an N command, from the SIF interrupt. */
#include <eekernel.h>
#include <sifrpc.h>
#include <libcdvd_internal.h>

void _sceCd_cd_callback(void *data)
{
    int *result = data;

    sceCdCbfunc_num = result[0];
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        return;
    }
    iSignalSema(_sceCd_ncmd_semid);
    if (cb_thid != 0 && sceCdCbfunc != 0) {
        iSignalSema(cb_semid);
    } else {
        _sceCd_c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}
