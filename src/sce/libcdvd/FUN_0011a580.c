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
    if (D_00226454 != 0 && D_00260780 != 0) {
        iSignalSema(D_00226460);
    } else {
        _sceCd_c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}
