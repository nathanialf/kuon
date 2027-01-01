/*
 * MovePath.h (header name derived: the image names only MovePath.c)
 *
 * Way points a character walks along.
 */
#pragma once

#include "Model.h"

struct _pathdata {
    sceVu0FVECTOR Pos;
    struct _pathdata *lpParent;
    struct _pathdata *lpChild;
};

typedef struct {
    unsigned char bUse;
    unsigned char bLost;
    unsigned char bLoop;
    unsigned char Type;
    int CtrlId;
    struct _pathdata *lpNowPath;
    struct _pathdata *lpPrePath;
    struct _pathdata PathData[16];
    unsigned short EndAnimId;
    unsigned short MoveAnimId;
    float AngCorrect;
    int unused1[2];
} PATH_MNG; /* derived name */

void InitMovePath(void);
PATH_MNG *GetFreeMovePath(void);
PATH_MNG *GetMovePath(unsigned char Type, int CtrlId);
int UpdateMovePath(struct _mdlmng *lpMdlMng);
void FreeMovePath(void);
int UpdateMovePathTotter(struct _mdlmng *lpMdlMng);
