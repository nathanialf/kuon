/*
 * Hmd.h (header name derived: the image names only Hmd.c)
 *
 * The hit model: collision of characters, lines and the camera with the map.
 */
#pragma once

struct _mdlmng;

float CheckHitMapLine(float (*lpPos)[4], float (*lpVec)[4]);
unsigned int CheckHitMapGetMdlMng(struct _mdlmng *lpMdlMng, struct _mdlmng **HitMdlMng);
