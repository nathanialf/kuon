/*
 * util.h (header name derived: the image names only util.c)
 *
 * A manager's state and timing, and whole-file reading.
 */
#pragma once

#include "sce/libvu0.h"

struct _MNG_STATE_ST {
    int state;
    unsigned int flag;
    unsigned int calc_total_time;
    unsigned int total_time;
    unsigned int get_time;
    unsigned int dmy[3];
};

extern sceVu0FVECTOR g_ZeroVec;
extern sceVu0FMATRIX g_UnitMat;

#ifdef VERSION_JPN
int ReadFile(unsigned char **pOutputData, char *pFileName);
#else
int ReadFile(unsigned char **pOutputData, char *pFileName, int file_type);
#endif
void *_MemAlloc(unsigned int size);
int MngState_Init(struct _MNG_STATE_ST *pMngState);
void MngState_ResetTime(struct _MNG_STATE_ST *pMngState);
void MngState_GetStartTime(struct _MNG_STATE_ST *pMngState);
void MngState_GetEndTime(struct _MNG_STATE_ST *pMngState);
int MngState_UpdateExeCheck(struct _MNG_STATE_ST *pMngState);
int MngState_DrawExeCheck(struct _MNG_STATE_ST *pMngState);
#ifndef VERSION_JPN
float GetDist_(float *v1, float *v2);
#endif
