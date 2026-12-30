/* libvu0.a: sceVu0CopyVectorXYZ.  The functions around it are VU0 code; the
   archive's member boundaries are not known. */
#include <libvu0.h>

void sceVu0CopyVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
