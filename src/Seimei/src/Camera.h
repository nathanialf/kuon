/*
 * Camera.h (header name derived: the image names only Camera.c)
 *
 * The scene cameras: the path data of a scene's or a drama's cameras and the state of its playback.
 */
#ifndef SEIMEI_CAMERA_H
#define SEIMEI_CAMERA_H

#include "Model.h"

typedef struct {
    unsigned char *lpCamData;        /* 0 */
    int nowIndex;                    /* 4 */
    float frame;                     /* 8 */
    unsigned char LockDirFlag;       /* 12 */
    char LockL3V;                    /* 13 */
    char LockL3H;                    /* 14 */
    unsigned char noneUpdate;        /* 15 */
    unsigned char eraseMap[256][48]; /* 16 */
} CAM_INFO;                          /* derived name */

typedef struct {
    char cam_name[16];          /* 0 */
    unsigned short cam_id;      /* 16 */
    unsigned short cam_type;    /* 18 */
    unsigned short pos_key_num; /* 20 */
    unsigned short ang_key_num; /* 22 */
    unsigned short fov_key_num; /* 24 */
    unsigned short wall_num;    /* 26 */
    float fov;                  /* 28 */
    float position[4];          /* 32 */
    float angle[4];             /* 48 */
    unsigned int posData;       /* 64 */
    unsigned int angData;       /* 68 */
    unsigned int fovData;       /* 72 */
    unsigned int wallData;      /* 76 */
    unsigned int mapInfo;       /* 80 */
    unsigned int charData;      /* 84 */
    unsigned char limitAngX;    /* 88 */
    unsigned char limitAngY;    /* 89 */
    unsigned char bUseAng;      /* 90 */
    unsigned char unused1;      /* 91 */
    unsigned int ambData;       /* 92 */
    unsigned int reverbData;    /* 96 */
    unsigned int unused2[3];    /* 100 */
} CAM_PATH;                     /* derived name */

typedef struct {
    float range_holy; /* 0 */
    float range_vert; /* 4 */
    float freq_holy;  /* 8 */
    float freq_vert;  /* 12 */
} CAM_VIB;            /* derived name */

float (*GetCameraPos(void))[4];
float (*GetCameraAng(void))[4];
void InitCamera(void);
void RemapCamData(void *lpBuf);
void SetCameraPos(float *pos);
void SetCameraAng(float *ang);
void SetCameraFov(float fov);
void UpdateCamera(void);
unsigned int CheckBackOfCamera(float *Pos);
unsigned int CheckPosOutOfSight(float *Pos);
unsigned int CheckDrawMapByCamParam(int MapNo);
void SetEraseMapData(CAM_INFO *lpCamInfo);
CAM_PATH *GetCamPathData(CAM_INFO *lpCamInfo, int index);
void UpdateCamAnim(CAM_INFO *lpCamInfo, struct _mdlmng *lpTarget);
void SetCamDirLockFlag(char L3V, char L3H);
unsigned int CheckCamDirLock(char L3V, char L3H);
void FreeGameCamData(int bDataFree);
void FreeDramaCamData(void);
int GetCurCamID(void);
CAM_INFO *GetCamInfo(void);
CAM_INFO *GetDramaCamInfo(int cut_id);
CAM_INFO *GetGameCamInfo(void);
void SetCamAmbient(CAM_PATH *lpCamPath);
void SetCamReverb(CAM_PATH *lpCamPath);
void SetCamCtrlMode(unsigned int mode);
unsigned int GetCamCtrlMode(void);
void SetTargetFreeCamera(int index);
void SetCamEnv(CAM_INFO *lpCamInfo, int Index);
void SetCamPathDirect(int CamIndex);
void SetCamVibration(CAM_VIB *lpVib);
void StartCamVibration(float sec, int type);

#endif /* SEIMEI_CAMERA_H */
