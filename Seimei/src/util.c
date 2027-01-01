/*
 * util.c
 *
 * A manager's state and timing, whole-file reading, and two constants every file shares.
 */
#include "util.h"

#include "File.h"
#include "Main.h"
#include "Memory.h"
#include "sce/math.h"

sceVu0FVECTOR g_ZeroVec = {0.0f, 0.0f, 0.0f, 1.0f};

sceVu0FMATRIX g_UnitMat = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};


















/* Reads a whole file into a buffer allocated for it. */
#ifdef VERSION_JPN
int ReadFile(unsigned char **pOutputData, char *pFileName)
#else
int ReadFile(unsigned char **pOutputData, char *pFileName, int file_type)
#endif
{

#ifdef VERSION_JPN
    int ret = FileRead(pFileName, -1, pOutputData, 1, -1, FILETYPE_RTA, 0);
#else
    int ret = FileRead(pFileName, -1, pOutputData, 1, -1, file_type, 0);
#endif

    if (ret <= 0)
    {
        *pOutputData = NULL;
        return 0;
    }
    return 1;
}




void *_MemAlloc(unsigned int size)
{
    void *ret = MemAlloc(size);

    return ret;
}











int MngState_Init(struct _MNG_STATE_ST *pMngState)
{
    pMngState->state = 0;
    pMngState->flag = 0;
    pMngState->total_time = 0;
    pMngState->calc_total_time = 0;
    pMngState->get_time = 0;

    return 1;
}

/* Closes the frame's total and starts the next one. */
void MngState_ResetTime(struct _MNG_STATE_ST *pMngState)
{
    pMngState->total_time = pMngState->calc_total_time;
    pMngState->calc_total_time = 0;
}








void MngState_GetStartTime(struct _MNG_STATE_ST *pMngState)
{
    pMngState->get_time = GetTime();
}


void MngState_GetEndTime(struct _MNG_STATE_ST *pMngState)
{
    pMngState->calc_total_time += GetTime() - pMngState->get_time;
    pMngState->get_time = 0;
}







int MngState_UpdateExeCheck(struct _MNG_STATE_ST *pMngState)
{
    switch (pMngState->state)
    {
    case 2:
        break;



    default:
        return 0;
    }







    return !(pMngState->flag & 2);



}

























int MngState_DrawExeCheck(struct _MNG_STATE_ST *pMngState)
{
    return !(pMngState->flag & 4);



}

#ifndef VERSION_JPN
float GetDist_(float *v1, float *v2)
{
    float dx, dy, dz, dd;





    dx = v2[0] - v1[0];
    dy = v2[1] - v1[1];
    dz = v2[2] - v1[2];
    dd = sqrtf(dx * dx + dy * dy + dz * dz);

    return dd;
}
#endif
