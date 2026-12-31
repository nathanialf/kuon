#include "unknown.h"

void SetPadVibHeart(void)
{
    PadSetVib(D_003a6410.port, 0, 3.0f, 30.0f, 0, 0);
    PadSetVib(D_003a6410.port, 0, 3.0f, 60.0f, 0, 20);
    PadSetVib(D_003a6410.port, 0, 3.0f, 1.0f, 1, 0);
    PadSetVib(D_003a6410.port, 0, 3.0f, 1.0f, 1, 20);
}
