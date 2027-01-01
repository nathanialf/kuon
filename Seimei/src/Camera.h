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
    sceVu0FVECTOR position;     /* 32 */
    sceVu0FVECTOR angle;        /* 48 */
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

/* The file: the head, then the paths, the dummies' paths and the walls at the offsets it gives. */
typedef struct {
    char mg_code[4];              /* 0 */
    unsigned int file_size;       /* 4 */
    unsigned int ver;             /* 8 */
    unsigned short scene_id;      /* 12 */
    unsigned short cam_num;       /* 14 */
    unsigned short map_parts_num; /* 16 */
    unsigned short wall_num;      /* 18 */
    unsigned short prim_num;      /* 20 */
    unsigned short vert_num;      /* 22 */
    unsigned int camPath;         /* 24 */
    unsigned int dmyPath;         /* 28 */
    unsigned int wallData;        /* 32 */
    unsigned short chardata_num;  /* 36 */
    unsigned char drama_flag;     /* 38 */
    unsigned char drama_id;       /* 39 */
    unsigned int unused1[2];      /* 40 */
} CAM_HEAD;                       /* derived name */

/* The path that gives a camera its frame from where the character stands. */
typedef struct {
    char name[16];              /* 0 */
    unsigned short dummy_id;    /* 16 */
    unsigned short pos_key_num; /* 18 */
    unsigned int posData;       /* 20 */
    unsigned int unused1[2];    /* 24 */
    sceVu0FVECTOR position;     /* 32 */
} CAM_DMY_PATH;                 /* derived name */

/* A wall that switches the camera, or the scene, of the one who walks through it. */
typedef struct {
    char wall_name[16];      /* 0 */
    char cam_name[16];       /* 16 */
    unsigned short wall_id;  /* 32 */
    unsigned short scene_id; /* 34 */
    unsigned short cam_id;   /* 36 */
    unsigned short prim_num; /* 38 */
    unsigned int primData;   /* 40 */
    unsigned int vertData;   /* 44 */
    unsigned int unused1[4]; /* 48 */
} CAM_WALL;                  /* derived name */

typedef struct {
    unsigned short key;       /* 0 */
    unsigned short nframe;    /* 2 */
    unsigned short key_no;    /* 4 */
    unsigned short unused1;   /* 6 */
    unsigned int unused2[2];  /* 8 */
    sceVu0FVECTOR local_pos;  /* 16 */
    sceVu0FVECTOR pos_intan;  /* 32 */
    sceVu0FVECTOR pos_outtan; /* 48 */
} CAM_POS_KEY;                /* derived name */

typedef struct {
    unsigned short key;       /* 0 */
    unsigned short nframe;    /* 2 */
    unsigned short key_no;    /* 4 */
    unsigned short unused1;   /* 6 */
    unsigned int unused2[2];  /* 8 */
    sceVu0FVECTOR local_ang;  /* 16 */
    sceVu0FVECTOR ang_intan;  /* 32 */
    sceVu0FVECTOR ang_outtan; /* 48 */
} CAM_ANG_KEY;                /* derived name */

typedef struct {
    unsigned short key;     /* 0 */
    unsigned short nframe;  /* 2 */
    float fov_angle;        /* 4 */
    unsigned short key_no;  /* 8 */
    unsigned short unused1; /* 10 */
    unsigned int unused2;   /* 12 */
} CAM_FOV_KEY;              /* derived name */

typedef struct {
    short type;     /* 0 */
    short volume;   /* 2 */
    short delay;    /* 4 */
    short feedback; /* 6 */
    short depth;    /* 8 */
    char envvol[4]; /* 10 */
    char dummy[2];  /* 14 */
} CAM_REVERB;       /* derived name */

typedef struct {
    float range_holy; /* 0 */
    float range_vert; /* 4 */
    float freq_holy;  /* 8 */
    float freq_vert;  /* 12 */
} CAM_VIB;            /* derived name */

/* What moves the game's camera, SetCamCtrlMode's argument. */
#define CAM_CTRL_PATH 0  /* derived name */
#define CAM_CTRL_EVENT 1 /* derived name */
#define CAM_CTRL_PEEP 2  /* derived name */
#define CAM_CTRL_FREE 3  /* derived name */

sceVu0FVECTOR *GetCameraPos(void);
sceVu0FVECTOR *GetCameraAng(void);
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
