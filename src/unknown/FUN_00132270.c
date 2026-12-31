#include "unknown.h"

void StartCamVibration(int kind, float value)
{
    D_00262048.value = value;
    D_00262048.kind = kind;
    D_00262048.count = 0;
}
