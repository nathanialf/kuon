/*
 * Load.h (header name derived: the image names only Load.c)
 *
 * The loading screen and the loads between scenes.
 */
#pragma once

void LoadPrevGameLoop(void);
void FreePrevGameLoop(void);
void LoadPrevTitleLoop(void);
void FreePrevTitleLoop(void);
void LoadMiniGameData(void);
void FreeMiniGameData(void);
void SetInitLoadScene(void);
void LoadLoadingTexture(void);
void FreeLoadingTexture(void);
void LoadingLoop(void);
