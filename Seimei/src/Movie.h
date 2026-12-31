/*
 * Movie.h (header name derived: the image names only Movie.c)
 *
 * Movie playback.
 */
#pragma once

int SetKuonMovie(int MovieId);
#ifdef VERSION_JPN
void LoadMovieMessage(void);
void SetMovieMessageMovie(void);
void ClearMovieMessage(void);
#endif

/* The message overlay the movie draws, fslib's fsmmo, whose source is not in the tree yet. */
int fsmmo_GetMemorySize(void *lpFile);
int fsmmo_Initialize(void *lpFile, void *lpWork);
void fsmmo_SetBlurNum(int num);
int fsmmo_Exec(void);
