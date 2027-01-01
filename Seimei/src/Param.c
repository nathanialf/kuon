#include "Param.h"
#include "Binder.h"
#include "sce/stddef.h"

static unsigned char *lpEneParamBuf = NULL;





















void ReadEneParam(void)
{
    ReadBinderFile("eneparam.bnd", (void **)&lpEneParamBuf, 0, FILETYPE_ENE_PARAM);
}

















ENEPARAM *GetEneParam(int EneID, unsigned char TeamNo)
{
    if (lpEneParamBuf == NULL) { return NULL; }

    if (TeamNo == 1) {
        return (ENEPARAM *)GetBindOffsetByIndex((BINDHEAD *)lpEneParamBuf, EneID);
    }




    return (ENEPARAM *)GetBindOffsetByIndex((BINDHEAD *)lpEneParamBuf, EneID + 50);
}
