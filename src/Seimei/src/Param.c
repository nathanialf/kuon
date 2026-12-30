#include "Param.h"

static unsigned char *lpEneParamBuf;

void ReadEneParam(void)
{
    ReadBinderFile("eneparam.bnd", (void **)&lpEneParamBuf, 0, 23);
}

ENEPARAM *GetEneParam(int EneID, unsigned char TeamNo)
{
    if (lpEneParamBuf == 0) {
        return 0;
    }
    if (TeamNo == 1) {
        return (ENEPARAM *)GetBindOffsetByIndex(lpEneParamBuf, EneID);
    }
    return (ENEPARAM *)GetBindOffsetByIndex(lpEneParamBuf, EneID + 50);
}
