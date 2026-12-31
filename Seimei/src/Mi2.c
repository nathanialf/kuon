#include "Mi2.h"
#include "Remap.h"






















void RemapMi2(void *lpBuf)
{
    int i;
    int j;
    MI2_HEAD *lpMi2Head = lpBuf;
    struct _anim_tbl *lpMi2Tbl = (struct _anim_tbl *)(lpMi2Head + 1);
    MI2_TOD *lpTod;
    for (i = 0; i < lpMi2Head->ObjNum; i++, lpMi2Tbl++) {
        REMAP(lpBuf, lpMi2Tbl->lpTodData);
        REMAP(lpBuf, lpMi2Tbl->lpMimeData);
        REMAP(lpBuf, lpMi2Tbl->lpChild);
        REMAP(lpBuf, lpMi2Tbl->lpSibling);
        lpTod = lpMi2Tbl->lpTodData;

        for (j = 0; j < lpMi2Tbl->TodKeyNum; j++, lpTod++) lpTod->KeyNo = j;
    }
}
