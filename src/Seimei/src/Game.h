/*
 * Game.h (header name derived: the image names only Game.c)
 *
 * The game loop: starting a game, its data, and one frame of it.
 */
#pragma once

void InitGameData(void);
void InitGameDataAfterLoad(void);
void LoadGameTexture(void);
void ResetGameData(void);
int GameLoop(void);
void *GetGameTexList(void);
