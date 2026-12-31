/*
 * sghMain.h
 *
 * The sugoroku game's main loop. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghMain.c).
 */
#ifndef SEIMEI_SGHMAIN_H
#define SEIMEI_SGHMAIN_H

#include "sce/libvu0.h"
#include "../../DrawMng.h"
#include "../../Main.h"
#include "../../Model.h"

void PlayGeneralVagStm(int id);            /* Sound/VagStm.c */
int CheckVagStmState(unsigned char track); /* Sound/VagStm.c */
int SND_Update(void);                      /* Sound/Snd.c */

int sghMainLoop(void);

#endif /* SEIMEI_SGHMAIN_H */
