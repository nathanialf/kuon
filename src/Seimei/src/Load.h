/*
 * Load.h (header name derived: the image names only Load.c)
 *
 * The loading screen and the loads between scenes.
 */
#pragma once

#include "File.h"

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

/* The other sources' entry points this file calls, whose headers are not in the tree yet. */
void LoadDebugParam(void);                                         /* Debug.c */
void DrawSynch(void);                                              /* Draw.c */
void ResetVramAddr(void);                                          /* Vram.c */
void SetSceneLoad(unsigned short scene_id, unsigned short cam_id); /* Scene.c */
int FsFontGetSize(float *pWidth, float *pHeight, unsigned short *str,
                  unsigned short lastCode);                                   /* FsFont.c */
int FsFontSetPiecesParam(unsigned char piecePixel, unsigned short moveRange); /* FsFont.c */
int FsFontSetScale(float x, float y);                                         /* FsFont.c */
int FsFontSetEnableColor(void);                                               /* FsFont.c */
int FsFontSetDisableColor(void);                                              /* FsFont.c */
int SND_Update(void);                                                         /* Snd.c */
void SFX_DeleteAll(int bImmediately_);                                        /* Sfx.c */
int KnMenuMng_ReLoadMenu(enum _KUON_MENU__RELOAD_FLAG_EN load_flag);          /* KuonMenu.c */
void MGFreeModel(void);                                                       /* MGLoad.c */
void MGLoadModel(void);                                                       /* MGLoad.c */
void MGFreeTexture(void);                                                     /* MGLoad.c */
void MGLoadTexture(void);                                                     /* MGLoad.c */
int SND_SecLoadPlayer(
    int id); /* Sec.c, as are the next three: Sound/Sec.h declares GameSt itself */
int SND_SecLoadMap(int id);
int SND_SecRemovePlayer(void);
int SND_SecRemoveMap(void);
