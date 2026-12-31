/*
 * sghMain.h
 *
 * The sugoroku game's main loop. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghMain.c).
 */
#ifndef SEIMEI_SGHMAIN_H
#define SEIMEI_SGHMAIN_H

#include "sce/libvu0.h"
#include "DrawMng.h"
#include "Main.h"
#include "Model.h"
#include "Snd.h"

/* Sound/VagStm.c, whose header does not declare them yet. */
void PlayGeneralVagStm(int id);
int CheckVagStmState(unsigned char track);

int sghMainLoop(void);

#endif /* SEIMEI_SGHMAIN_H */
