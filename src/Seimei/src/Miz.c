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

/* The link removed this function.  The debug information has a model and a morph key among the types a
   function of this file took, and MorphMng, which nothing left uses.  Names, members and the form of
   the statements are derived; the rest of its text is not known. */
void PlayMorph(struct _mdlmng *lpMdlMng, MIZ_MORPH *lpMizMorph) /* derived name */
{
    lpMdlMng->AnimSpeed = 0.0f;
    lpMizMorph->MorphValue = 0.0f;
    MorphMng[0].Frame = 0.0f;
}
