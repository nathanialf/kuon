/*
 * Filter.h (header name derived: the image names only Filter.c)
 *
 * Full screen filters.
 */
#pragma once

void ClearFadedFilter(void);
void DrawFadedFilter(void);
void MakeFadedFilter(void);
void InitPcrtc(void);
void SetPcrtc(void);
void SetBlurFilter(int Mode);
void DrawBlurFilter(void);
unsigned char CheckDarkFilter(void);
void DrawDarkFilter(void);
void DrawNegaPosiFilter(void);
void InitGlareFilter(void);
void SetGlareFilter(int Mode);
void DrawGlareFilter(void);
void DrawBilinerFilter(void);
void DrawFrameFilter(void);
void DrawBrightnessFilter(void);
void InitTVEffect(void);
void CheckTVEffect(void);
void DrawTVEffect(void);
