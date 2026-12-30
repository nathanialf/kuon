/*
 * Mic.h (header name derived: the image names only Mic.c)
 *
 * The model's Mi3 animation set: an index of files, each a tree of objects with key frames.
 */
#pragma once

#include "Anim.h"
#include "Model.h"

typedef struct {
    unsigned int FileSize;
    unsigned int DataNum;
    unsigned int VectorOffset;
    unsigned int Reserved;
} MIC_HEAD; /* derived name */

typedef struct {
    unsigned int Offset;
} MI3_INDEX; /* derived name */

void InitMic(MDL_DATA *lpMdlData, void *lpBuf);
