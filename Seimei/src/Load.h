/*
 * Load.h (header name derived: the image names only Load.c)
 *
 * The loading screen and the loads between scenes.
 */
#pragma once

#include "File.h"

/* The parameters are unused: the image has the argument counts from main and no names. */
void LoadPrevGameLoop(int argc, char **argv);
void FreePrevGameLoop(void);
void LoadPrevTitleLoop(int argc, char **argv);
void FreePrevTitleLoop(void);
void LoadMiniGameData(int argc, char **argv);
void FreeMiniGameData(void);
void SetInitLoadScene(int argc, char **argv);
void LoadLoadingTexture(void);
void FreeLoadingTexture(void);
void LoadingLoop(void);
