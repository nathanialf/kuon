/*
 * sghDraw.h
 *
 * The sugoroku screen's drawing. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghDraw.c).
 */
#ifndef SEIMEI_SGHDRAW_H
#define SEIMEI_SGHDRAW_H

#include "../../Model.h"

/* Entry points of files whose headers are not in the tree yet. */
void PlayMi3(struct _mdlmng *lpMdlMng);                /* Anim.c */
void MasterMove(struct _mdlmng *lpMdlMng);             /* Anim.c */
unsigned int CheckDrawModel(struct _mdlmng *lpMdlMng); /* Draw.c */
void DrawModel(struct _mdlmng *lpMdlMng);              /* Draw.c */
void MGDrawShadow(struct _mdlmng *lpMdlMng);           /* Shadow.c */

void sghDraw(void);

#endif /* SEIMEI_SGHDRAW_H */
