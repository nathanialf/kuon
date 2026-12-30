/* libvu0.a: sceVu0RotMatrix.  The functions around it are VU0 code; the
   archive's member boundaries are not known. */
#include <libvu0.h>

void sceVu0RotMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, sceVu0FVECTOR rot)
{
    sceVu0RotMatrixZ(dst, src, rot[2]);
    sceVu0RotMatrixY(dst, dst, rot[1]);
    sceVu0RotMatrixX(dst, dst, rot[0]);
}
