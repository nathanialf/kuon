/*
 * Drama.h (header name derived: the image names only Drama.c)
 *
 * The drama (event scene) control record.
 */
#pragma once

typedef struct {
    unsigned char *lpDramaData;
    float nowFrame;
    float prevFrame;
    unsigned short cut_id;
    unsigned char DramaStopFlag;
    unsigned char DramaFreeFlag;
    unsigned char readFlag;
    unsigned char drama_id;
    unsigned char SkipStart;
    unsigned char DramaSkipFlag;
    unsigned char bContinue;
    unsigned char nextDrama;
    unsigned char GameOver;
    unsigned char NoNext;
} DRAMA_MNG; /* derived name */

extern DRAMA_MNG *lpDramaMng;
