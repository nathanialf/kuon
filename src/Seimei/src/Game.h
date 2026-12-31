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

/* The other sources' entry points this file calls, whose headers are not in the tree yet. */
struct _mdlmng;
struct _ETC_EVENT_MNG_ST;
extern struct _ETC_EVENT_MNG_ST g_EtcEventMng; /* EtcEvent.c */
