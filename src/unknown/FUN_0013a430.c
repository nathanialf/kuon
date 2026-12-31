#include "unknown.h"

void InitGameSt(int argc, char **argv)
{
    sceCdCLOCK clock;
    int i;

    memset(&D_003a6410, 0, sizeof(D_003a6410));
    D_003a6410.pad12 = 0;
    D_003a6410.pad11 = 1;
    D_003a6410.pad36 = 1.0f;
    D_003a6410.pad24 = 1;
    D_003a6410.pad45 = 1;
    D_003a6410.pad44 = 1;
    SetPadVibFlag(1);
    for (i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "@padviboff")) {
            SetPadVibFlag(0);
        }
    }
    D_003a6410.entry = 0;
    sceCdReadClock(&clock);
    srand(clock.second);
}
