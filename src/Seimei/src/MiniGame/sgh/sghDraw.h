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
void PlayMi3(MDLMNG *lpMdlMng);                /* Anim.c */
void MasterMove(MDLMNG *lpMdlMng);             /* Anim.c */
unsigned int CheckDrawModel(MDLMNG *lpMdlMng); /* Draw.c */
void DrawModel(MDLMNG *lpMdlMng);              /* Draw.c */
void MGDrawShadow(MDLMNG *lpMdlMng);           /* Shadow.c */

void sghDraw(void);

#endif /* SEIMEI_SGHDRAW_H */
