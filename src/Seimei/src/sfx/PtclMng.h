/*
 * PtclMng.h
 *
 * The particles: their emitters, their motion and their drawing. The image does not name its headers: this one's name is
 * derived from the source it declares for (PtclMng.c).
 */
#ifndef SEIMEI_PTCLMNG_H
#define SEIMEI_PTCLMNG_H

#include "sce/libvu0.h"

struct _mdlmng;

struct PTCL_PB_ST_ {
    float matrix[4][4];      /* 0 */
    float (*p_matrix)[4][4]; /* 64 */
    unsigned short id;       /* 68 */
    unsigned char ptcl_num;  /* 70 */
    unsigned char dmy;       /* 71 */
};

/* What an emitter is created from. */
struct PTCL_DESC_ST_ {
    sceVu0FMATRIX mRot;      /* 0 */
    sceVu0FVECTOR loc;       /* 64 */
    sceVu0FVECTOR ang;       /* 80 */
    sceVu0FVECTOR scale;     /* 96 */
    float (*p_matrix)[4][4]; /* 112 */
    int prev_ptcl;           /* 116 */
    short life_time;         /* 120 */
    unsigned short ptcl_num; /* 122 */
    unsigned short prog_no;  /* 124 */

    struct {
        unsigned short disable_draw_scr : 1;
        unsigned short disable_draw_map : 1;
        unsigned short disable_act_scr : 1;
        unsigned short disable_act_map : 1;
        unsigned short unused : 12;
    } flag; /* 126 */

    unsigned short sfx_sttdata_idx; /* 128 */
};

void PtclMng_EnableMillorMode(int bEnable_);
void PtclMng_InitDebug(void *p_param_buf, int emtr_max, int ptcl_max, int allocate, int num_file_);
int PtclMng_SfxCreate(struct PTCL_DESC_ST_ *dsc);
int PtclMng_SfxFreeAll(int hPtcl_);
int PtclMng_UpdateHandle(int sfxh);
void PtclMng_DrawSinglePtcl(void *pPtcl_);
struct PTCL_PB_ST_ *PtclMng_SfxSeekFirst(void);
struct PTCL_PB_ST_ *PtclMng_SfxSeekNext(void);
void PtclMng_Action(float sec_);
void PtclMng_DrawSingleEmitter(void *pData_);
void PtclMng_Draw(void *pData_);
int PtclMng_EnableDraw(int hEmtr_, int bDraw_, unsigned short ctrl_);
int PtclMng_EnableAction(int hEmtr_, int bEnable_, unsigned short ctrl_);

#endif /* SEIMEI_PTCLMNG_H */
