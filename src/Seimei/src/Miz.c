#include "Miz.h"
#include "Model.h"
#include "Remap.h"

/* The link removed this one: name and type are the debug information's (docs/FINISHING.md, F19). */
MORPH_MNG MorphMng[32];

void RemapMiz(void *lpBuf)
{
    int i;
    int j;
    MIZ_HEAD *lpMizHead = lpBuf;
    struct _anim_tbl *lpMizTbl = (struct _anim_tbl *)(lpMizHead + 1);
    MIZ_MORPH_CHAN *lpMizMorphChan;

    for (i = 0; i < lpMizHead->ObjNum; i++, lpMizTbl++) {
        REMAP(lpBuf, lpMizTbl->lpTodData);
        REMAP(lpBuf, lpMizTbl->lpMimeData);
        REMAP(lpBuf, lpMizTbl->lpMorphChanData);
        REMAP(lpBuf, lpMizTbl->lpLinkData);
        REMAP(lpBuf, lpMizTbl->lpChild);
        REMAP(lpBuf, lpMizTbl->lpSibling);

        lpMizMorphChan = lpMizTbl->lpMorphChanData;
        for (j = 0; j < lpMizTbl->MorphChanNum; j++, lpMizMorphChan++) {
            REMAP(lpBuf, lpMizMorphChan->lpMorphList);
        }
    }
}

/* The value of a morph channel at a frame.  The link removed this function and the next
   (docs/DECISIONS.md, "Rulings by the heuristic", 3): the debug information lists a morph key and a
   model among the types this file's functions take, and MorphMng, which nothing left uses.  Names
   and bodies are derived. */
/* derived name */
float GetMorphValue(MIZ_MORPH_CHAN *lpMizMorphChan, MIZ_MORPH *lpMizMorph, float Frame)
{
    int i;

    for (i = 1; i < lpMizMorphChan->KeyNum; i++, lpMizMorph++) {
        if (Frame < lpMizMorph[1].FrameNum)
            break;
    }
    return lpMizMorph->MorphValue;
}

/* Steps the frame of a morph animation at its model's speed. */
void PlayMorph(struct _mdlmng *lpMdlMng, int Index) /* derived name */
{
    MORPH_MNG *lpMorphMng = &MorphMng[Index];

    if (lpMorphMng->bPlay)
        lpMorphMng->Frame += lpMdlMng->AnimSpeed;
}
