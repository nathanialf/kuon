/*
 * Mirror.h (header name derived: the image names only Mirror.c)
 *
 * Mirrors and water surfaces.
 */
#pragma once

#include "Model.h"

void InitMirror(void);
void SetMirror(unsigned char SceneNo, unsigned char CameraNo);
void DrawMirror(void);
void SetObjectParamMirror(MDL_DATA *lpMdlData);
