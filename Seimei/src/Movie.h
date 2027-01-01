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
