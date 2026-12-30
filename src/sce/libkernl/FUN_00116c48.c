/* libkernl.a: the library's start-up, called by crt0 */
#include <libkernl_internal.h>
#include <libkernl_timer.h>

void FUN_00116c48(void)
{
    FUN_00116a10();
    FUN_00116b38();
    FUN_00117128();
    FUN_001172a0(2);
    FUN_001174e0();
    InitThread();
    FUN_00116d70();
    FUN_00116248();
    FUN_00118958();
}
