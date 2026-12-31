/*
 * PtclMng.h
 *
 * The particles: their emitters, their motion and their drawing. The image does not name its headers: this one's name is
 * derived from the source it declares for (PtclMng.c).
 */
#ifndef SEIMEI_PTCLMNG_H
#define SEIMEI_PTCLMNG_H

struct _mdlmng;

struct PTCL_PB_ST_ {
    float matrix[4][4];      /* 0 */
    float (*p_matrix)[4][4]; /* 64 */
    unsigned short id;       /* 68 */
    unsigned char ptcl_num;  /* 70 */
    unsigned char dmy;       /* 71 */
};

struct PTCL_DESC_ST_;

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
