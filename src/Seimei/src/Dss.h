/*
 * Dss.h (header name derived: the image names only Dss.c)
 *
 * The motion scripts: attacks, sounds, effects and flags set off by the frames of an animation.
 */
#ifndef SEIMEI_DSS_H
#define SEIMEI_DSS_H

#include "Model.h"

/* The animation a model's script is at. */
typedef struct {
    struct _mdlmng *lpMdl;  /* 0 */
    float nowFrame;         /* 4 */
    float prvFrame;         /* 8 */
    unsigned int nowAnimID; /* 12 */
} DSS_PLAY;                 /* derived name */

/* The file: a head, a table of animations, and for each a run of records. */
typedef struct {
    unsigned int version;      /* 0 */
    unsigned int anim_tablen;  /* 4 */
    unsigned char filename[8]; /* 8 */
} DSS_HEAD;                    /* derived name */

typedef struct {
    unsigned short animID;      /* 0 */
    unsigned short data_num;    /* 2 */
    unsigned short data_offset; /* 4 */
    unsigned short unused;      /* 6 */
} DSS_ANIM;                     /* derived name */

typedef struct {
    unsigned char kind;      /* 0 */
    unsigned char unused[3]; /* 1 */
    unsigned short frame;    /* 4 */
    unsigned short framen;   /* 6 */
} DSS_DATA;                  /* derived name */

/* The kinds of record that follow a DSS_DATA. */
#define DSS_KIND_DMG 1 /* derived name */
#define DSS_KIND_SFX 2 /* derived name */
#define DSS_KIND_SND 3 /* derived name */
#define DSS_KIND_FLG 4 /* derived name */

typedef struct {
    unsigned short dmyID;      /* 0 */
    unsigned short unused0[6]; /* 2 */
    unsigned short r;          /* 14 */
    unsigned short unused1[8]; /* 16 */
} DSS_DMG;                     /* derived name */

typedef struct {
    short random;         /* 0 */
    short random_pitch;   /* 2 */
    short random_vol;     /* 4 */
    short unused1[1];     /* 6 */
    short range;          /* 8 */
    short vol;            /* 10 */
    unsigned short index; /* 12 */
    short pitch;          /* 14 */
    short unused2[8];     /* 16 */
} DSS_SND;                /* derived name */

typedef struct {
    unsigned short dmyID;      /* 0 */
    unsigned short unused0[6]; /* 2 */
    short sfxID;               /* 14 */
    unsigned char nrmIgnore;   /* 16 */
    unsigned char noAttach;    /* 17 */
    short unused2[7];          /* 18 */
} DSS_SFX;                     /* derived name */

typedef struct {
    unsigned short objID;  /* 0 */
    short vx;              /* 2 */
    short vy;              /* 4 */
    short vz;              /* 6 */
    short ax;              /* 8 */
    short ay;              /* 10 */
    short az;              /* 12 */
    unsigned short flagID; /* 14 */
    short value[8];        /* 16 */
} DSS_FLG;                 /* derived name */

void DssInit(void);
void FreeDss(struct _mdlmng *lpMdlMng);
DSS_PLAY *SetDss(struct _mdlmng *lpMdlMng);
void DssPlay(struct _mdlmng *lpMdlMng);
void DssPlay4Init(struct _mdlmng *lpMdlMng);

/* Of sfx/Sfx.c, declared here because Sfx.h gives SFX_Delete without its second, unused,
   parameter, which Ene.h declares. */
struct SFX_ADD_CREATE_DATA_ {
    struct _mdlmng *pCreater; /* 0 */
};

int SFX_IsBloodPool(unsigned short sfx_idx_);
int SFX_Create_OnDir_Dmg2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                          unsigned char dmg_id_, unsigned char atk_no_,
                          struct SFX_ADD_CREATE_DATA_ *pAddData_);
int SFX_Create_OnDir_Attach2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                             struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                             unsigned char dmg_id_, unsigned char atk_no_,
                             struct SFX_ADD_CREATE_DATA_ *pAddData_);

#endif /* SEIMEI_DSS_H */
