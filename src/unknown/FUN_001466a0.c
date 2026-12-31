#include "unknown.h"

void _fsmc_OpenErrMess(int code)
{
    if (code >= 0) {
        D_00782180.result = 0;
    } else if (code == -2) {
        D_00782180.result = 3;
    } else if (code == -3) {
        D_00782180.result = 30;
    } else if (code == -4) {
        D_00782180.result = 100;
    } else if (code == -5) {
        D_00782180.result = 100;
    } else if (code == -7) {
        D_00782180.result = 100;
    } else if (code < -10) {
        D_00782180.result = 1;
    } else {
        D_00782180.result = 100;
    }
}
