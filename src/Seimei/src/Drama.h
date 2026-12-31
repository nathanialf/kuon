/*
 * Drama.h (header name derived: the image names only Drama.c)
 *
 * The dramas (event scenes): a file of cuts, each a camera, models, lights and what else happens
 * on its frames, and the control record of the one that plays.
 */
#pragma once

#include "sce/libvu0.h"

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

/* The file: the head, the data of the cameras, the models and the lights, then the cuts. */
typedef struct {
    unsigned int version;
    unsigned short cam_num;
    unsigned short mdl_num;
    unsigned short cut_num;
    unsigned short lit_num;
    unsigned int cutData;
    sceVu0FVECTOR InitPos;
    sceVu0FVECTOR InitAng;
    unsigned char cinema_off;
    unsigned char gameover;
    unsigned char nextScene;
    unsigned char nextCamera;
    unsigned char bContinue;
    unsigned char nextDrama;
    unsigned char whiteIn;
    unsigned char unused0[1];
    unsigned int unused1[2];
} DRAMA_HEAD; /* derived name */

typedef struct {
    char filename[128];
    unsigned int filesize;
    unsigned int offset;
    unsigned char data_type;
    unsigned char unused0[3];
    int mdl_id;
    unsigned int unused1[4];
} DRAMA_DATA_INFO; /* derived name */

typedef struct {
    unsigned short cut_id;
    unsigned short data_num;
    unsigned short frames;
    unsigned short unused0;
    unsigned int frameData;
    unsigned int unused1[5];
} DRAMA_CUT; /* derived name */

/* What happens on a frame: a head, and by its kind one of the three records after it. */
typedef struct {
    unsigned char kind;
    unsigned char unused0[3];
    unsigned short frame;
    unsigned short framen;
    unsigned int unused1[2];
} DRAMA_FRAME_HEAD; /* derived name */

typedef struct {
    unsigned short cam_id;
    unsigned short cam_frame;
    unsigned short unused[6];
} DRAMA_FRAME_CAM; /* derived name */

typedef struct {
    unsigned char act;
    unsigned char unused0[3];
    unsigned short mdl_id;
    unsigned short value;
    unsigned int unused1[2];
} DRAMA_FRAME_MDL; /* derived name */

typedef struct {
    unsigned char act;
    unsigned char flag[3];
    unsigned short value[6];
} DRAMA_FRAME_ETC; /* derived name */

extern DRAMA_MNG *lpDramaMng;

void InitDramaMng(void);
void ReadDramaData(int sceneID, int dramaID, int bSetUp);
void RemapDramaData(void *lpBuf);
void SetDramaData(void);
void PlayDrama(void);
void CheckDramaFreeFlag(void);
int GetDramaFreeFlag(void);
int GetDramaReadFlag(void);
void CheckFreeDramaData(void);
int CheckDramaGameOver(void);
