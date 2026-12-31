#include "Mic.h"
#include "Remap.h"

void InitMic(MDL_DATA *lpMdlData, void *lpBuf)
{
    MIC_HEAD *lpMicHead = lpBuf;
    MI3_INDEX *lpMi3Index = (MI3_INDEX *)(lpMicHead + 1);
    MI3HEAD *lpMi3Head;
    struct _mi3_object_st *lpMi3Obj;
    unsigned int i;
    unsigned int j;

    lpMdlData->lpMicHead = lpMicHead;
    lpMdlData->lpMi3Index = lpMi3Index;

    if (lpMicHead->Reserved == 0x77777777) {
        for (i = 0; i < lpMicHead->DataNum; i++, lpMi3Index++) {
            if (lpMi3Index->Offset)
                lpMi3Index->Offset = (unsigned int)((char *)lpBuf + lpMi3Index->Offset);

            lpMi3Head = (MI3HEAD *)lpMi3Index->Offset;
            lpMi3Obj = (struct _mi3_object_st *)(lpMi3Head + 1);
            for (j = 0; j < lpMi3Head->ObjectNum; j++, lpMi3Obj++) {
                REMAP(lpMi3Head, lpMi3Obj->lpTodData);
                REMAP(lpMi3Head, lpMi3Obj->lpMimeData);
                REMAP(lpMi3Head, lpMi3Obj->lpChild);
                REMAP(lpMi3Head, lpMi3Obj->lpSibling);
            }
        }
        if (lpMicHead->VectorOffset)
            lpMicHead->VectorOffset = (unsigned int)((char *)lpBuf + lpMicHead->VectorOffset);
        lpMicHead->Reserved = 1;
    }
}
