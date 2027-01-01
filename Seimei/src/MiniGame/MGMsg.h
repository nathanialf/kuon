/*
 * MGMsg.h
 *
 * The colours of a choice in the minigame's messages. The image does not name its headers: this
 * one is derived from the two colours being static in each of GameFunc.c, MGInit.c and
 * sgh/sghMsg.c, and in no other file.
 */
#ifndef SEIMEI_MGMSG_H
#define SEIMEI_MGMSG_H

#include "Font.h"

static const FONT_COLOR CL_CHOICE = {255, 153, 0, 128};
static const FONT_COLOR CL_UNCHOICE = {255, 255, 255, 48};

#endif /* SEIMEI_MGMSG_H */
