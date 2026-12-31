#include "PtclMng.h"
#include "../Camera.h"
#include "../DrawMng.h"
#include "../DrawOT.h"
#include "../MathUtil.h"
#include "../Memory.h"
#include "../Tex.h"
#include "Sfx.h"
#include "SfxCommon.h"
#include "SfxDraw.h"
#include "SfxFileIO.h"
#include "SfxFlicker.h"
#include "SfxFog.h"
#include "SfxFormat.h"
#include "SfxMatrix.h"
#include "SfxModel.h"
#include "SfxTracer.h"
#include "sce/libpkt.h"
#include "sce/math.h"
#include "sce/stdio.h"
#include "sce/string.h"

/* derived names, to the end of the macros */
#define SFX_PI 3.1415927f
#define ANGLE_PI 3.14159f
#define LIFE_ENDLESS 0x7FFFFFFF
#define PROG_NUM 12
#define PTCL_NUM_MAX 256
#define TEX_NUM 255
#define MODEL_NONE 0xFFFF

#define PROG_DEFAULT 1 /* derived name */
#define PROG_MODEL2 11 /* derived name */

#define SEQ_FLOAT 6  /* derived name */
#define SEQ_U_CHAR 1 /* derived name */

#define DEG_TO_RAD(deg) (0.01745f * (float)(deg))      /* derived name */
#define TURN_TO_RAD(turn) 2.0f * SFX_PI *(float)(turn) /* derived name */
#define SEQ_KEY(p_sfx, no)                                                                         \
    ((struct SeqQmdVecIPHeadSt *)(p_sfx)->p_seq_param[no].pKeyTop) /* derived name */
#define FUNC_TABLE(prog_no)                                                                        \
    s_FuncTable[s_mngp->p_param_table[prog_no]->ProgramId] /* derived name */

#define NORMALIZE_ANGLE(ang) /* derived name */                                                    \
    (((ang) + SFX_PI >= 0.0f)                                                                      \
         ? (ang) - (2.0f * SFX_PI) * (float)(int)(((ang) + SFX_PI) / (2.0f * SFX_PI))              \
         : (2.0f * SFX_PI) +                                                                       \
               ((ang) - (2.0f * SFX_PI) * (float)(int)(((ang) + SFX_PI) / (2.0f * SFX_PI))))

#define INTO_ANGLE_VECTOR(ang) /* derived name */                                                  \
    {                                                                                              \
        (ang)[0] = IntoAngle((ang)[0]);                                                            \
        (ang)[1] = IntoAngle((ang)[1]);                                                            \
        (ang)[2] = IntoAngle((ang)[2]);                                                            \
    }

#define SFX_ADD_SCALED(dst, base, vec, scale) /* derived name */                                   \
    {                                                                                              \
        sceVu0FVECTOR vt;                                                                          \
        sceVu0ScaleVector(vt, vec, scale);                                                         \
        sceVu0AddVector(dst, vt, base);                                                            \
    }

#define SFX_SET_MATRIX(m, v0, v1, v2, v3) /* derived name */                                       \
    {                                                                                              \
        sceVu0CopyVector((m)[0], v0);                                                              \
        sceVu0CopyVector((m)[1], v1);                                                              \
        sceVu0CopyVector((m)[2], v2);                                                              \
        sceVu0CopyVector((m)[3], v3);                                                              \
    }

#define SFX_SCALE_MATRIX(m, scl) /* derived name */                                                \
    {                                                                                              \
        sceVu0ScaleVector((m)[0], VX, (scl)[0]);                                                   \
        sceVu0ScaleVector((m)[1], VY, (scl)[1]);                                                   \
        sceVu0ScaleVector((m)[2], VZ, (scl)[2]);                                                   \
        sceVu0CopyVector((m)[3], VW);                                                              \
    }

#define RGBA_FLOAT(col) /* derived name */                                                         \
    (((unsigned int)(128.0f * (col)[0]) << 24) + ((unsigned int)(128.0f * (col)[1]) << 16) +       \
     ((unsigned int)(128.0f * (col)[2]) << 8) + (unsigned int)(128.0f * (col)[3]))

struct PTCL_DATA_ST_ {
    sceVu0FMATRIX mRot;              /* 0 */
    sceVu0FVECTOR loc;               /* 64 */
    sceVu0FVECTOR ang;               /* 80 */
    sceVu0FVECTOR scale;             /* 96 */
    sceVu0FVECTOR rgba;              /* 112 */
    sceVu0FVECTOR n_speed;           /* 128 */
    float add_uv[2];                 /* 144 */
    float dmy;                       /* 152 */
    char rand[4];                    /* 156 */
    unsigned int lifecnt;            /* 160 */
    unsigned int cnt;                /* 164 */
    struct PTCL_DATA_ST_ *p_sibling; /* 168 */
    struct PTCL_EMTR_ST_ *pEmitter;  /* 172 */
    unsigned char extra_data[32];    /* 176 */
    sceVu0FVECTOR qtn;               /* 208 */
};

struct PTCL_EMTR_ST_ {
    sceVu0FMATRIX matrix;                  /* 0 */
    sceVu0FMATRIX *p_matrix;               /* 64 */
    unsigned short prog_no;                /* 68 */
    unsigned char ptcl_num;                /* 70 */
    unsigned char dmy;                     /* 71 */
    struct PTCL_DATA_ST_ *p_ptcl_top;      /* 72 */
    struct SfxFixParamSt *p_fix_param;     /* 76 */
    struct SfxSeqParamSt *p_seq_param;     /* 80 */
    struct PTCL_EMTR_ST_ *p_prev;          /* 84 */
    struct PTCL_EMTR_ST_ *p_next;          /* 88 */
    struct PTCL_EMTR_ST_ *p_relation_prev; /* 92 */
    struct PTCL_EMTR_ST_ *p_relation_next; /* 96 */
    unsigned int lifecnt;                  /* 100 */
    unsigned int cnt;                      /* 104 */

    struct {
        unsigned short disable_draw : 1;
        unsigned short disable_draw_by_map : 1;
        unsigned short disable_act : 1;
        unsigned short disable_act_by_map : 1;
        unsigned short draw_stage : 4;
        unsigned short unused : 8;
    } bit_flag; /* 108 */

    unsigned short sfx_sttdata_idx; /* 110 */
    unsigned short cframe;          /* 112 */
    unsigned char dmy2[14];         /* 114 */
    unsigned char extra_data[32];   /* 128 */
};

typedef union {
    unsigned int val;

    struct {
        unsigned int cframe : 20;
        unsigned int phase : 12;
    } b;
} PTCL_EMTR_STATE; /* derived name */

typedef struct {
    int sfx_max;                           /* 0 */
    PTCL_EMTR_STATE *p_emtr_state;         /* 4 */
    struct PTCL_EMTR_ST_ *p_emtr_buff;     /* 8 */
    struct PTCL_EMTR_ST_ **p_emtr_link;    /* 12 */
    struct SfxObjHeaderSt **p_param_table; /* 16 */
    char *p_param_buf;                     /* 20 */
    int frame_cnt;                         /* 24 */
    int cur_seek_sfx;                      /* 28 */
    int act_sfx_cnt;                       /* 32 */
    int param_max;                         /* 36 */
    int handle;                            /* 40 */
    int dmy2;                              /* 44 */

    struct {
        struct PTCL_DATA_ST_ *p_free;   /* 0 */
        struct PTCL_DATA_ST_ *buff_top; /* 4 */
        short num;                      /* 8 */
        short num_max;                  /* 10 */
    } ptcl_data;                        /* 48 */

    struct {
        char bMillorMode : 1;
        char dmy : 7;
    } flags; /* 60 */

    char dmy[3];                         /* 61 */
} PTCL_MNG __attribute__((aligned(16))); /* derived name: s_mngp stands on 16 in all five images */

struct PTCL_FUNCTABLE_ST_ {
    void (*init)(struct PTCL_EMTR_ST_ *, struct PTCL_DESC_ST_ *, struct SfxObjHeaderSt *); /* 0 */
    void (*act)(struct PTCL_EMTR_ST_ *, float);                                            /* 4 */
    void (*draw)(struct PTCL_EMTR_ST_ *);                                                  /* 8 */
    void (*ptcl_draw)(struct PTCL_EMTR_ST_ *);                                             /* 12 */
    void (*ptcl_end)(struct PTCL_EMTR_ST_ *);                                              /* 16 */
};

static struct PTCL_DATA_ST_ *_AllocPtcl(int num);
static int _SfxFreeIndex(int index);
static void _DeleteRelation(struct PTCL_EMTR_ST_ *p_sfx);

static void __SFX_InitDefault(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                              struct SfxObjHeaderSt *p_param);
static void __SFX_ActDefault(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void _SetMdlParamToMdlMng(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_EndPtclDefault(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitSprite(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                             struct SfxObjHeaderSt *p_param);
static void __SFX_ActSprite(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawSprite(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclSprite(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitSprite2(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                              struct SfxObjHeaderSt *p_param);
static void __SFX_ActSprite2(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawSprite2(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclSprite2(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitDistortion(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                 struct SfxObjHeaderSt *p_param);
static void __SFX_ActDistortion(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawDistortion(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_EndPtclDistortion(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_DrawPtclDistortion(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitTracer(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                             struct SfxObjHeaderSt *p_param);
static void __SFX_ActTracer(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_EndPtclTracer(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitConnectedSprite(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                      struct SfxObjHeaderSt *p_param);
static void __SFX_ActConnectedSprite(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawConnectedSprite(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclConnectedSprite(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_EndPtclConnectedSprite(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitAnimSprite(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                 struct SfxObjHeaderSt *p_param);
static void __SFX_ActAnimSprite(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawAnimSprite(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclAnimSprite(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitAnimSprite2(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                  struct SfxObjHeaderSt *p_param);
static void __SFX_ActAnimSprite2(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawAnimSprite2(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclAnimSprite2(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitFireFly(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                              struct SfxObjHeaderSt *p_param);
static void __SFX_ActFireFly(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawFireFly(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclFireFly(struct PTCL_DATA_ST_ *pPtcl_);
static void _SubFunc_Plume_Move(struct PTCL_DATA_ST_ *p_ptcl, float dt_);
static void __SFX_InitPlume(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                            struct SfxObjHeaderSt *p_param);
static void __SFX_ActPlume(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void __SFX_DrawPlume(struct PTCL_EMTR_ST_ *p_sfx);
static void __SFX_DrawPtclPlume(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_EndPtclPlume(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_InitModel2(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                             struct SfxObjHeaderSt *p_param);
static void __SFX_ActModel2(struct PTCL_EMTR_ST_ *p_sfx, float dt_);
static void _Model2_SetMdlParamToMdlMng(struct PTCL_DATA_ST_ *pPtcl_);
static void __SFX_EndPtclModel2(struct PTCL_DATA_ST_ *pPtcl_);

static PTCL_MNG s_mng;
static PTCL_MNG *s_mngp = NULL;
static TEX_MNG *s_aTexMng[TEX_NUM];

#define PTCL_FUNC(func) ((void (*)(struct PTCL_EMTR_ST_ *))(func)) /* derived name */

static struct PTCL_FUNCTABLE_ST_ s_FuncTable[PROG_NUM] = {
    {NULL, NULL, NULL, NULL, NULL},
    {__SFX_InitDefault, __SFX_ActDefault, NULL, NULL, PTCL_FUNC(__SFX_EndPtclDefault)},
    {__SFX_InitSprite, __SFX_ActSprite, __SFX_DrawSprite, PTCL_FUNC(__SFX_DrawPtclSprite), NULL},
    {__SFX_InitDistortion, __SFX_ActDistortion, __SFX_DrawDistortion,
     PTCL_FUNC(__SFX_DrawPtclDistortion), PTCL_FUNC(__SFX_EndPtclDistortion)},
    {__SFX_InitTracer, __SFX_ActTracer, NULL, NULL, PTCL_FUNC(__SFX_EndPtclTracer)},
    {__SFX_InitConnectedSprite, __SFX_ActConnectedSprite, __SFX_DrawConnectedSprite,
     PTCL_FUNC(__SFX_DrawPtclConnectedSprite), PTCL_FUNC(__SFX_EndPtclConnectedSprite)},
    {__SFX_InitSprite2, __SFX_ActSprite2, __SFX_DrawSprite2, PTCL_FUNC(__SFX_DrawPtclSprite2),
     NULL},
    {__SFX_InitAnimSprite, __SFX_ActAnimSprite, __SFX_DrawAnimSprite,
     PTCL_FUNC(__SFX_DrawPtclAnimSprite), NULL},
    {__SFX_InitAnimSprite2, __SFX_ActAnimSprite2, __SFX_DrawAnimSprite2,
     PTCL_FUNC(__SFX_DrawPtclAnimSprite2), NULL},
    {__SFX_InitFireFly, __SFX_ActFireFly, __SFX_DrawFireFly, PTCL_FUNC(__SFX_DrawPtclFireFly),
     NULL},
    {__SFX_InitPlume, __SFX_ActPlume, __SFX_DrawPlume, PTCL_FUNC(__SFX_DrawPtclPlume),
     PTCL_FUNC(__SFX_EndPtclPlume)},
    {__SFX_InitModel2, __SFX_ActModel2, NULL, NULL, PTCL_FUNC(__SFX_EndPtclModel2)},
};

static float Rand01(void);
static float RandSpread(float w);
static float RAND_RANGE(float *range);
static float RandMax(float max);
static float RandRange(float *range);
static int IsAngleOver(float rad);
static float IntoAngle(float rad);
static void MakeMatrixScale(sceVu0FMATRIX mrx, float *scale);
static float CutToUV(unsigned short cut, unsigned short div);
static void MakeMatrixPYR(sceVu0FMATRIX mrx, float *ang);
static void MakeMatrixPYRT(sceVu0FMATRIX mrx, float *ang, float *loc);
static int CountPtcl(struct PTCL_EMTR_ST_ *p_top);
static struct PTCL_EMTR_ST_ *NextRelation(struct PTCL_EMTR_ST_ *p_sfx);
static struct PTCL_EMTR_ST_ *SeekPtclEmitter(struct PTCL_EMTR_ST_ *p_emtr);
static void FreePtcl(struct PTCL_DATA_ST_ *p_ptcl);
static int FindFreeEmitter(void);
static int AllocEmitter(void);
static int GetIndex(struct PTCL_EMTR_ST_ *p_sfx);
static int MakeHandle(int index, int cframe);
static int GetHandle(struct PTCL_EMTR_ST_ *p_sfx);
static void AddRelation(struct PTCL_EMTR_ST_ *p_sfx);
static int SeekEmitter(int index);
static int IsProg96To100(unsigned short prog_no);
static int IsProgInFog(unsigned short prog_no);
static int IsHiddenInFog(unsigned short prog_no);

/* derived name: 0 to 1 */
static float Rand01(void)
{
    return 1.0f / 65535.0f * (SfxCalc_RandU32() & 0xFFFF);
}

/* derived name */
static float RandSpread(float w)
{
    return w * (Rand01() - 0.5f);
}

/* derived name */
static float RAND_RANGE(float *range)
{
    return range[0] + range[1] * (Rand01() - 0.5f);
}

/* derived name */
static float RandMax(float max)
{
    return max * Rand01();
}
/* derived name: a value in a range, or its middle where it has no width */
static float RandRange(float *range)
{
    if (0.0f < range[1])
        return range[0] + range[1] * (Rand01() - 0.5f);
    return range[0];
}
/* derived name */
static int IsAngleOver(float rad)
{
    return rad < -ANGLE_PI || ANGLE_PI < rad;
}
/* derived name */
static float IntoAngle(float rad)
{
    if (IsAngleOver(rad))
        return SfxCalc_IntoAngle_0_2PI(rad) - 2.0f * ANGLE_PI;
    return rad;
}
void PtclMng_EnableMillorMode(int bEnable_)
{ s_mng.flags.bMillorMode = bEnable_; }











void PtclMng_InitDebug(void *p_param_buf, int emtr_max, int ptcl_max, int allocate, int num_file_)
{ struct PTCL_DATA_ST_ *prev_handle; struct PTCL_DATA_ST_ *handle; int ii;
    s_mngp = &s_mng;
    if (allocate) memset(s_mngp, 0, sizeof(PTCL_MNG));

    s_mngp->frame_cnt = 1;
    s_mngp->sfx_max = emtr_max;



    if (allocate) s_mngp->p_emtr_state = MemAllocAlign(emtr_max * sizeof(PTCL_EMTR_STATE), 16);
    memset(s_mngp->p_emtr_state, 0, emtr_max * sizeof(PTCL_EMTR_STATE));


    if (allocate) s_mngp->p_emtr_buff = MemAllocAlign(emtr_max * sizeof(struct PTCL_EMTR_ST_), 16);
    memset(s_mngp->p_emtr_buff, 0, emtr_max * sizeof(struct PTCL_EMTR_ST_));


    if (allocate) s_mngp->ptcl_data.buff_top = MemAllocAlign(ptcl_max * sizeof(struct PTCL_DATA_ST_), 16);
    memset(s_mngp->ptcl_data.buff_top, 0, ptcl_max * sizeof(struct PTCL_DATA_ST_));

    s_mngp->ptcl_data.num = 0;
    s_mngp->ptcl_data.num_max = ptcl_max;
    s_mngp->ptcl_data.p_free = s_mngp->ptcl_data.buff_top;


    prev_handle = s_mngp->ptcl_data.p_free;



    for (ii = 1, handle = prev_handle + 1; ii < s_mngp->ptcl_data.num_max; ii++)
    {
        prev_handle->p_sibling = handle;
        prev_handle = handle;
        handle++; }
    prev_handle->p_sibling = NULL;



    if (allocate)
    {
        s_mngp->p_param_table = MemAllocAlign(0x10000, 16);
        memset(s_mngp->p_param_table, 0, 4096);
    }
    s_mngp->p_param_buf = p_param_buf;
    s_mngp->param_max = SFX_DataRemap(s_mngp->p_param_buf, s_mngp->p_param_table, num_file_);


    if (allocate) s_mngp->p_emtr_link = MemAllocAlign(4096, 16);
    memset(s_mngp->p_emtr_link, 0, 4096);
    {
        int i;
        char szTexFilename[32];

        for (i = 0; i < TEX_NUM; i++)
        {

            sprintf(szTexFilename, "sfxt%03d.tm2", i);



            s_aTexMng[i] = GetTexMngByName(SfxFIO_GetTextureFile_Data(), szTexFilename);

        }
    }
}








int PtclMng_SfxCreate(struct PTCL_DESC_ST_ *dsc)
{
    int handle = -1;
    struct PTCL_EMTR_ST_ *p_sfx;
    int index; /* derived name */
    if (s_mngp->param_max < dsc->prog_no) return -1;







    /* The emitters of one program hold 256 particles at most: the oldest ones go. */
    if (PTCL_NUM_MAX < CountPtcl(s_mngp->p_emtr_link[dsc->prog_no]) + dsc->ptcl_num)
    {
        int num;
        struct PTCL_EMTR_ST_ *p_emtr;
        struct PTCL_DATA_ST_ *p_ptcl;
        struct PTCL_DATA_ST_ *p_ptcl_top = NULL;

        SFXDBG_SET_MSG(0, "thin out ptcl", 447);

        p_emtr = SeekPtclEmitter(s_mngp->p_emtr_link[dsc->prog_no]);
        p_ptcl = p_emtr->p_ptcl_top;
        num = CountPtcl(s_mngp->p_emtr_link[dsc->prog_no]) + dsc->ptcl_num - PTCL_NUM_MAX;

        while (num)
        {
            struct PTCL_DATA_ST_ *p_ptcl_del;


            if (!p_ptcl)
            {
                p_emtr->p_ptcl_top = NULL;
                p_emtr->ptcl_num = 0;
                p_emtr = p_emtr->p_relation_next;
                p_ptcl = p_emtr->p_ptcl_top;

                continue;
            }

            p_ptcl_del = p_ptcl;
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            p_emtr->ptcl_num--;

            p_ptcl_top = p_ptcl;
            num--;
        }
        p_emtr->p_ptcl_top = p_ptcl_top;
    }


    index = AllocEmitter();
    if (index < 0) return -1;


    handle = (index & 0xFFF) | (s_mngp->p_emtr_state[index].b.cframe << 12);



    p_sfx = &s_mngp->p_emtr_buff[index];
    memset(p_sfx, 0, sizeof(struct PTCL_EMTR_ST_));
    p_sfx->prog_no = dsc->prog_no;




    p_sfx->bit_flag.draw_stage = 1;
    p_sfx->bit_flag.disable_draw = dsc->flag.disable_draw_scr;
    p_sfx->bit_flag.disable_draw_by_map = dsc->flag.disable_draw_map;
    p_sfx->bit_flag.disable_act = dsc->flag.disable_act_scr;
    p_sfx->bit_flag.disable_act_by_map = dsc->flag.disable_act_map;
    p_sfx->sfx_sttdata_idx = dsc->sfx_sttdata_idx;




    if (p_sfx->prog_no <= s_mngp->param_max && s_mngp->p_param_table[p_sfx->prog_no])
    {


        if (FUNC_TABLE(p_sfx->prog_no).init)
        {

            FUNC_TABLE(p_sfx->prog_no).init(p_sfx, dsc, s_mngp->p_param_table[p_sfx->prog_no]);


            if (dsc->prev_ptcl != -1)
            {
                int prev_index = dsc->prev_ptcl & 0xFFF;


                struct PTCL_EMTR_ST_ *p_sfx_prev = &s_mngp->p_emtr_buff[prev_index];

                if (((dsc->prev_ptcl >> 12) & 0xFFFFF) == s_mngp->p_emtr_state[prev_index].b.cframe)
                {
                    while (p_sfx_prev->p_next)
                    {
                        p_sfx_prev = p_sfx_prev->p_next;
                    }
                    p_sfx_prev->p_next = p_sfx;
                    p_sfx->p_prev = p_sfx_prev;
                }
            }

            AddRelation(p_sfx);

            return handle;
        }
    }


    if (handle != -1)
    {
        PtclMng_SfxFreeAll(handle);
    }

    return -1;
}








int PtclMng_SfxFreeAll(int hPtcl_)
{ int index;
    struct PTCL_EMTR_ST_ *p_sfx;
    struct PTCL_EMTR_ST_ *p_sfx_next;
    int *p_sfx_del;
    if (hPtcl_ == -1) return -1;




    index = hPtcl_ & 0xFFF;




    p_sfx = &s_mngp->p_emtr_buff[index];
    if (((hPtcl_ >> 12) & 0xFFFFF) != s_mngp->p_emtr_state[index].b.cframe) return 0;


    p_sfx_next = p_sfx->p_next;
    while (p_sfx_next)
    {


        p_sfx_del = (int *)p_sfx_next;
        p_sfx_next = p_sfx_next->p_next;
        if (_SfxFreeIndex(GetIndex((struct PTCL_EMTR_ST_ *)p_sfx_del)))
            break; }


    return _SfxFreeIndex(GetIndex(p_sfx));

}
/* derived name */
static void FreePtcl(struct PTCL_DATA_ST_ *p_ptcl)
{
    int type = s_mngp->p_param_table[p_ptcl->pEmitter->prog_no]->ProgramId;
    if (s_FuncTable[type].ptcl_end)
    {
        s_FuncTable[type].ptcl_end((struct PTCL_EMTR_ST_ *)p_ptcl);
    }
    memset(p_ptcl, 0, sizeof(struct PTCL_DATA_ST_));
    p_ptcl->p_sibling = s_mngp->ptcl_data.p_free;
    s_mngp->ptcl_data.p_free = p_ptcl;
    s_mngp->ptcl_data.num--;
}




















static int _SfxFreeIndex(int index)
{ unsigned char i; struct PTCL_EMTR_ST_ *p_sfx;
    PTCL_EMTR_STATE *p_ss;
    struct PTCL_DATA_ST_ *p_ptcl;
    struct PTCL_DATA_ST_ *p_ptcl_del;
    if (index < 0 || s_mngp->sfx_max < index) return -1;





    p_sfx = &s_mngp->p_emtr_buff[index];
    p_ss = &s_mngp->p_emtr_state[index];
    p_ptcl = p_sfx->p_ptcl_top;


    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        p_ptcl_del = p_ptcl;
        p_ptcl = p_ptcl->p_sibling;
        FreePtcl(p_ptcl_del);
    }


    if (p_sfx->p_prev) p_sfx->p_prev->p_next = p_sfx->p_next;
    if (p_sfx->p_next) p_sfx->p_next->p_prev = p_sfx->p_prev;


    memset(p_sfx, 0, sizeof(struct PTCL_EMTR_ST_));
    p_ss->val = 0;


    _DeleteRelation(p_sfx);

    return 0;

}








int PtclMng_UpdateHandle(int sfxh)
{
    int index = sfxh & 0xFFF;
    int cframe = (sfxh >> 12) & 0xFFFFF;
    struct PTCL_EMTR_ST_ *p_sfx;





    if (sfxh == -1) return -1;


    p_sfx = &s_mngp->p_emtr_buff[index];

    if (cframe != s_mngp->p_emtr_state[index].b.cframe) return -1;

    while (p_sfx->lifecnt == 0)
    {
        p_sfx = p_sfx->p_next;
        if (!p_sfx) return -1;
    }


    sfxh = GetHandle(p_sfx);
    if (sfxh == -1) return -1;

    return sfxh;
}







void PtclMng_DrawSinglePtcl(void *pPtcl_)
{
    struct PTCL_DATA_ST_ *pPtcl = (struct PTCL_DATA_ST_ *)pPtcl_;

    if (FUNC_TABLE(pPtcl->pEmitter->prog_no).ptcl_draw)
    {
        FUNC_TABLE(pPtcl->pEmitter->prog_no).ptcl_draw((struct PTCL_EMTR_ST_ *)pPtcl);
    }
}
/* derived name: puts an emitter at the end of its program's list */
static void AddRelation(struct PTCL_EMTR_ST_ *p_sfx)
{
    struct PTCL_EMTR_ST_ *p_last;
    struct PTCL_EMTR_ST_ *p_next;
    if (!s_mngp->p_emtr_link[p_sfx->prog_no])
    {
        s_mngp->p_emtr_link[p_sfx->prog_no] = p_sfx;
        p_sfx->p_relation_prev = NULL;
        p_sfx->p_relation_next = NULL;
    }
    else
    {
        p_last = s_mngp->p_emtr_link[p_sfx->prog_no];
        p_next = p_last->p_relation_next;
        while (p_next)
        {
            p_last = p_next;
            p_next = p_next->p_relation_next;
        }
        p_last->p_relation_next = p_sfx;
        p_sfx->p_relation_prev = p_last;
        p_sfx->p_relation_next = NULL;
    }
}












static void _DeleteRelation(struct PTCL_EMTR_ST_ *p_sfx)
{
    struct PTCL_EMTR_ST_ *p_prev;
    struct PTCL_EMTR_ST_ *p_next; /* derived name */



    if (!s_mngp->p_emtr_link[p_sfx->prog_no])
        return;


    if (s_mngp->p_emtr_link[p_sfx->prog_no] == p_sfx)
    {
        s_mngp->p_emtr_link[p_sfx->prog_no] = NULL;
        return;
    }

    p_prev = s_mngp->p_emtr_link[p_sfx->prog_no];


    while (p_prev->p_relation_next != p_sfx)
    {
        p_prev = p_prev->p_relation_next;
        if (!p_prev)



            break;
    }
    p_next = NextRelation(p_sfx);

    if (p_prev) p_prev->p_relation_next = p_next;
    if (p_next) p_next->p_relation_prev = p_sfx->p_relation_prev;

}
/* derived name */
static int GetHandle(struct PTCL_EMTR_ST_ *p_sfx)
{
    int index;
    if (!p_sfx)
        return -1;
    index =
        ((unsigned int)p_sfx - (unsigned int)s_mngp->p_emtr_buff) / sizeof(struct PTCL_EMTR_ST_);
    return MakeHandle(index, s_mngp->p_emtr_state[index].b.cframe);
}
/* derived name: the next emitter in use, from a place in the buffer */
static int SeekEmitter(int index)
{
    int i;
    int num = s_mngp->sfx_max;
    for (i = index; i < num; i++)
    {
        if (s_mngp->p_emtr_state[i].val != 0)
            break;
    }
    return i == num ? -1 : i;
}
/* derived name */
static struct PTCL_EMTR_ST_ *NextRelation(struct PTCL_EMTR_ST_ *p_sfx)
{
    return p_sfx->p_relation_next;
}































struct PTCL_PB_ST_ *PtclMng_SfxSeekFirst(void)
{
    int index; /* derived name */




    index = SeekEmitter(0);


    if (0 <= (s_mngp->cur_seek_sfx = index))
    {
        return (struct PTCL_PB_ST_ *)&s_mngp->p_emtr_buff[index];
    }


    return NULL;

}







struct PTCL_PB_ST_ *PtclMng_SfxSeekNext(void)
{
    int index; /* derived name */




    if (s_mngp->cur_seek_sfx < 0) return NULL;
    if (s_mngp->sfx_max <= s_mngp->cur_seek_sfx) return NULL;



    index = SeekEmitter(s_mngp->cur_seek_sfx + 1);


    if (0 <= (s_mngp->cur_seek_sfx = index))
    {
        return (struct PTCL_PB_ST_ *)&s_mngp->p_emtr_buff[index];
    }


    return NULL;

}







void PtclMng_Action(float sec_)
{
    struct PTCL_EMTR_ST_ *p_sfx;
    int i;




    int act_sfx_cnt = 0;


    p_sfx = s_mngp->p_emtr_buff;
    for (i = 0; i < s_mngp->sfx_max; i++, p_sfx++)
    {
        if (s_mngp->p_emtr_state[i].val == 1)
        {

            if (!p_sfx->bit_flag.disable_act && !p_sfx->bit_flag.disable_act_by_map)
            {




                if (p_sfx->lifecnt == 0)
                {
                    _SfxFreeIndex(i);
                    continue;
                }




                if (FUNC_TABLE(p_sfx->prog_no).act)
                {
                    FUNC_TABLE(p_sfx->prog_no).act(p_sfx, sec_);
                    p_sfx->cnt++;
                }



                if (p_sfx->lifecnt != LIFE_ENDLESS)
                {
                    p_sfx->lifecnt--;
                }

                act_sfx_cnt++; } }
    }

    s_mngp->act_sfx_cnt = act_sfx_cnt;
    s_mngp->frame_cnt++;
}

void PtclMng_DrawSingleEmitter(void *pData_)
{
    struct PTCL_EMTR_ST_ *p_sfx = (struct PTCL_EMTR_ST_ *)pData_;







    FUNC_TABLE(p_sfx->prog_no).draw(p_sfx);
}









void PtclMng_Draw(void *pData_)
{


    struct PTCL_EMTR_ST_ *p_sfx = (struct PTCL_EMTR_ST_ *)pData_;
    int type = s_mngp->p_param_table[p_sfx->prog_no]->ProgramId;
    sceVu0FVECTOR pos;
    struct PTCL_DATA_ST_ *p_ptcl;
    if (!p_sfx)
        return;

    if (p_sfx->bit_flag.disable_draw || p_sfx->bit_flag.disable_draw_by_map ||
        !s_FuncTable[type].draw)
    {

        return;
    }


    if (SfxFog_CheckActive() && IsHiddenInFog(p_sfx->prog_no))
        return;






    p_ptcl = p_sfx->p_ptcl_top;



    while (p_ptcl)
    {
        if (p_sfx->p_matrix)
        {
            sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, p_ptcl->loc);
            SetDrawOTSprite((SPRITE *)p_ptcl, pos, p_sfx->bit_flag.draw_stage);
        }
        else
        {
            SetDrawOTSprite((SPRITE *)p_ptcl, p_ptcl->loc, p_sfx->bit_flag.draw_stage);
        }


        p_ptcl = p_ptcl->p_sibling;
    }




























}

/* derived name */
static int GetIndex(struct PTCL_EMTR_ST_ *p_sfx)
{
    if (!p_sfx)
        return -1;
    return ((unsigned int)p_sfx - (unsigned int)s_mngp->p_emtr_buff) / sizeof(struct PTCL_EMTR_ST_);
}

/* derived name */
static int MakeHandle(int index, int cframe)
{
    return (cframe << 12) | (index & 0xFFF);
}

/* derived name: how many particles the emitters of a program hold */
static int CountPtcl(struct PTCL_EMTR_ST_ *p_top)
{
    int num = 0;
    struct PTCL_EMTR_ST_ *p_emtr;

    if (p_top)
    {
        for (p_emtr = p_top; p_emtr; p_emtr = p_emtr->p_relation_next)
        {
            num += p_emtr->ptcl_num;
        }
    }

    return num;
}

/* derived name: the first emitter of a program that holds particles */
static struct PTCL_EMTR_ST_ *SeekPtclEmitter(struct PTCL_EMTR_ST_ *p_emtr)
{
    while (p_emtr->ptcl_num == 0)
    {
        if (!p_emtr)
            break;
        p_emtr = p_emtr->p_relation_next;
    }

    return p_emtr;
}

/* derived name */
static int FindFreeEmitter(void)
{
    int i;
    PTCL_EMTR_STATE *p_state = s_mngp->p_emtr_state;

    for (i = 0; i < s_mngp->sfx_max; i++, p_state++)
    {
        if (p_state->val == 0)
            return i;
    }

    return -1;
}

/* derived name */
static int AllocEmitter(void)
{
    int index = FindFreeEmitter();

    if (index < 0)
        return -1;
    s_mngp->p_emtr_state[index].b.cframe = s_mngp->frame_cnt & 0xFFFFF;
    s_mngp->p_emtr_state[index].val = 1;

    return index;
}












































static struct PTCL_DATA_ST_ *_AllocPtcl(int num)
{
    struct PTCL_DATA_ST_ *p_data;
    struct PTCL_DATA_ST_ *p_head;
    int i;



































    if (s_mngp->ptcl_data.num_max <= s_mngp->ptcl_data.num) return NULL;
    if (num <= 0) return NULL;


    p_data = s_mngp->ptcl_data.p_free;
    p_head = p_data;


    if (p_data)
    {



        s_mngp->ptcl_data.num++;
        s_mngp->ptcl_data.p_free = s_mngp->ptcl_data.p_free->p_sibling;
        p_data->p_sibling = NULL;


        for (i = 1; i < num; i++)
        {
            struct PTCL_DATA_ST_ *p_alloc = s_mngp->ptcl_data.p_free;
            if (!p_alloc)
                break;
            s_mngp->ptcl_data.num++;
            s_mngp->ptcl_data.p_free = s_mngp->ptcl_data.p_free->p_sibling;
            p_data->p_sibling = p_alloc;

            p_alloc->p_sibling = NULL;
            p_data = p_alloc; }
    }




    return p_head;
}

struct SFX_FPARAM_DEF_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float vel[2];               /* 20 */
    float ang[3][2];            /* 28 */
    unsigned char dmy;          /* 52 */
    unsigned char h_div;        /* 53 */
    unsigned char v_div;        /* 54 */
    unsigned char anim_type;    /* 55 */
    float cut_or_s;             /* 56 */
    float t;                    /* 60 */
    unsigned char rot_ahead;    /* 64 */
    unsigned char f_scale_sync; /* 65 */
    unsigned short loop;        /* 66 */
    float z_offset;             /* 68 */
};

struct SFX_EXTDAT_DEF_ST_ {
    unsigned int frame_count; /* 0 */
    unsigned short model_id;  /* 4 */
};

/* derived name: reads a particle's size from the sequences of its emitter */
static void UpdateScale_Def(struct PTCL_DATA_ST_ *p_ptcl)
{
    struct PTCL_EMTR_ST_ *p_sfx = p_ptcl->pEmitter;
    struct SFX_FPARAM_DEF_ST_ *p_fix_param = (struct SFX_FPARAM_DEF_ST_ *)p_sfx->p_fix_param;
    float scl[3][2];

    SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), p_ptcl->cnt);
    if (p_fix_param->f_scale_sync)
    {
        p_ptcl->scale[0] = p_ptcl->scale[1] = p_ptcl->scale[2] =
            scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
    }
    else
    {
        SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 4), p_ptcl->cnt);
        SFX_GetSeqParam(scl[2], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 5), p_ptcl->cnt);
        p_ptcl->scale[0] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
        p_ptcl->scale[1] = scl[1][0] + scl[1][1] * (0.01f * p_ptcl->rand[1]);
        p_ptcl->scale[2] = scl[2][0] + scl[2][1] * (0.01f * p_ptcl->rand[2]);
    }
}

/* derived name: reads a particle's color from the sequences of its emitter */
static void UpdateColor_Def(struct PTCL_DATA_ST_ *p_ptcl)
{
    struct PTCL_EMTR_ST_ *p_sfx = p_ptcl->pEmitter;
    unsigned char col[4];

    SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 6), p_ptcl->cnt);
    p_ptcl->rgba[0] = col[0] / 128.0f;
    p_ptcl->rgba[1] = col[1] / 128.0f;
    p_ptcl->rgba[2] = col[2] / 128.0f;
    SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 7), p_ptcl->cnt);
    p_ptcl->rgba[3] = col[3] / 128.0f;
}

/* derived name */
static int IsDrawable(struct PTCL_EMTR_ST_ *p_sfx)
{
    return !(p_sfx->bit_flag.disable_draw || p_sfx->bit_flag.disable_draw_by_map);
}

/* derived name */
static void MakeMatrixScale(sceVu0FMATRIX mrx, float *scale)
{
    sceVu0UnitMatrix(mrx);
    mrx[0][0] = scale[0];
    mrx[1][1] = scale[1];
    mrx[2][2] = scale[2];
}

/* derived name: where a cut of an animated texture starts */
static float CutToUV(unsigned short cut, unsigned short div)
{
    return cut * (1.0f / div);
}

























static void __SFX_InitDefault(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                              struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_DEF_ST_ *p_fix_param;
    struct PTCL_DATA_ST_ *p_ptcl;
    unsigned char ii;


    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;



    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);

    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;
    else p_sfx->p_matrix = &MRX1;




    p_fix_param = (struct SFX_FPARAM_DEF_ST_ *)p_sfx->p_fix_param;
    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;

    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (ii = 0; ii < dsc->ptcl_num; ii++)
    {
        if (!p_ptcl)
            break;

        p_ptcl->pEmitter = p_sfx;


        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);


        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);


        {
            sceVu0FVECTOR spd = {0.0f, 0.0f, RandRange(p_fix_param->vel), 0.0f};
            sceVu0FMATRIX mRot;
            float ang[3]; /* derived name */

            ang[0] = RandRange(p_fix_param->ang[0]);
            ang[1] = RandRange(p_fix_param->ang[1]);
            ang[2] = RandRange(p_fix_param->ang[2]);
            SfxCalc_MakeMatrixFromPYR(mRot, DEG_TO_RAD(ang[0]), DEG_TO_RAD(ang[1]), DEG_TO_RAD(ang[2]));
            sceVu0ApplyMatrix(p_ptcl->n_speed, mRot, spd);

            p_ptcl->ang[0] = DEG_TO_RAD(ang[0]);
            p_ptcl->ang[1] = DEG_TO_RAD(ang[1]);
            p_ptcl->ang[2] = DEG_TO_RAD(ang[2]);
            p_ptcl->ang[3] = 1.0f;
            INTO_ANGLE_VECTOR(p_ptcl->ang);
        }


        switch (p_fix_param->rot_ahead)
        {
        case 0:
            break;
        case 1:
        case 2:
            p_ptcl->ang[0] = 0.0f;
            p_ptcl->ang[1] = 0.0f;
            p_ptcl->ang[2] = 0.0f;
            p_ptcl->ang[3] = 1.0f;

            break;
        }


        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);


        UpdateScale_Def(p_ptcl);


        UpdateColor_Def(p_ptcl);








        {
            struct SFX_EXTDAT_DEF_ST_ *p_ext_data = (struct SFX_EXTDAT_DEF_ST_ *)p_ptcl->extra_data;


            p_ext_data->model_id = SfxMdl_Alloc(p_fix_param->model_id, SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0));
            if (p_ext_data->model_id == MODEL_NONE) SFXDBG_SET_MSG(0, "3D\xD3\xC3\xDE\xD9\x8A\x84\x82\xE8\x93\x96\x82\xC4\x8E\xB8\x94s", 1454);

            SfxMdl_SetZOffset(p_ext_data->model_id, p_fix_param->z_offset);
        }



        if (!p_sfx->bit_flag.disable_draw)
        {
            _SetMdlParamToMdlMng(p_ptcl);
        }


        p_ptcl = p_ptcl->p_sibling;
    }
    p_sfx->ptcl_num = ii;

}







static void __SFX_ActDefault(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    struct SFX_FPARAM_DEF_ST_ *p_fix_param = (struct SFX_FPARAM_DEF_ST_ *)p_sfx->p_fix_param;
#ifdef VERSION_JPN
    struct SFX_EXTDAT_DEF_ST_ *p_ext_data = (struct SFX_EXTDAT_DEF_ST_ *)p_sfx->extra_data;
#endif
    unsigned char ii;


    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;
    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;




    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;
#ifndef VERSION_JPN
        struct SFX_EXTDAT_DEF_ST_ *p_ext_data = (struct SFX_EXTDAT_DEF_ST_ *)p_ptcl->extra_data;

#endif

        if (p_ptcl->lifecnt == 0)
        {
            struct PTCL_DATA_ST_ *p_ptcl_del = p_ptcl;

            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;



        switch (p_fix_param->rot_ahead) {
        case 0:
        case 1:
        {
            float ang[3];
            SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);



            p_ptcl->ang[1] += DEG_TO_RAD(ang[1]);
            INTO_ANGLE_VECTOR(p_ptcl->ang);

            break;
        }










        case 2:
            sceVu0CopyVector(p_ptcl->ang, V0);


            break;
        default:
#ifdef VERSION_JPN
            SFXDBG_SET_MSG(0, "Invalid angle control type", 1551);
#else
            SFXDBG_SET_MSG(0, "Invalid angle control type", 1552);
#endif
            break;
        }


        UpdateScale_Def(p_ptcl);

        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;





            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 1), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FVECTOR tmp_vector;
                    sceVu0FMATRIX mrx;

                    fsvu0_MulMatrix(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    SfxCalc_Vector2Angle(tmp_vector, &mrx[0][2]);
                    /* derived: the conversion, here and in four more steps (docs/PTCLMNG_PROOF.md) */ sceVu0RotMatrixY(mrx, (sceVu0FVECTOR *)(int)MRX1, -tmp_vector[1]);
                    sceVu0RotMatrixX(mrx, mrx, -tmp_vector[0]);
                    SFX_ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }


        UpdateColor_Def(p_ptcl);










        switch (p_fix_param->anim_type) {
        case 0:
        {
            unsigned short rx = p_fix_param->h_div;
            unsigned short ry = p_fix_param->v_div;
            int curr = p_ext_data->frame_count * p_fix_param->cut_or_s;


            p_ptcl->add_uv[0] = CutToUV(curr % rx, rx);
            p_ptcl->add_uv[1] = CutToUV(curr / rx % ry, ry);

            break; }
        case 1:

            p_ptcl->add_uv[0] = p_ext_data->frame_count * p_fix_param->cut_or_s;
            p_ptcl->add_uv[1] = p_ext_data->frame_count * p_fix_param->t;
            if (1.0f < p_ptcl->add_uv[0]) p_ptcl->add_uv[0] = p_ptcl->add_uv[0] - (int)p_ptcl->add_uv[0];
            if (1.0f < p_ptcl->add_uv[1]) p_ptcl->add_uv[1] = p_ptcl->add_uv[1] - (int)p_ptcl->add_uv[1];
            if (p_ptcl->add_uv[0] < 0.0f) p_ptcl->add_uv[0] = 1.0f + (p_ptcl->add_uv[0] - (int)p_ptcl->add_uv[0]);
            if (p_ptcl->add_uv[1] < 0.0f) p_ptcl->add_uv[1] = 1.0f + (p_ptcl->add_uv[1] - (int)p_ptcl->add_uv[1]);

            break;
        }



        p_ext_data->frame_count++;



        if (p_ptcl->lifecnt != LIFE_ENDLESS)
        {
            p_ptcl->lifecnt--;
        }


        p_ptcl->cnt++;
        if (p_fix_param->loop != 0 && p_fix_param->loop <= p_ptcl->cnt)
        {


            p_ptcl->cnt = 0;
        }


        if (IsDrawable(p_sfx))
        {
            _SetMdlParamToMdlMng(p_ptcl);
            SfxMdl_EnableDraw(p_ext_data->model_id, 1);
        }
        else
        {
            SfxMdl_EnableDraw(p_ext_data->model_id, 0);
        }


        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}




































static void _SetMdlParamToMdlMng(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_EXTDAT_DEF_ST_ *p_ext_data = (struct SFX_EXTDAT_DEF_ST_ *)pPtcl_->extra_data;
    sceVu0FMATRIX mrx;


    switch (((struct SFX_FPARAM_DEF_ST_ *)p_sfx->p_fix_param)->rot_ahead) {
    case 2: { float azim; sceVu0FVECTOR vToCam; float scale_x; float scale_y;
        float scale_z;
        sceVu0FMATRIX mRot;
        SfxCalc_MakeRotTransMatrix_I_LEGACY(mrx, pPtcl_->loc, V0, V1);
        SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
        SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);





        sceVu0SubVector(vToCam, *GetCameraPos(), mrx[3]);
        azim = Math_VectorToAngle(vToCam[0], vToCam[2]);



        scale_x = sqrtf(sceVu0InnerProduct(p_sfx->matrix[0], p_sfx->matrix[0]));
        scale_y = sqrtf(sceVu0InnerProduct(p_sfx->matrix[1], p_sfx->matrix[1]));
        scale_z = sqrtf(sceVu0InnerProduct(p_sfx->matrix[2], p_sfx->matrix[2]));

        sceVu0RotMatrixY(mRot, MRX1, NORMALIZE_ANGLE(azim));
        sceVu0ScaleVector(mrx[0], mRot[0], scale_x);
        sceVu0ScaleVector(mrx[1], mRot[1], scale_y);
        sceVu0ScaleVector(mrx[2], mRot[2], scale_z);



        break; }
    case 1:
    {
        sceVu0FVECTOR ang = {0.0f, pPtcl_->ang[1], 0.0f, 0.0f}; sceVu0FVECTOR dir; sceVu0FVECTOR pos;
        SfxCalc_MakeRotTransMatrix_I_LEGACY(mrx, pPtcl_->loc, ang, V1);
        SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
        SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);




        sceVu0CopyVector(dir, mrx[2]);
        sceVu0CopyVector(pos, mrx[3]);
        dir[1] = 0.0f;
        sceVu0Normalize(dir, dir);
        SfxCalc_MakeMatrixFromDir(mrx, dir);
        sceVu0CopyVector(mrx[3], pos);


        break; }
    default:

        SfxCalc_MakeRotTransMatrix_I_LEGACY(mrx, pPtcl_->loc, pPtcl_->ang, V1);
        SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
        SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);
        break;
    }



    SfxMdl_SetMatrix_LEGACY(p_ext_data->model_id, mrx);
    SfxMdl_SetScale_LEGACY(p_ext_data->model_id, pPtcl_->scale);
    SfxMdl_SetColor(p_ext_data->model_id, pPtcl_->rgba[0], pPtcl_->rgba[1], pPtcl_->rgba[2]);
    SfxMdl_SetAlpha(p_ext_data->model_id, pPtcl_->rgba[3]);
    SfxMdl_SetTexScroll(p_ext_data->model_id, pPtcl_->add_uv[0], pPtcl_->add_uv[1]);
}

/* derived names, to PtclMng_EnableMillorMode: the programs that are drawn in the fog */
static int IsProg96To100(unsigned short prog_no)
{
    int bIn = 0;

    if (96 <= prog_no && prog_no <= 100)
        bIn = 1;

    return bIn;
}

static int IsProgInFog(unsigned short prog_no) /* derived name */
{
    int bIn = 1;

    if (IsProg96To100(prog_no) == 0 && (84 <= prog_no && prog_no < 90) == 0)
        bIn = 0;

    return bIn;
}

static int IsHiddenInFog(unsigned short prog_no) /* derived name */
{
    int bHidden = 1;

    if (IsProgInFog(prog_no) == 0 && prog_no != 133)
        bHidden = 0;

    return bHidden;
}

















































static void __SFX_EndPtclDefault(struct PTCL_DATA_ST_ *pPtcl_)
{


    if (((struct SFX_EXTDAT_DEF_ST_ *)pPtcl_->extra_data)->model_id != MODEL_NONE)
    {
        SfxMdl_Free(((struct SFX_EXTDAT_DEF_ST_ *)pPtcl_->extra_data)->model_id);
    }

}










int PtclMng_EnableDraw(int hEmtr_, int bDraw_, unsigned short ctrl_)
{
    int index = hEmtr_ & 0xFFF;

    struct PTCL_EMTR_ST_ *p_sfx = &s_mngp->p_emtr_buff[index];


    if (((hEmtr_ >> 12) & 0xFFFFF) != s_mngp->p_emtr_state[index].b.cframe) return 0;


    while (p_sfx)
    {
        int prog_no;
        switch (ctrl_) {
        case 0:
            p_sfx->bit_flag.disable_draw = !bDraw_;
            break;
        case 1:
            p_sfx->bit_flag.disable_draw_by_map = !bDraw_;


            break;
        }





        prog_no = s_mngp->p_param_table[p_sfx->prog_no]->ProgramId;
        if (prog_no == PROG_MODEL2 || prog_no == PROG_DEFAULT)
        {

            int bShow = IsDrawable(p_sfx);
            struct PTCL_DATA_ST_ *pPtcl = p_sfx->p_ptcl_top;
            while (pPtcl)
            {




                SfxMdl_EnableDraw(((struct SFX_EXTDAT_DEF_ST_ *)pPtcl->extra_data)->model_id,
                                  bShow);


                pPtcl = pPtcl->p_sibling;
            }
        }





        p_sfx = p_sfx->p_next;
    }

    return 1;
}







































int PtclMng_EnableAction(int hEmtr_, int bEnable_, unsigned short ctrl_)
{
    int index = hEmtr_ & 0xFFF;

    struct PTCL_EMTR_ST_ *p_sfx = &s_mngp->p_emtr_buff[index];


    if (((hEmtr_ >> 12) & 0xFFFFF) != s_mngp->p_emtr_state[index].b.cframe) return 0;



    while (p_sfx)
    {
        switch (ctrl_) {
        case 0:
            p_sfx->bit_flag.disable_act = !bEnable_;
            break;
        case 1:
            p_sfx->bit_flag.disable_act_by_map = !bEnable_;
            break;
        }




        p_sfx = p_sfx->p_next;
    }

    return 1;
}


























































struct SFX_FPARAM_SPR_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float ang[3][2];            /* 20 */
    float vel[3][2];            /* 44 */
    float add_z;                /* 68 */
    unsigned char alpha;        /* 72 */
    unsigned char bFog;         /* 73 */
    unsigned short loop;        /* 74 */
    unsigned char f_scale_sync; /* 76 */
    unsigned char dmy;          /* 77 */
};

static void __SFX_InitSprite(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                             struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_SPR_ST_ *p_fix_param = (struct SFX_FPARAM_SPR_ST_ *)p_param->pFixParam;
    struct PTCL_DATA_ST_ *p_ptcl;
    unsigned char ii;


    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;




    *(TEX_MNG **)p_sfx->extra_data = s_aTexMng[p_fix_param->model_id];








    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);


    if (dsc->p_matrix) { p_sfx->p_matrix = dsc->p_matrix; }



    else
    { p_sfx->p_matrix = NULL; }





    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (ii = 0; ii < dsc->ptcl_num; ii++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);

        p_ptcl->ang[0] = 0.0f;
        p_ptcl->ang[1] = 0.0f;
        p_ptcl->ang[2] = DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[2]));
        p_ptcl->ang[3] = 1.0f;

        p_ptcl->n_speed[0] = RAND_RANGE(p_fix_param->vel[0]);
        p_ptcl->n_speed[1] = RAND_RANGE(p_fix_param->vel[1]);
        p_ptcl->n_speed[2] = RAND_RANGE(p_fix_param->vel[2]);
        p_ptcl->n_speed[3] = 0.0f;

        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);



        sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        p_ptcl->loc[3] = 1.0f;













        p_ptcl->pEmitter = p_sfx;



    }
    p_sfx->ptcl_num = ii;

}







static void __SFX_ActSprite(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;
    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;
    struct SFX_FPARAM_SPR_ST_ *p_fix_param = (struct SFX_FPARAM_SPR_ST_ *)p_sfx->p_fix_param;

    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;



        if (p_ptcl->lifecnt == 0)
        {
            struct PTCL_DATA_ST_ *p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            float ang[3];



            SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);




            p_ptcl->ang[2] += DEG_TO_RAD(ang[2]) * dt_;
            p_ptcl->ang[2] = IntoAngle(p_ptcl->ang[2]);
        }
        {
            float scl[3][2];


            SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), life_cnt);



            if (p_fix_param->f_scale_sync)
            {

                p_ptcl->scale[0] = p_ptcl->scale[1] =
                    scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
            }

            else
            {
                SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 4), life_cnt);




                p_ptcl->scale[0] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
                p_ptcl->scale[1] = scl[1][0] + scl[1][1] * (0.01f * p_ptcl->rand[1]);
            }
        }
        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;




            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 1), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FVECTOR tmp_vector;
                    sceVu0FMATRIX mrx;




                    if (p_sfx->p_matrix) SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    else sceVu0CopyMatrix(mrx, p_sfx->matrix);

                    SfxCalc_Vector2Angle(tmp_vector, &mrx[0][2]);
                    sceVu0RotMatrixY(mrx, (sceVu0FVECTOR *)(int)MRX1, -tmp_vector[1]);
                    sceVu0RotMatrixX(mrx, mrx, -tmp_vector[0]);
                    SFX_ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }
        {
            unsigned char col[4];


            SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 5), life_cnt);



            p_ptcl->rgba[0] = col[0] / 128.0f;
            p_ptcl->rgba[1] = col[1] / 128.0f;
            p_ptcl->rgba[2] = col[2] / 128.0f;

            SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 6), life_cnt);



            p_ptcl->rgba[3] = col[3] / 128.0f;
        }








        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl->cnt++;
        if (p_fix_param->loop != 0 && p_fix_param->loop <= p_ptcl->cnt)
        {


            p_ptcl->cnt = 0;
        }

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_DrawSprite(struct PTCL_EMTR_ST_ *p_sfx)
{
    unsigned char i;

    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;



    if (((struct SFX_FPARAM_SPR_ST_ *)p_sfx->p_fix_param)->model_id <= 0) return;
    if (!p_ptcl)
        return;
    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        __SFX_DrawPtclSprite(p_ptcl);

        p_ptcl = p_ptcl->p_sibling;
    }
}






static void __SFX_DrawPtclSprite(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_FPARAM_SPR_ST_ *p_fix_param = (struct SFX_FPARAM_SPR_ST_ *)p_sfx->p_fix_param;
    u_long128 sb;
    TEX_MNG *pTex;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR scale;


    if (s_mngp->flags.bMillorMode && !SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0))
    {

        return;
    }


    if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, pPtcl_->loc);
    else sceVu0CopyVector(pos, pPtcl_->loc);


    {
        struct SFX_SETTINGS_ST_ *pSfxSetting = SFX_GetSettingData();
        int bOut = !SfxCalc_CheckInsightCamera(pos);
        int bLowAlpha = pPtcl_->rgba[3] < pSfxSetting->sprite_LowAlpha_limit;
        if (bOut || bLowAlpha) return;
    }








    pTex = *(TEX_MNG **)p_sfx->extra_data;
    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_UseTexture(1);
    SfxDraw_SetBlendType(p_fix_param->alpha);
    SfxDraw_SetTexture(pTex);
    SfxDraw_EnableFog(p_fix_param->bFog);



    if (p_sfx->p_matrix)
    {
        float scaleX = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[0], (*p_sfx->p_matrix)[0]));
        float scaleY = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[1], (*p_sfx->p_matrix)[1]));
        scale[0] = pPtcl_->scale[0] * scaleX;
        scale[1] = pPtcl_->scale[1] * scaleY;
        scale[2] = 1.0f;
        scale[3] = 0.0f;
    }
    else
    {
        sceVu0CopyVector(scale, pPtcl_->scale);
    }



    if (s_mngp->flags.bMillorMode) scale[1] *= -1.0f;
    SfxDraw_DrawSprite_Wld(pos, &scale, pPtcl_->ang[2], &pPtcl_->rgba, NULL, p_fix_param->add_z);



    SfxDraw_SetRenderStateBlock(sb);
}


































struct SFX_FPARAM_SPR2_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float rot[2];               /* 20 */
    float vel[2];               /* 28 */
    float vel_py[2][2];         /* 36 */
    float add_z;                /* 52 */
    unsigned char bFog;         /* 56 */
    unsigned char alpha;        /* 57 */
    unsigned char f_scale_sync; /* 58 */
    unsigned char draw_stage;   /* 59 */
    unsigned short loop;        /* 60 */
    unsigned char bZTest;       /* 62 */
    unsigned char bDistAlpha;   /* 63 */
};

static void __SFX_InitSprite2(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                              struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_SPR2_ST_ *p_fix_param = (struct SFX_FPARAM_SPR2_ST_ *)p_param->pFixParam;
    struct PTCL_DATA_ST_ *p_ptcl;
    unsigned char ii;


    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;





    switch (p_fix_param->draw_stage) {
    case 0: p_sfx->bit_flag.draw_stage = 1; break;
    case 1: p_sfx->bit_flag.draw_stage = 4; break;
    case 2: p_sfx->bit_flag.draw_stage = 6; break;
    case 3: p_sfx->bit_flag.draw_stage = 6;
        break;
    }





    *(TEX_MNG **)p_sfx->extra_data = s_aTexMng[p_fix_param->model_id];





    SfxCalc_MakeMatrix_SPYRT(p_sfx->matrix, dsc->scale, dsc->ang, dsc->loc);
    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;




    else
        p_sfx->p_matrix = NULL;





    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (ii = 0; ii < dsc->ptcl_num; ii++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);

        p_ptcl->ang[0] = 0.0f;
        p_ptcl->ang[1] = 0.0f;
        p_ptcl->ang[2] = DEG_TO_RAD(RAND_RANGE(p_fix_param->rot));
        p_ptcl->ang[3] = 1.0f;

        {
            sceVu0FVECTOR spd = {0.0f, 0.0f, RandRange(p_fix_param->vel), 0.0f};
            sceVu0FMATRIX mRot;
            float ang[2]; /* derived name */

            ang[0] = RandRange(p_fix_param->vel_py[0]);
            ang[1] = RandRange(p_fix_param->vel_py[1]);
            SfxCalc_MakeMatrixFromPYR(mRot, DEG_TO_RAD(ang[0]), DEG_TO_RAD(ang[1]), 0.0f);
            sceVu0ApplyMatrix(p_ptcl->n_speed, mRot, spd);
        }

        sceVu0ApplyMatrix(p_ptcl->n_speed, p_sfx->matrix, p_ptcl->n_speed);



        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);
        sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        p_ptcl->loc[3] = 1.0f;














        p_ptcl->pEmitter = p_sfx;



    }
    p_sfx->ptcl_num = ii;

}







static void __SFX_ActSprite2(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;
    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;
    struct SFX_FPARAM_SPR2_ST_ *p_fix_param = (struct SFX_FPARAM_SPR2_ST_ *)p_sfx->p_fix_param;


    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;



        if (p_ptcl->lifecnt == 0)
        {
            struct PTCL_DATA_ST_ *p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            float rotspd[2];

            SFX_GetSeqParam(rotspd, SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 1), life_cnt);




            p_ptcl->ang[2] += dt_ * DEG_TO_RAD(rotspd[0] + rotspd[1] * (0.01f * p_ptcl->rand[2]));
            p_ptcl->ang[2] = IntoAngle(p_ptcl->ang[2]);
        }
        {
            float scl[3][2];



            SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 2), life_cnt);



            if (p_fix_param->f_scale_sync)
            {

                p_ptcl->scale[0] = p_ptcl->scale[1] =
                    scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
            }

            else
            {
                SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), life_cnt);




                p_ptcl->scale[0] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
                p_ptcl->scale[1] = scl[1][0] + scl[1][1] * (0.01f * p_ptcl->rand[1]);
            }
        }
        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;




            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FVECTOR tmp_vector;
                    sceVu0FMATRIX mrx;




                    if (p_sfx->p_matrix) SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    else sceVu0CopyMatrix(mrx, p_sfx->matrix);

                    SfxCalc_Vector2Angle(tmp_vector, &mrx[0][2]);
                    sceVu0RotMatrixY(mrx, MRX1, NORMALIZE_ANGLE(-tmp_vector[1]));
                    sceVu0RotMatrixX(mrx, mrx, NORMALIZE_ANGLE(-tmp_vector[0]));
                    sceVu0ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }
        {
            unsigned char col[4];


            SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 4), life_cnt);



            p_ptcl->rgba[0] = col[0] / 128.0f;
            p_ptcl->rgba[1] = col[1] / 128.0f;
            p_ptcl->rgba[2] = col[2] / 128.0f;

            SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 5), life_cnt);



            p_ptcl->rgba[3] = col[3] / 128.0f;
        }

        if (p_fix_param->bDistAlpha) { float ratio;
            float dist;
            sceVu0FVECTOR pos;
            float far_clip;
            float near_clip;
            if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, p_ptcl->loc);
            else sceVu0CopyVector(pos, p_ptcl->loc);

            dist = Math_GetDist(pos, lpDrawMng->camPos);

            far_clip = SFX_GetSettingData()->sprite_far_clip;
            near_clip = SFX_GetSettingData()->sprite_near_clip;
            ratio = (dist - near_clip) / (far_clip - near_clip);


            if (0.0f < ratio && ratio < 1.0f)
            {
                p_ptcl->rgba[3] *= powf(SfxCalc_Sin(SFX_PI * ratio), SFX_GetSettingData()->sprite_power);
            }
            else
            {
                p_ptcl->rgba[3] = 0.0f;
            }
        }









        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl->cnt++;
        if (p_fix_param->loop != 0 && p_fix_param->loop <= p_ptcl->cnt)
        {


            p_ptcl->cnt = 0;
        }

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_DrawSprite2(struct PTCL_EMTR_ST_ *p_sfx)
{
    struct SFX_FPARAM_SPR2_ST_ *p_fix_param = (struct SFX_FPARAM_SPR2_ST_ *)p_sfx->p_fix_param;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    u_long128 sb;


    if (p_fix_param->model_id <= 0)
        return;




















    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_SetBlendType(p_fix_param->alpha);
    SfxDraw_SetTexture(*(TEX_MNG **)p_sfx->extra_data);
    SfxDraw_EnableFog(p_fix_param->bFog);
    SfxDraw_UseTexture(1);
    SfxDraw_EnableZTest(p_fix_param->bZTest);
    SfxDraw_UseST(1);



    while (p_ptcl) {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR scale;
        if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, p_ptcl->loc);
        else sceVu0CopyVector(pos, p_ptcl->loc);


        {
            struct SFX_SETTINGS_ST_ *pSfxSetting = SFX_GetSettingData();
            int bOut = !SfxCalc_CheckInsightCamera(pos);
            int bLowAlpha = p_ptcl->rgba[3] < pSfxSetting->sprite_LowAlpha_limit;
            if (bOut || bLowAlpha) return;
        }


        if (p_sfx->p_matrix)
        {
            float scaleX = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[0], (*p_sfx->p_matrix)[0]));
            float scaleY = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[1], (*p_sfx->p_matrix)[1]));
            scale[0] = p_ptcl->scale[0] * scaleX;
            scale[1] = p_ptcl->scale[1] * scaleY;
            scale[2] = 1.0f;
            scale[3] = 0.0f;
        }
        else
        {
            sceVu0CopyVector(scale, p_ptcl->scale);
        }






        SfxDraw_SetColor(RGBA_FLOAT(p_ptcl->rgba));
        if (s_mngp->flags.bMillorMode) scale[1] *= -1.0f;
        SfxDraw_DrawSprite_Wld2(pos, scale, p_ptcl->ang[2], NULL, p_fix_param->add_z);




        p_ptcl = p_ptcl->p_sibling;
    }


    SfxDraw_SetRenderStateBlock(sb);




}






static void __SFX_DrawPtclSprite2(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_FPARAM_SPR2_ST_ *p_fix_param = (struct SFX_FPARAM_SPR2_ST_ *)p_sfx->p_fix_param;
    u_long128 sb;
    TEX_MNG *pTex;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR scale;


    if (s_mngp->flags.bMillorMode && !SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0))
    {

        return;
    }


    if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, pPtcl_->loc);
    else sceVu0CopyVector(pos, pPtcl_->loc);


    {
        struct SFX_SETTINGS_ST_ *pSfxSetting = SFX_GetSettingData();
        int bOut = !SfxCalc_CheckInsightCamera(pos);
        int bLowAlpha = pPtcl_->rgba[3] < pSfxSetting->sprite_LowAlpha_limit;
        if (bOut || bLowAlpha) return;
    }








    pTex = *(TEX_MNG **)p_sfx->extra_data;
    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_SetBlendType(p_fix_param->alpha);
    SfxDraw_SetTexture(pTex);
    SfxDraw_EnableFog(p_fix_param->bFog);
    SfxDraw_UseTexture(1);
    SfxDraw_EnableZTest(p_fix_param->bZTest);
    SfxDraw_UseST(1);



    if (p_sfx->p_matrix)
    {
        float scaleX = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[0], (*p_sfx->p_matrix)[0]));
        float scaleY = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[1], (*p_sfx->p_matrix)[1]));
        scale[0] = pPtcl_->scale[0] * scaleX;
        scale[1] = pPtcl_->scale[1] * scaleY;
        scale[2] = 1.0f;
        scale[3] = 0.0f;
    }
    else
    {
        sceVu0CopyVector(scale, pPtcl_->scale);
    }


    {
        sceVu0FVECTOR st = {0.0f, 0.0f, 1.0f, 1.0f};
        if (s_mngp->flags.bMillorMode) scale[1] *= -1.0f;


        SfxDraw_DrawSprite_Wld(pos, &scale, pPtcl_->ang[2], &pPtcl_->rgba, &st, p_fix_param->add_z);
    }












    SfxDraw_SetRenderStateBlock(sb);
}




















struct SFX_FPARAM_DST_ST_ {
    short life;                 /* 0 */
    unsigned short life_margin; /* 2 */
    unsigned short dmy;         /* 4 */
    unsigned short gen_type;    /* 6 */
    float area[3];              /* 8 */
    float vel[3][2];            /* 20 */
    float cycle;                /* 44 */
    float cycle_rand;           /* 48 */
    float add_z;                /* 52 */
};

struct SFX_EXTDAT_DST_ST_ {
    unsigned short hFlicker; /* 0 */
};

static void __SFX_InitDistortion(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                 struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_DST_ST_ *p_fix_param;
    int i;
    struct PTCL_DATA_ST_ *p_ptcl;

    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;



    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);
    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;


    else
        p_sfx->p_matrix = NULL;





    p_fix_param = (struct SFX_FPARAM_DST_ST_ *)p_sfx->p_fix_param;
    p_sfx->lifecnt = p_fix_param->life;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);











    p_ptcl = p_sfx->p_ptcl_top;
    for (i = 0; i < dsc->ptcl_num; i++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break; {
            unsigned short hFlicker;
            if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
            else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);

            p_ptcl->rand[0] = RandSpread(100.0f);
            p_ptcl->rand[1] = RandSpread(100.0f);
            p_ptcl->rand[2] = RandSpread(100.0f);
            p_ptcl->rand[3] = RandSpread(100.0f);


            p_ptcl->n_speed[0] = RAND_RANGE(p_fix_param->vel[0]);
            p_ptcl->n_speed[1] = RAND_RANGE(p_fix_param->vel[1]);
            p_ptcl->n_speed[2] = RAND_RANGE(p_fix_param->vel[2]);
            p_ptcl->n_speed[3] = 0.0f;
            SfxCalc_RotateVector(p_ptcl->n_speed, dsc->ang[0], dsc->ang[1], dsc->ang[2]);



            if (p_sfx->p_matrix) sceVu0ApplyMatrix(p_ptcl->n_speed, *p_sfx->p_matrix, p_ptcl->n_speed);
            else sceVu0CopyVector(p_ptcl->n_speed, p_ptcl->n_speed);



            SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->gen_type, p_fix_param->area);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
            p_ptcl->loc[3] = 1.0f;





            hFlicker = SfxFlicker_Create(3);
            ((struct SFX_EXTDAT_DST_ST_ *)p_ptcl->extra_data)->hFlicker = hFlicker;
            if (hFlicker != 0xFFFF)
            {
                float ratio = Rand01(); /* derived name */
                SfxFlicker_SetCycle(hFlicker, p_fix_param->cycle + p_fix_param->cycle_rand * (ratio - 0.5f));
            }



            p_ptcl->pEmitter = p_sfx;
        }


    }
    p_sfx->ptcl_num = i;

}







static void __SFX_ActDistortion(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;

    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;

    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;
        struct PTCL_DATA_ST_ *p_ptcl_del;
        struct SFX_EXTDAT_DST_ST_ *p_ext_data = (struct SFX_EXTDAT_DST_ST_ *)p_ptcl->extra_data;


        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }

        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;



            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), life_cnt);



            if (0.0f != gravity)
            {




                p_ptcl->n_speed[1] += gravity * dt_;
            }
        }




        if (p_ext_data->hFlicker != 0xFFFF)
        {
            float amplitude;
            float scale;
            SFX_GetSeqParam(&amplitude, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 2), life_cnt);




            SFX_GetSeqParam(&scale, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 1), life_cnt);



            SfxFlicker_SetScale(p_ext_data->hFlicker, scale);
            SfxFlicker_SetAmplitude(p_ext_data->hFlicker, amplitude);
            SfxFlicker_Action(p_ext_data->hFlicker, dt_);
        }


        p_ptcl->cnt++;


        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_DrawDistortion(struct PTCL_EMTR_ST_ *p_sfx)
{

    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    u_long128 sb;
    unsigned char i;
    if (!p_ptcl)
        return;





    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_EnableZTest(1);

    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        __SFX_DrawPtclDistortion(p_ptcl);

        p_ptcl = p_ptcl->p_sibling;
    }


    SfxDraw_SetRenderStateBlock(sb);

}






static void __SFX_EndPtclDistortion(struct PTCL_DATA_ST_ *pPtcl_)
{

    if (((struct SFX_EXTDAT_DST_ST_ *)pPtcl_->extra_data)->hFlicker != 0xFFFF)
    {
        SfxFlicker_Delete(((struct SFX_EXTDAT_DST_ST_ *)pPtcl_->extra_data)->hFlicker);
    }
}






static void __SFX_DrawPtclDistortion(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_EXTDAT_DST_ST_ *p_ext_data = (struct SFX_EXTDAT_DST_ST_ *)pPtcl_->extra_data;
    sceVu0FVECTOR pos;


    if (p_ext_data->hFlicker == 0xFFFF)
        return;

    if (s_mng.flags.bMillorMode)
        return;

    if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, pPtcl_->loc);
    else sceVu0CopyVector(pos, pPtcl_->loc);


    {
        int bOut = CheckPosOutOfSight(pos);
        if (bOut)
            return;
    }


    if (p_ext_data->hFlicker != 0xFFFF)
    {
        SfxFlicker_SetPos(p_ext_data->hFlicker, pos);
        SfxFlicker_Draw(p_ext_data->hFlicker);
    }

}

















struct SFX_FPARAM_TRACER_ST_ {
    short life;              /* 0 */
    unsigned short type;     /* 2 */
    unsigned short model_id; /* 4 */
    unsigned short dmy;      /* 6 */
    float size;              /* 8 */
    float length;            /* 12 */
    float alpha;             /* 16 */
    unsigned short divH;     /* 20 */
    unsigned short divV;     /* 22 */
    float cut;               /* 24 */
};

struct SFX_EXTDAT_TRACER_ST_ {
    unsigned short hTracer; /* 0 */
};

static void __SFX_InitTracer(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                             struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_TRACER_ST_ *p_fix_param;
    int i;
    struct PTCL_DATA_ST_ *p_ptcl;

    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;



    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);
    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;
    else p_sfx->p_matrix = &MRX1;




    p_fix_param = (struct SFX_FPARAM_TRACER_ST_ *)p_sfx->p_fix_param;
    p_sfx->lifecnt = p_fix_param->life;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);










    p_ptcl = p_sfx->p_ptcl_top;
    for (i = 0; i < dsc->ptcl_num; i++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life;

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);


        p_ptcl->n_speed[0] = 0.0f;
        p_ptcl->n_speed[1] = 0.0f;
        p_ptcl->n_speed[2] = 0.0f;
        p_ptcl->n_speed[3] = 0.0f;
        SfxCalc_RotateVector(p_ptcl->n_speed, dsc->ang[0], dsc->ang[1], dsc->ang[2]);
        sceVu0ApplyMatrix(p_ptcl->n_speed, *p_sfx->p_matrix, p_ptcl->n_speed);


        sceVu0CopyVector(p_ptcl->loc, dsc->loc);

        {
            TEX_MNG *pTex;
            char szFilename[16];
            unsigned short hTracer;

            sprintf(szFilename, "sfxt%03d.tm2", p_fix_param->model_id);
            pTex = GetTexMngByName(0, szFilename);

            {
                struct SFXTRACER_CREATE_PARAMS_ST_ params;



                params.type = p_fix_param->type;
                params.pTex = pTex;
                params.size = p_fix_param->size;
                params.length = p_fix_param->length;
                params.life = 0.0166666f * p_fix_param->life;
                params.split = 0.02f;
                params.divH = p_fix_param->divH;
                params.divV = p_fix_param->divV;
                params.cut = p_fix_param->cut;
                params.alpha = p_fix_param->alpha;
                hTracer = SfxTracer_Create(&params);
            }
            ((struct SFX_EXTDAT_TRACER_ST_ *)p_ptcl->extra_data)->hTracer = hTracer;
            if (hTracer == 0xFFFF)
            {
                SFXDBG_SET_MSG(0, "\x83g\x83\x8c\x81[\x83T\x83I\x83u\x83W\x83\x46\x83N\x83g\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd",
#ifdef VERSION_JPN
                               3415);
#else
                               3416);
#endif
            }
        }



        p_ptcl->pEmitter = p_sfx;



    }
    p_sfx->ptcl_num = i;

}







static void __SFX_ActTracer(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;

    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        struct PTCL_DATA_ST_ *p_ptcl_del;
        struct SFX_EXTDAT_TRACER_ST_ *p_ext_data =
            (struct SFX_EXTDAT_TRACER_ST_ *)p_ptcl->extra_data;


        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }


        if (p_ext_data->hTracer != 0xFFFF) {
            sceVu0FVECTOR pos0;
            sceVu0FMATRIX mrx;
            sceVu0FVECTOR qtn;
            sceVu0ApplyMatrix(pos0, p_sfx->matrix, p_ptcl->loc);
            sceVu0ApplyMatrix(pos0, *p_sfx->p_matrix, pos0);






            sceVu0RotMatrixZ(mrx, MRX1, -SFX_PI);
            SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
            SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);

            SfxCalc_QtnMakeFromMatrix(qtn, mrx);
            SfxTracer_AddLog(p_ext_data->hTracer, pos0, qtn);
        }



        p_ptcl->cnt++;


        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_EndPtclTracer(struct PTCL_DATA_ST_ *pPtcl_)
{

    if (((struct SFX_EXTDAT_TRACER_ST_ *)pPtcl_->extra_data)->hTracer != 0xFFFF)
    {
        SfxTracer_Kill(((struct SFX_EXTDAT_TRACER_ST_ *)pPtcl_->extra_data)->hTracer);
    }
}


























struct SFX_FPARAM_CONSPR_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float vel[3][2];            /* 20 */
    float add_z;                /* 44 */
    unsigned char alpha;        /* 48 */
    unsigned char dmy0;         /* 49 */
};

struct PTCL_EXTDAT_CONSPR_ST_ {
    sceVu0FVECTOR last_pos; /* 0 */
};

static void __SFX_InitConnectedSprite(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                      struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_CONSPR_ST_ *p_fix_param = (struct SFX_FPARAM_CONSPR_ST_ *)p_param->pFixParam;
    struct PTCL_DATA_ST_ *p_ptcl;
    char szTexFilename[32];
    unsigned char i;

    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;





    sprintf(szTexFilename, "sfxt%03d.tm2", p_fix_param->model_id);
    *(TEX_MNG **)p_sfx->extra_data = GetTexMngByName(0, szTexFilename);








    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);

    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;
    else p_sfx->p_matrix = &MRX1;





    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (i = 0; i < dsc->ptcl_num; i++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);

        sceVu0CopyVector(p_ptcl->ang, V0);
        p_ptcl->n_speed[0] = RAND_RANGE(p_fix_param->vel[0]);
        p_ptcl->n_speed[1] = RAND_RANGE(p_fix_param->vel[1]);
        p_ptcl->n_speed[2] = RAND_RANGE(p_fix_param->vel[2]);
        p_ptcl->n_speed[3] = 0.0f;


        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);



        sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        p_ptcl->loc[3] = 1.0f;










        sceVu0CopyVector(((struct PTCL_EXTDAT_CONSPR_ST_ *)p_ptcl->extra_data)->last_pos,
                         p_ptcl->loc);


        p_ptcl->pEmitter = p_sfx;



    }
    p_sfx->ptcl_num = i;



}







static void __SFX_ActConnectedSprite(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char i;
    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;

    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;




    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        int life_cnt = p_ptcl->cnt;
        struct PTCL_DATA_ST_ *p_ptcl_del;
        sceVu0FVECTOR last_pos;


        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            float scl[3][2];


            SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 1), life_cnt);



            p_ptcl->scale[0] = p_ptcl->scale[1] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
        }


        sceVu0CopyVector(last_pos, p_ptcl->loc);
        {
            sceVu0FVECTOR vAdd;


            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;




            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FVECTOR tmp_vector;
                    sceVu0FMATRIX mrx;

                    fsvu0_MulMatrix(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    SfxCalc_Vector2Angle(tmp_vector, &mrx[0][2]);
                    sceVu0RotMatrixY(mrx, (sceVu0FVECTOR *)(int)MRX1, -tmp_vector[1]);
                    sceVu0RotMatrixX(mrx, mrx, -tmp_vector[0]);
                    SFX_ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }
        {
            unsigned char col[4];


            SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 2), life_cnt);



            p_ptcl->rgba[0] = col[0] / 128.0f;
            p_ptcl->rgba[1] = col[1] / 128.0f;
            p_ptcl->rgba[2] = col[2] / 128.0f;

            SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 3), life_cnt);



            p_ptcl->rgba[3] = col[3] / 128.0f;
        }





        sceVu0CopyVector(((struct PTCL_EXTDAT_CONSPR_ST_ *)p_ptcl->extra_data)->last_pos, last_pos);



        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;


        p_ptcl->cnt++;

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_DrawConnectedSprite(struct PTCL_EMTR_ST_ *p_sfx)
{
    unsigned char i;

    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;



    if (((struct SFX_FPARAM_CONSPR_ST_ *)p_sfx->p_fix_param)->model_id <= 0) return;
    if (!p_ptcl)
        return;
    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        __SFX_DrawPtclConnectedSprite(p_ptcl);

        p_ptcl = p_ptcl->p_sibling;
    }
}






static void __SFX_DrawPtclConnectedSprite(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_FPARAM_CONSPR_ST_ *p_fix_param = (struct SFX_FPARAM_CONSPR_ST_ *)p_sfx->p_fix_param;
    struct PTCL_EXTDAT_CONSPR_ST_ *p_ext_data = (struct PTCL_EXTDAT_CONSPR_ST_ *)pPtcl_->extra_data;
    TEX_MNG *pTex;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR scale;

    if (s_mngp->flags.bMillorMode && !SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0))
    {

        return;
    }


    if (p_sfx->p_matrix)
    {
        sceVu0ApplyMatrix(pos0, *p_sfx->p_matrix, pPtcl_->loc);
        sceVu0ApplyMatrix(pos1, *p_sfx->p_matrix, p_ext_data->last_pos);
    }
    else
    {
        sceVu0CopyVector(pos0, pPtcl_->loc);
        sceVu0CopyVector(pos1, p_ext_data->last_pos);
    }



    if (!SfxCalc_CheckInsightCamera(pos0) || !SfxCalc_CheckInsightCamera(pos1))
    {

        return;
    }





    pTex = *(TEX_MNG **)p_sfx->extra_data;



    if (p_sfx->p_matrix)
    {
        float scaleX = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[0], (*p_sfx->p_matrix)[0]));
        float scaleY = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[1], (*p_sfx->p_matrix)[1]));
        scale[0] = pPtcl_->scale[0] * scaleX;
        scale[1] = pPtcl_->scale[1] * scaleY;
        scale[2] = 1.0f;
        scale[3] = 0.0f;
    }
    else
    {
        sceVu0CopyVector(scale, pPtcl_->scale);
    }



    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        SfxDraw_UseTexture(1);
        SfxDraw_SetBlendType(p_fix_param->alpha);
        SfxDraw_SetTexture(pTex);
        {
            sceVu0FVECTOR last_pos;



            sceVu0ScaleVector(last_pos, pPtcl_->n_speed, 0.083333f);
            sceVu0SubVector(last_pos, pos0, last_pos);
            SfxDraw_DrawSprite_Wld2Pt(pos0, last_pos, scale[0], &pPtcl_->rgba, p_fix_param->add_z);
        }


        SfxDraw_SetRenderStateBlock(sb);
    }
}









static void __SFX_EndPtclConnectedSprite(struct PTCL_DATA_ST_ *pPtcl_) {}




























struct SFX_FPARAM_ANIMSPR_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float ang[3][2];            /* 20 */
    float vel[3][2];            /* 44 */
    float add_z;                /* 68 */
    unsigned char alpha;        /* 72 */
    unsigned char h_div;        /* 73 */
    unsigned char v_div;        /* 74 */
    unsigned char bFog;         /* 75 */
    unsigned short loop;        /* 76 */
    unsigned char f_scale_sync; /* 78 */
    unsigned char bRdmStartCut; /* 79 */
    unsigned int dmy2;          /* 80 */
};

struct PTCL_EXTDAT_ANIMSPR_ST_ {
    unsigned char cut_offset; /* 0 */
    unsigned char dmy;        /* 1 */
};

static void __SFX_InitAnimSprite(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                 struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_ANIMSPR_ST_ *p_fix_param =
        (struct SFX_FPARAM_ANIMSPR_ST_ *)p_param->pFixParam;
    struct PTCL_DATA_ST_ *p_ptcl;
    unsigned char ii;

    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;










    *(TEX_MNG **)p_sfx->extra_data = s_aTexMng[p_fix_param->model_id];









    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);

    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;



    else
        p_sfx->p_matrix = NULL;





    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (ii = 0; ii < dsc->ptcl_num; ii++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);

        p_ptcl->ang[0] = 0.0f;
        p_ptcl->ang[1] = 0.0f;
        p_ptcl->ang[2] = DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[2]));
        p_ptcl->ang[3] = 1.0f;
        p_ptcl->n_speed[0] = RAND_RANGE(p_fix_param->vel[0]);
        p_ptcl->n_speed[1] = RAND_RANGE(p_fix_param->vel[1]);
        p_ptcl->n_speed[2] = RAND_RANGE(p_fix_param->vel[2]);
        p_ptcl->n_speed[3] = 0.0f;


        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);
        sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        p_ptcl->loc[3] = 1.0f;

        {
            struct PTCL_EXTDAT_ANIMSPR_ST_ *p_ext_data =
                (struct PTCL_EXTDAT_ANIMSPR_ST_ *)p_ptcl->extra_data;







            if (p_fix_param->bRdmStartCut) p_ext_data->cut_offset = RandMax(p_fix_param->h_div * p_fix_param->v_div);
            else p_ext_data->cut_offset = 0;
        }


        p_ptcl->pEmitter = p_sfx;



    }
    p_sfx->ptcl_num = ii;

}







static void __SFX_ActAnimSprite(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;
    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;
    struct SFX_FPARAM_ANIMSPR_ST_ *p_fix_param =
        (struct SFX_FPARAM_ANIMSPR_ST_ *)p_sfx->p_fix_param;
    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;
        struct PTCL_DATA_ST_ *p_ptcl_del;
        struct PTCL_EXTDAT_ANIMSPR_ST_ *p_ext_data =
            (struct PTCL_EXTDAT_ANIMSPR_ST_ *)p_ptcl->extra_data;

        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            float ang[3];



            SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);




            p_ptcl->ang[2] += DEG_TO_RAD(ang[2]) * dt_;
            p_ptcl->ang[2] = IntoAngle(p_ptcl->ang[2]);
        }
        {
            float scl[3][2];


            SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), life_cnt);



            if (p_fix_param->f_scale_sync)
            {

                p_ptcl->scale[0] = p_ptcl->scale[1] =
                    scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
            }

            else
            {
                SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 4), life_cnt);




                p_ptcl->scale[0] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
                p_ptcl->scale[1] = scl[1][0] + scl[1][1] * (0.01f * p_ptcl->rand[1]);
            }
        }
        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;




            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 1), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FVECTOR tmp_vector;
                    sceVu0FMATRIX mrx;




                    if (p_sfx->p_matrix) SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    else sceVu0CopyMatrix(mrx, p_sfx->matrix);

                    SfxCalc_Vector2Angle(tmp_vector, &mrx[0][2]);
                    sceVu0RotMatrixY(mrx, (sceVu0FVECTOR *)(int)MRX1, -tmp_vector[1]);
                    sceVu0RotMatrixX(mrx, mrx, -tmp_vector[0]);
                    SFX_ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }
        {
            unsigned char col[4];


            SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 5), life_cnt);



            p_ptcl->rgba[0] = col[0] / 128.0f;
            p_ptcl->rgba[1] = col[1] / 128.0f;
            p_ptcl->rgba[2] = col[2] / 128.0f;

            SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 6), life_cnt);



            p_ptcl->rgba[3] = col[3] / 128.0f;
        }









        if (0 < p_fix_param->h_div)
        {
            float anim;







            SFX_GetSeqParam(&anim, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 7), life_cnt);
            {















                unsigned short rx = p_fix_param->h_div;
                unsigned short ry = p_fix_param->v_div;
                int curr = anim + p_ext_data->cut_offset;


                p_ptcl->add_uv[0] = CutToUV(curr % rx, rx);
                p_ptcl->add_uv[1] = CutToUV(curr / rx % ry, ry);
            }



        }



        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl->cnt++;
        if (p_fix_param->loop != 0 && p_fix_param->loop <= p_ptcl->cnt)
        {

            p_ptcl->cnt = 0;
        }

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_DrawAnimSprite(struct PTCL_EMTR_ST_ *p_sfx)
{
    unsigned char i;

    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;



    if (((struct SFX_FPARAM_ANIMSPR_ST_ *)p_sfx->p_fix_param)->model_id <= 0) return;
    if (!p_ptcl)
        return;
    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        __SFX_DrawPtclAnimSprite(p_ptcl);

        p_ptcl = p_ptcl->p_sibling;
    }
}






static void __SFX_DrawPtclAnimSprite(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_FPARAM_ANIMSPR_ST_ *p_fix_param =
        (struct SFX_FPARAM_ANIMSPR_ST_ *)p_sfx->p_fix_param;
    u_long128 sb;
    TEX_MNG *pTex;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR uv;
    sceVu0FVECTOR scale;

    if (s_mngp->flags.bMillorMode && !SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0))
    {

        return;
    }


    if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, pPtcl_->loc);
    else sceVu0CopyVector(pos, pPtcl_->loc);


    {
        struct SFX_SETTINGS_ST_ *pSfxSetting = SFX_GetSettingData();
        int bOut = !SfxCalc_CheckInsightCamera(pos);
        int bLowAlpha = pPtcl_->rgba[3] < pSfxSetting->sprite_LowAlpha_limit;
        if (bOut || bLowAlpha) return;
    }









    pTex = *(TEX_MNG **)p_sfx->extra_data;
    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_UseTexture(1);
    SfxDraw_SetBlendType(p_fix_param->alpha);
    SfxDraw_SetTexture(pTex);
    SfxDraw_EnableFog(p_fix_param->bFog);




    SfxDraw_UseST(1);
    uv[0] = pPtcl_->add_uv[0];
    uv[1] = pPtcl_->add_uv[1];
    uv[2] = pPtcl_->add_uv[0] + 1.0f / p_fix_param->h_div;
    uv[3] = pPtcl_->add_uv[1] + 1.0f / p_fix_param->v_div;



    if (p_sfx->p_matrix)
    {
        float scaleX = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[0], (*p_sfx->p_matrix)[0]));
        float scaleY = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[1], (*p_sfx->p_matrix)[1]));
        scale[0] = pPtcl_->scale[0] * scaleX;
        scale[1] = pPtcl_->scale[1] * scaleY;
        scale[2] = 1.0f;
        scale[3] = 0.0f;
    }
    else
    {
        sceVu0CopyVector(scale, pPtcl_->scale);
    }



    if (s_mngp->flags.bMillorMode) scale[1] *= -1.0f;
    SfxDraw_DrawSprite_Wld(pos, &scale, pPtcl_->ang[2], &pPtcl_->rgba, &uv, p_fix_param->add_z);



    SfxDraw_SetRenderStateBlock(sb);
}




































struct SFX_FPARAM_ANIMSPR2_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float rot[2];               /* 20 */
    float vel[2];               /* 28 */
    float vel_py[2][2];         /* 36 */
    float add_z;                /* 52 */
    unsigned char bFog;         /* 56 */
    unsigned char alpha;        /* 57 */
    unsigned char h_div;        /* 58 */
    unsigned char v_div;        /* 59 */
    unsigned char f_scale_sync; /* 60 */
    unsigned char anim_type;    /* 61 */
    unsigned short loop;        /* 62 */
    unsigned char bRdmStartCut; /* 64 */
    unsigned char draw_stage;   /* 65 */
    unsigned char bZTest;       /* 66 */
    unsigned char dmy1;         /* 67 */
};

struct PTCL_EXTDAT_ANIMSPR2_ST_ {
    unsigned char cut_offset; /* 0 */
    unsigned char dmy;        /* 1 */
};

static void __SFX_InitAnimSprite2(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                                  struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_ANIMSPR2_ST_ *p_fix_param =
        (struct SFX_FPARAM_ANIMSPR2_ST_ *)p_param->pFixParam;
    struct PTCL_DATA_ST_ *p_ptcl;
    unsigned char ii;

    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;





    switch (p_fix_param->draw_stage) { case 0:
        p_sfx->bit_flag.draw_stage = 1; break;
    case 1: p_sfx->bit_flag.draw_stage = 4; break;
    case 2: p_sfx->bit_flag.draw_stage = 6; break;
    case 3: p_sfx->bit_flag.draw_stage = 6;
        break;
    }











    *(TEX_MNG **)p_sfx->extra_data = s_aTexMng[p_fix_param->model_id];









    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, p_sfx->matrix, dsc->mRot);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);

    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;



    else
        p_sfx->p_matrix = NULL;





    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (ii = 0; ii < dsc->ptcl_num; ii++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);

        p_ptcl->ang[0] = 0.0f;
        p_ptcl->ang[1] = 0.0f;
        p_ptcl->ang[2] = DEG_TO_RAD(RAND_RANGE(p_fix_param->rot));
        p_ptcl->ang[3] = 1.0f;

        {
            sceVu0FVECTOR spd = {0.0f, 0.0f, RandRange(p_fix_param->vel), 0.0f};
            sceVu0FMATRIX mRot;
            float ang[2]; /* derived name */

            ang[0] = RandRange(p_fix_param->vel_py[0]);
            ang[1] = RandRange(p_fix_param->vel_py[1]);
            SfxCalc_MakeMatrixFromPYR(mRot, DEG_TO_RAD(ang[0]), DEG_TO_RAD(ang[1]), 0.0f);
            sceVu0ApplyMatrix(p_ptcl->n_speed, mRot, spd);
        }






        sceVu0ApplyMatrix(p_ptcl->n_speed, p_sfx->matrix, p_ptcl->n_speed);





        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);
        sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        p_ptcl->loc[3] = 1.0f;

        {
            struct PTCL_EXTDAT_ANIMSPR2_ST_ *p_ext_data =
                (struct PTCL_EXTDAT_ANIMSPR2_ST_ *)p_ptcl->extra_data;







            if (p_fix_param->bRdmStartCut) p_ext_data->cut_offset = RandMax(p_fix_param->h_div * p_fix_param->v_div);
            else p_ext_data->cut_offset = 0;
        }


        p_ptcl->pEmitter = p_sfx;



    }
    p_sfx->ptcl_num = ii;

}







static void __SFX_ActAnimSprite2(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;
    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;
    struct SFX_FPARAM_ANIMSPR2_ST_ *p_fix_param =
        (struct SFX_FPARAM_ANIMSPR2_ST_ *)p_sfx->p_fix_param;

    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;
        struct PTCL_DATA_ST_ *p_ptcl_del;
        struct PTCL_EXTDAT_ANIMSPR2_ST_ *p_ext_data =
            (struct PTCL_EXTDAT_ANIMSPR2_ST_ *)p_ptcl->extra_data;

        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            float rotspd[2];

            SFX_GetSeqParam(rotspd, SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 1), life_cnt);




            p_ptcl->ang[2] += dt_ * DEG_TO_RAD(rotspd[0] + rotspd[1] * (0.01f * p_ptcl->rand[2]));
            p_ptcl->ang[2] = IntoAngle(p_ptcl->ang[2]);
        }
        {
            float scl[3][2];



            SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 2), life_cnt);



            if (p_fix_param->f_scale_sync)
            {

                p_ptcl->scale[0] = p_ptcl->scale[1] =
                    scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
            }

            else
            {
                SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), life_cnt);




                p_ptcl->scale[0] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
                p_ptcl->scale[1] = scl[1][0] + scl[1][1] * (0.01f * p_ptcl->rand[1]);
            }
        }
        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;




            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FVECTOR tmp_vector;
                    sceVu0FMATRIX mrx;




                    if (p_sfx->p_matrix) SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    else sceVu0CopyMatrix(mrx, p_sfx->matrix);

                    SfxCalc_Vector2Angle(tmp_vector, &mrx[0][2]);
                    sceVu0RotMatrixY(mrx, (sceVu0FVECTOR *)(int)MRX1, -tmp_vector[1]);
                    sceVu0RotMatrixX(mrx, mrx, -tmp_vector[0]);
                    SFX_ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }
        {
            unsigned char col[4];


            SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 4), life_cnt);



            p_ptcl->rgba[0] = col[0] / 128.0f;
            p_ptcl->rgba[1] = col[1] / 128.0f;
            p_ptcl->rgba[2] = col[2] / 128.0f;

            SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 5), life_cnt);



            p_ptcl->rgba[3] = col[3] / 128.0f;
        }










        if (0 < p_fix_param->h_div)
        {
            float anim_cut_or_s;


            SFX_GetSeqParam(&anim_cut_or_s, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 6), life_cnt);





            switch (p_fix_param->anim_type) {
            case 0:
            {
                unsigned short rx = p_fix_param->h_div;
                unsigned short ry = p_fix_param->v_div;
                int curr = anim_cut_or_s + p_ext_data->cut_offset;


                p_ptcl->add_uv[0] = CutToUV(curr % rx, rx);
                p_ptcl->add_uv[1] = CutToUV(curr / rx % ry, ry);

                break; }
            case 1:
            {
                float anim_t;
                SFX_GetSeqParam(&anim_t, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 7), life_cnt);



                p_ptcl->add_uv[0] = anim_cut_or_s;
                p_ptcl->add_uv[1] = anim_t;
                break;
            }
            }
        }




        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl->cnt++;
        if (p_fix_param->loop != 0 && p_fix_param->loop <= p_ptcl->cnt)
        {


            p_ptcl->cnt = 0;
        }

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}






static void __SFX_DrawAnimSprite2(struct PTCL_EMTR_ST_ *p_sfx)
{
    unsigned char i;

    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;



    if (((struct SFX_FPARAM_ANIMSPR2_ST_ *)p_sfx->p_fix_param)->model_id <= 0) return;
    if (!p_ptcl)
        return;
    for (i = 0; i < p_sfx->ptcl_num && p_ptcl; i++)
    {
        __SFX_DrawPtclSprite(p_ptcl); /* the other type's, as in the original */

        p_ptcl = p_ptcl->p_sibling;
    }
}






static void __SFX_DrawPtclAnimSprite2(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_FPARAM_ANIMSPR2_ST_ *p_fix_param =
        (struct SFX_FPARAM_ANIMSPR2_ST_ *)p_sfx->p_fix_param;
    u_long128 sb;
    TEX_MNG *pTex;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR uv;
    sceVu0FVECTOR scale;

    if (s_mngp->flags.bMillorMode && !SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0))
    {
        return;
    }



    if (p_sfx->p_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_matrix, pPtcl_->loc);
    else sceVu0CopyVector(pos, pPtcl_->loc);


    {
        struct SFX_SETTINGS_ST_ *pSfxSetting = SFX_GetSettingData();
        int bOut = !SfxCalc_CheckInsightCamera(pos);
        int bLowAlpha = pPtcl_->rgba[3] < pSfxSetting->sprite_LowAlpha_limit;
        if (bOut || bLowAlpha) return;
    }









    pTex = *(TEX_MNG **)p_sfx->extra_data;
    sb = SfxDraw_GetRenderStateBlock();
    SfxDraw_UseTexture(1);
    SfxDraw_SetBlendType(p_fix_param->alpha);
    SfxDraw_SetTexture(pTex);
    SfxDraw_EnableFog(p_fix_param->bFog);
    SfxDraw_EnableZTest(p_fix_param->bZTest);




    SfxDraw_UseST(1);
    uv[0] = pPtcl_->add_uv[0];
    uv[1] = pPtcl_->add_uv[1];
    if (p_fix_param->anim_type == 0)
    {
        uv[2] = pPtcl_->add_uv[0] + 1.0f / p_fix_param->h_div;
        uv[3] = pPtcl_->add_uv[1] + 1.0f / p_fix_param->v_div;
    }
    else
    {
        uv[2] = 1.0f + pPtcl_->add_uv[0];
        uv[3] = 1.0f + pPtcl_->add_uv[1];
    }



    if (p_sfx->p_matrix)
    {
        float scaleX = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[0], (*p_sfx->p_matrix)[0]));
        float scaleY = sqrtf(sceVu0InnerProduct((*p_sfx->p_matrix)[1], (*p_sfx->p_matrix)[1]));
        scale[0] = pPtcl_->scale[0] * scaleX;
        scale[1] = pPtcl_->scale[1] * scaleY;
        scale[2] = 1.0f;
        scale[3] = 0.0f;
    }
    else
    {
        sceVu0CopyVector(scale, pPtcl_->scale);
    }



    if (s_mngp->flags.bMillorMode) scale[1] *= -1.0f;

    SfxDraw_DrawSprite_Wld(pos, &scale, pPtcl_->ang[2], &pPtcl_->rgba, &uv, p_fix_param->add_z);












    SfxDraw_SetRenderStateBlock(sb);
}

struct SFX_FPARAM_FIREFLY_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float size;                 /* 20 */
    float move_radius;          /* 24 */
    float speed_limit;          /* 28 */
};

struct EMTR_EXTDAT_FIREFLY_ST_ {
    TEX_MNG *pTex; /* 0 */
};

struct PTCL_EXTDAT_FIREFLY_ST_ {
    sceVu0FVECTOR arrival_pos; /* 0 */
    float next_movcount;       /* 16 */
    float blink_coeff;         /* 20 */
    float scale;               /* 24 */
};

/* derived name: picks the next place a firefly makes for */
static void SetArrival(struct PTCL_DATA_ST_ *p_ptcl)
{
    struct PTCL_EXTDAT_FIREFLY_ST_ *pPtclExDat =
        (struct PTCL_EXTDAT_FIREFLY_ST_ *)p_ptcl->extra_data;

    SfxUtil_CalcRndPos(
        pPtclExDat->arrival_pos, 1,
        &((struct SFX_FPARAM_FIREFLY_ST_ *)p_ptcl->pEmitter->p_fix_param)->move_radius);
    sceVu0AddVector(pPtclExDat->arrival_pos, pPtclExDat->arrival_pos, p_ptcl->pEmitter->matrix[3]);
    pPtclExDat->next_movcount = 5.0f * Rand01();
}
























static void __SFX_InitFireFly(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                              struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_FIREFLY_ST_ *p_fix_param =
        (struct SFX_FPARAM_FIREFLY_ST_ *)p_param->pFixParam;
    int i;
    struct PTCL_DATA_ST_ *p_ptcl;

    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;



    ((struct EMTR_EXTDAT_FIREFLY_ST_ *)p_sfx->extra_data)->pTex = s_aTexMng[p_fix_param->model_id];





    SfxCalc_MakeRotTransMatrix_I(p_sfx->matrix, dsc->loc, dsc->ang, dsc->scale);
    p_sfx->p_matrix = &MRX1;




    p_sfx->lifecnt = p_fix_param->life;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);









    p_ptcl = p_sfx->p_ptcl_top;
    for (i = 0; i < dsc->ptcl_num; i++, p_ptcl = p_ptcl->p_sibling)
    {
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life;

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);


        p_ptcl->n_speed[0] = 0.0f;
        p_ptcl->n_speed[1] = 0.0f;
        p_ptcl->n_speed[2] = 0.0f;
        p_ptcl->n_speed[3] = 0.0f;
        SfxCalc_RotateVector(p_ptcl->n_speed, dsc->ang[0], dsc->ang[1], dsc->ang[2]);
        sceVu0ApplyMatrix(p_ptcl->n_speed, *p_sfx->p_matrix, p_ptcl->n_speed);


        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);
        if (dsc->p_matrix) sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, (*dsc->p_matrix)[3]);
        else sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        p_ptcl->loc[3] = 1.0f;

        p_ptcl->pEmitter = p_sfx;



        {
            struct PTCL_EXTDAT_FIREFLY_ST_ *pPtclExDat = (struct PTCL_EXTDAT_FIREFLY_ST_ *)p_ptcl->extra_data;
            pPtclExDat->blink_coeff = 0.5f + 1.5f * Rand01();
            pPtclExDat->scale = p_fix_param->size * (0.5f + 1.5f * Rand01());
            SetArrival(p_ptcl);
        }



    }
    p_sfx->ptcl_num = i;

}







static void __SFX_ActFireFly(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    struct SFX_FPARAM_FIREFLY_ST_ *p_fix_param = (struct SFX_FPARAM_FIREFLY_ST_ *)p_sfx->p_fix_param;
    unsigned char ii;
    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        struct PTCL_DATA_ST_ *p_ptcl_del;
        struct PTCL_EXTDAT_FIREFLY_ST_ *pPtclExDat =
            (struct PTCL_EXTDAT_FIREFLY_ST_ *)p_ptcl->extra_data;


        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;




        pPtclExDat->next_movcount -= dt_;
        if (pPtclExDat->next_movcount < 0.0f)
        {
            SetArrival(p_ptcl);
        }

        {
            sceVu0FVECTOR dv;
            float spd;
            sceVu0SubVector(dv, pPtclExDat->arrival_pos, p_ptcl->loc);
            sceVu0Normalize(dv, dv);
            sceVu0ScaleVector(dv, dv, 2.0f * dt_);
            sceVu0AddVector(p_ptcl->n_speed, p_ptcl->n_speed, dv);



            spd = sqrtf(sceVu0InnerProduct(p_ptcl->n_speed, p_ptcl->n_speed));
            if (p_fix_param->speed_limit < spd)
            {
                sceVu0Normalize(p_ptcl->n_speed, p_ptcl->n_speed);
                sceVu0ScaleVector(p_ptcl->n_speed, p_ptcl->n_speed, p_fix_param->speed_limit);
            }
        }
        {
            sceVu0FVECTOR vAdd;




            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }


        p_ptcl->cnt++;


        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;

        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}










static void __SFX_DrawFireFly(struct PTCL_EMTR_ST_ *p_sfx) {}






static void __SFX_DrawPtclFireFly(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct PTCL_EXTDAT_FIREFLY_ST_ *pPtclExDat =
        (struct PTCL_EXTDAT_FIREFLY_ST_ *)pPtcl_->extra_data;
    struct EMTR_EXTDAT_FIREFLY_ST_ *pEmtrExDat =
        (struct EMTR_EXTDAT_FIREFLY_ST_ *)p_sfx->extra_data;
    sceVu0FVECTOR scale;
    sceVu0FVECTOR color;

    if (s_mngp->flags.bMillorMode && !SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0))
    {
        return;
    }



    {
        int bOut = !SfxCalc_CheckInsightCamera(pPtcl_->loc);
        if (bOut)
            return;
    }


    scale[0] = pPtclExDat->scale;
    scale[1] = pPtclExDat->scale;
    scale[2] = 1.0f;
    scale[3] = 0.0f;




    sceVu0CopyVector(color, V1);
    color[3] = SfxCalc_Cos(2.0f * SFX_PI * (pPtcl_->cnt / 60.0f * pPtclExDat->blink_coeff));
    if (color[3] < 0.0f) color[3] = 0.0f;



    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        SfxDraw_UseTexture(1);
        SfxDraw_SetBlendType(1);
        SfxDraw_SetTexture(pEmtrExDat->pTex);
        SfxDraw_EnableFog(0);
        SfxDraw_UseST(1);

        SfxDraw_DrawSprite_Wld(pPtcl_->loc, &scale, pPtcl_->ang[2], &color,
                               &(sceVu0FVECTOR){0.0f, 0.0f, 1.0f, 1.0f}, 0.0f);

        SfxDraw_SetRenderStateBlock(sb);
    }



}




















struct SFX_FPARAM_PLUME_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    unsigned short dmy0;        /* 20 */
    unsigned char dmy1;         /* 22 */
    unsigned char bDirRand;     /* 23 */
    float ini_spd[2];           /* 24 */
    float pressure[2];          /* 32 */
    float valance[2];           /* 40 */
    float pitchspd[2];          /* 48 */
};

struct PTCL_EXTDAT_PLUME_ST_ {
    float press_coeff;     /* 0 */
    float valance;         /* 4 */
    float pitch_coeff;     /* 8 */
    unsigned short hModel; /* 12 */
};

static void _SubFunc_Plume_Move(struct PTCL_DATA_ST_ *p_ptcl, float dt_)
{
    struct PTCL_EXTDAT_PLUME_ST_ *pPtclExDat = (struct PTCL_EXTDAT_PLUME_ST_ *)p_ptcl->extra_data;


    float SPEED = sqrtf(sceVu0InnerProduct(p_ptcl->n_speed, p_ptcl->n_speed));
    sceVu0FVECTOR vMovDir;
    sceVu0FMATRIX mrx;


    float C_PRESS = pPtclExDat->press_coeff;



    float C_PITCH_SPD = TURN_TO_RAD(pPtclExDat->pitch_coeff);
    float C_PITCH_VAL = 3.0f * TURN_TO_RAD(pPtclExDat->valance);
    float pitch_mov;
    sceVu0FVECTOR vPress;
    sceVu0FVECTOR vGrav;
    float sign; /* derived name */





    sceVu0Normalize(vMovDir, p_ptcl->n_speed);




    SfxCalc_MakeMatrixFromQtn(mrx, p_ptcl->qtn);
    {





        float grav[4] = {0.0f, 9.8f, 0.0f, 0.0f};
        sceVu0ScaleVector(vGrav, grav, dt_);
    }
    {


        float speed = SPEED + sqrtf(sceVu0InnerProduct(vGrav, vGrav));
        float dot = sceVu0InnerProduct(vMovDir, mrx[1]); float press;
        sign = 0.0f < dot ? 1.0f : -1.0f;
        press = C_PRESS * (speed * fabsf(dot));
        sceVu0ScaleVector(vPress, mrx[1], -1.0f * sign * press);
    }
    {


        float speed = SPEED + sqrtf(sceVu0InnerProduct(vGrav, vGrav));
        float dot = sceVu0InnerProduct(vMovDir, mrx[2]);


        pitch_mov = (0.0f < dot ? 1.0f : -1.0f) * (speed * C_PITCH_SPD);
    }
    {


        float dot = sceVu0InnerProduct(VY, mrx[1]); float rot;
        sign = 0.0f < dot ? -1.0f : 1.0f;
        rot = C_PITCH_VAL * fabsf(dot);





        sceVu0AddVector(p_ptcl->n_speed, p_ptcl->n_speed, vGrav);
        sceVu0AddVector(p_ptcl->n_speed, p_ptcl->n_speed, vPress);




        SFX_ADD_SCALED(p_ptcl->loc, p_ptcl->loc, p_ptcl->n_speed, dt_);
        {
            sceVu0FMATRIX mRot;
            sceVu0FMATRIX mPitch;























            MakeMatrixPYR(mPitch, (sceVu0FVECTOR){(pitch_mov + sign * rot) * dt_, 0.0f, 0.0f, 0.0f});
            SfxCalc_MakeMatrixFromQtn(mRot, p_ptcl->qtn);
            SFX_MUL_MATRIX(mRot, mRot, mPitch);
            SfxCalc_QtnMakeFromMatrix(p_ptcl->qtn, mRot);
        }
    }




}







static void __SFX_InitPlume(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                            struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_PLUME_ST_ *p_fix_param = (struct SFX_FPARAM_PLUME_ST_ *)p_param->pFixParam;
    int i;
    struct PTCL_DATA_ST_ *p_ptcl;


    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;




    sceVu0CopyMatrix(p_sfx->matrix, MRX1);

    p_sfx->p_matrix = &MRX1;




    p_sfx->lifecnt = p_fix_param->life;
    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);









    p_ptcl = p_sfx->p_ptcl_top;
    for (i = 0; i < dsc->ptcl_num; i++, p_ptcl = p_ptcl->p_sibling)
    {
        struct PTCL_EXTDAT_PLUME_ST_ *pPtclExDat =
            (struct PTCL_EXTDAT_PLUME_ST_ *)p_ptcl->extra_data;
        if (!p_ptcl)
            break;

        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life;

        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);



        if (p_fix_param->bDirRand)
        {




            SfxCalc_QtnMakeFromPYR(p_ptcl->qtn, 2.0f * SFX_PI * (Rand01() - 0.5f),
                                   2.0f * SFX_PI * (Rand01() - 0.5f), 0.0f);
        }



        else
        {
            SfxCalc_QtnMakeFromMatrix(p_ptcl->qtn, *dsc->p_matrix);

        }




        SFX_SET_VECTOR(p_ptcl->n_speed, 0.0f, 0.0f, RAND_RANGE(p_fix_param->ini_spd), 0.0f);
        {
            sceVu0FMATRIX mRot;




            SfxCalc_MakeMatrixFromQtn(mRot, p_ptcl->qtn);
            sceVu0ApplyMatrix(p_ptcl->n_speed, mRot, p_ptcl->n_speed);
        }

        sceVu0ApplyMatrix(p_ptcl->n_speed, *p_sfx->p_matrix, p_ptcl->n_speed);



        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);
        if (dsc->p_matrix)
        {
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
            p_ptcl->loc[3] = 1.0f;
            sceVu0ApplyMatrix(p_ptcl->loc, *dsc->p_matrix, p_ptcl->loc);
        }
        else
        {
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, dsc->loc);
        }
        p_ptcl->loc[3] = 1.0f;


        sceVu0CopyVector(p_ptcl->scale, V1);


        sceVu0CopyVector(p_ptcl->rgba, V1);

        p_ptcl->pEmitter = p_sfx;




        pPtclExDat->press_coeff = RAND_RANGE(p_fix_param->pressure);
        pPtclExDat->valance = RAND_RANGE(p_fix_param->valance);
        pPtclExDat->pitch_coeff = RAND_RANGE(p_fix_param->pitchspd);



        pPtclExDat->hModel = SfxMdl_Alloc(p_fix_param->model_id, SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0));
#ifdef VERSION_JPN
        if (pPtclExDat->hModel == MODEL_NONE) SFXDBG_SET_MSG(0, "3D\xD3\xC3\xDE\xD9\x8A\x84\x82\xE8\x93\x96\x82\xC4\x8E\xB8\x94s", 5508);
#else
        if (pPtclExDat->hModel == MODEL_NONE) SFXDBG_SET_MSG(0, "3D\xD3\xC3\xDE\xD9\x8A\x84\x82\xE8\x93\x96\x82\xC4\x8E\xB8\x94s", 5509);
#endif




        if (!p_sfx->bit_flag.disable_draw)
        {
            sceVu0FMATRIX mrx;



            SfxCalc_MakeMatrixFromQtn(mrx, p_ptcl->qtn);



            sceVu0CopyVector(mrx[3], p_ptcl->loc);


            SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);



            SfxMdl_SetMatrix(pPtclExDat->hModel, mrx);
            SfxMdl_SetColor(pPtclExDat->hModel, p_ptcl->rgba[0], p_ptcl->rgba[1], p_ptcl->rgba[2]);
            SfxMdl_SetAlpha(pPtclExDat->hModel, p_ptcl->rgba[3]);
            SfxMdl_SetTexScroll(pPtclExDat->hModel, p_ptcl->add_uv[0], p_ptcl->add_uv[1]);
        }



    }
    p_sfx->ptcl_num = i;

}







static void __SFX_ActPlume(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    unsigned char ii;

    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;



    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        struct PTCL_DATA_ST_ *p_ptcl_del;
        struct PTCL_EXTDAT_PLUME_ST_ *pPtclExDat =
            (struct PTCL_EXTDAT_PLUME_ST_ *)p_ptcl->extra_data;


        if (p_ptcl->lifecnt == 0)
        {
            p_ptcl_del = p_ptcl;
            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;


        _SubFunc_Plume_Move(p_ptcl, dt_);


        p_ptcl->cnt++;


        if (p_ptcl->lifecnt != LIFE_ENDLESS) p_ptcl->lifecnt--;


        if (!p_sfx->bit_flag.disable_draw)
        {
            sceVu0FMATRIX mrx;









            SfxCalc_MakeMatrixFromQtn(mrx, p_ptcl->qtn);



            sceVu0CopyVector(mrx[3], p_ptcl->loc);


            SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
            SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);



            SfxMdl_SetMatrix(pPtclExDat->hModel, mrx);
            SfxMdl_SetColor(pPtclExDat->hModel, p_ptcl->rgba[0], p_ptcl->rgba[1], p_ptcl->rgba[2]);
            SfxMdl_SetAlpha(pPtclExDat->hModel, p_ptcl->rgba[3]);
            SfxMdl_SetTexScroll(pPtclExDat->hModel, p_ptcl->add_uv[0], p_ptcl->add_uv[1]);

        }


        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}










static void __SFX_DrawPlume(struct PTCL_EMTR_ST_ *p_sfx) {}










static void __SFX_DrawPtclPlume(struct PTCL_DATA_ST_ *pPtcl_) {}






static void __SFX_EndPtclPlume(struct PTCL_DATA_ST_ *pPtcl_)
{


    if (((struct PTCL_EXTDAT_PLUME_ST_ *)pPtcl_->extra_data)->hModel != MODEL_NONE)
    {
        SfxMdl_Free(((struct PTCL_EXTDAT_PLUME_ST_ *)pPtcl_->extra_data)->hModel);
    }

}

struct SFX_FPARAM_MODEL2_ST_ {
    unsigned short model_id;    /* 0 */
    short life;                 /* 2 */
    unsigned short life_margin; /* 4 */
    unsigned short type;        /* 6 */
    float area[3];              /* 8 */
    float vel[2];               /* 20 */
    float vel_py[2][2];         /* 28 */
    float pyr[3][2];            /* 44 */
    unsigned char draw_stage;   /* 68 */
    unsigned char h_div;        /* 69 */
    unsigned char v_div;        /* 70 */
    unsigned char anim_type;    /* 71 */
    float cut_or_s;             /* 72 */
    float t;                    /* 76 */
    unsigned char rot_ahead;    /* 80 */
    unsigned char f_scale_sync; /* 81 */
    unsigned short loop;        /* 82 */
    float z_offset;             /* 84 */
};

struct SFX_EXTDAT_MODEL2_ST_ {
    unsigned int frame_count; /* 0 */
    unsigned short model_id;  /* 4 */
};

/* derived name: as UpdateScale_Def */
static void UpdateScale_Model2(struct PTCL_DATA_ST_ *p_ptcl)
{
    struct PTCL_EMTR_ST_ *p_sfx = p_ptcl->pEmitter;
    struct SFX_FPARAM_MODEL2_ST_ *p_fix_param = (struct SFX_FPARAM_MODEL2_ST_ *)p_sfx->p_fix_param;
    float scl[3][2];

    SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), p_ptcl->cnt);
    if (p_fix_param->f_scale_sync)
    {
        p_ptcl->scale[0] = p_ptcl->scale[1] = p_ptcl->scale[2] =
            scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
    }
    else
    {
        SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 4), p_ptcl->cnt);
        SFX_GetSeqParam(scl[2], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 5), p_ptcl->cnt);
        p_ptcl->scale[0] = scl[0][0] + scl[0][1] * (0.01f * p_ptcl->rand[0]);
        p_ptcl->scale[1] = scl[1][0] + scl[1][1] * (0.01f * p_ptcl->rand[1]);
        p_ptcl->scale[2] = scl[2][0] + scl[2][1] * (0.01f * p_ptcl->rand[2]);
    }
}

/* derived name: as UpdateColor_Def */
static void UpdateColor_Model2(struct PTCL_DATA_ST_ *p_ptcl)
{
    struct PTCL_EMTR_ST_ *p_sfx = p_ptcl->pEmitter;
    unsigned char col[4];

    SFX_GetSeqParam(col, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 6), p_ptcl->cnt);
    p_ptcl->rgba[0] = col[0] / 128.0f;
    p_ptcl->rgba[1] = col[1] / 128.0f;
    p_ptcl->rgba[2] = col[2] / 128.0f;
    SFX_GetSeqParam(&col[3], SEQ_U_CHAR, 1, SEQ_KEY(p_sfx, 7), p_ptcl->cnt);
    p_ptcl->rgba[3] = col[3] / 128.0f;
}



























































static void __SFX_InitModel2(struct PTCL_EMTR_ST_ *p_sfx, struct PTCL_DESC_ST_ *dsc,
                             struct SfxObjHeaderSt *p_param)
{
    struct SFX_FPARAM_MODEL2_ST_ *p_fix_param = (struct SFX_FPARAM_MODEL2_ST_ *)p_param->pFixParam;
    struct PTCL_DATA_ST_ *p_ptcl;
    unsigned char ii;


    p_sfx->p_fix_param = p_param->pFixParam;
    p_sfx->p_seq_param = p_param->pSeqParam;



    MakeMatrixScale(p_sfx->matrix, dsc->scale);
    SFX_MUL_MATRIX(p_sfx->matrix, dsc->mRot, p_sfx->matrix);
    sceVu0CopyVector(p_sfx->matrix[3], dsc->loc);

    if (dsc->p_matrix) p_sfx->p_matrix = dsc->p_matrix;


    else
        p_sfx->p_matrix = NULL;








    if (p_fix_param->life < 0) p_sfx->lifecnt = LIFE_ENDLESS;
    else p_sfx->lifecnt = p_fix_param->life + p_fix_param->life_margin;

    p_sfx->p_ptcl_top = _AllocPtcl(dsc->ptcl_num);







    p_ptcl = p_sfx->p_ptcl_top;
    for (ii = 0; ii < dsc->ptcl_num; ii++)
    {
        if (!p_ptcl)
            break;

        p_ptcl->pEmitter = p_sfx;


        if (p_fix_param->life < 0) p_ptcl->lifecnt = LIFE_ENDLESS;
        else p_ptcl->lifecnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);


        p_ptcl->rand[0] = RandSpread(100.0f);
        p_ptcl->rand[1] = RandSpread(100.0f);
        p_ptcl->rand[2] = RandSpread(100.0f);
        p_ptcl->rand[3] = RandSpread(100.0f);








        {
            sceVu0FMATRIX mRot;
            sceVu0FVECTOR spd = {0.0f, 0.0f, RandRange(p_fix_param->vel), 0.0f};
            float ang[2]; /* derived name */

            ang[0] = RandRange(p_fix_param->vel_py[0]);
            ang[1] = RandRange(p_fix_param->vel_py[1]);
            SfxCalc_MakeMatrixFromPYR(mRot, DEG_TO_RAD(ang[0]), DEG_TO_RAD(ang[1]), 0.0f);
            sceVu0ApplyMatrix(p_ptcl->n_speed, mRot, spd);
        }

        {
            float ang[3]; /* derived name */
            ang[0] = RandRange(p_fix_param->pyr[0]);
            ang[1] = RandRange(p_fix_param->pyr[1]);
            ang[2] = RandRange(p_fix_param->pyr[2]);

            SfxCalc_MakeMatrixFromPYR(p_ptcl->mRot, DEG_TO_RAD(ang[0]), DEG_TO_RAD(ang[1]),
                                      DEG_TO_RAD(ang[2]));
        }






















        SfxUtil_CalcRndPos(p_ptcl->loc, p_fix_param->type, p_fix_param->area);


        UpdateScale_Model2(p_ptcl);


        UpdateColor_Model2(p_ptcl);








        {
            struct SFX_EXTDAT_MODEL2_ST_ *p_ext_data =
                (struct SFX_EXTDAT_MODEL2_ST_ *)p_ptcl->extra_data;

            p_ext_data->model_id = SfxMdl_Alloc(p_fix_param->model_id, SFX_ConfirmReflect(p_sfx->sfx_sttdata_idx, 0));
#ifdef VERSION_JPN
            if (p_ext_data->model_id == MODEL_NONE) SFXDBG_SET_MSG(0, "3D\xD3\xC3\xDE\xD9\x8A\x84\x82\xE8\x93\x96\x82\xC4\x8E\xB8\x94s", 5921);
#else
            if (p_ext_data->model_id == MODEL_NONE) SFXDBG_SET_MSG(0, "3D\xD3\xC3\xDE\xD9\x8A\x84\x82\xE8\x93\x96\x82\xC4\x8E\xB8\x94s", 5922);
#endif

            SfxMdl_SetZOffset(p_ext_data->model_id, p_fix_param->z_offset);
        }



        if (!p_sfx->bit_flag.disable_draw)
        {
            _Model2_SetMdlParamToMdlMng(p_ptcl);
        }


        p_ptcl = p_ptcl->p_sibling;
    }
    p_sfx->ptcl_num = ii;

}







static void __SFX_ActModel2(struct PTCL_EMTR_ST_ *p_sfx, float dt_)
{
    struct SFX_FPARAM_MODEL2_ST_ *p_fix_param = (struct SFX_FPARAM_MODEL2_ST_ *)p_sfx->p_fix_param;
#ifdef VERSION_JPN
    struct SFX_EXTDAT_MODEL2_ST_ *p_ext_data = (struct SFX_EXTDAT_MODEL2_ST_ *)p_sfx->extra_data;
#endif
    unsigned char ii;


    int ptcl_num = 0;
    struct PTCL_DATA_ST_ *p_ptcl = p_sfx->p_ptcl_top;
    struct PTCL_DATA_ST_ *p_ptcl_prev = NULL;
    struct PTCL_DATA_ST_ *p_ptcl_top = NULL;
    int calc_gravity = 0;
    sceVu0FVECTOR vec_gravity;




    for (ii = 0; ii < p_sfx->ptcl_num && p_ptcl; ii++)
    {
        int life_cnt = p_ptcl->cnt;
#ifndef VERSION_JPN
        struct SFX_EXTDAT_MODEL2_ST_ *p_ext_data =
            (struct SFX_EXTDAT_MODEL2_ST_ *)p_ptcl->extra_data;
#endif

        if (p_ptcl->lifecnt == 0)
        {
            struct PTCL_DATA_ST_ *p_ptcl_del = p_ptcl;

            if (p_ptcl_prev)
            {
                p_ptcl_prev->p_sibling = p_ptcl->p_sibling;
            }
            p_ptcl = p_ptcl->p_sibling;
            FreePtcl(p_ptcl_del);
            continue;
        }
        if (!p_ptcl_top)
        {
            p_ptcl_top = p_ptcl;
        }
        p_ptcl_prev = p_ptcl;
        ptcl_num++;

        {
            float ang[3];

            switch (p_fix_param->rot_ahead)
            {
            case 0:
                SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);



                p_ptcl->ang[0] += DEG_TO_RAD(ang[0]) * dt_;
                p_ptcl->ang[1] += DEG_TO_RAD(ang[1]) * dt_;
                p_ptcl->ang[2] += DEG_TO_RAD(ang[2]) * dt_;
                INTO_ANGLE_VECTOR(p_ptcl->ang);

                break;
            case 1:

                SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);



                p_ptcl->ang[1] += DEG_TO_RAD(ang[1]) * dt_;
                INTO_ANGLE_VECTOR(p_ptcl->ang);

                break;
            case 2:















                SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);



                p_ptcl->ang[0] += DEG_TO_RAD(ang[0]) * dt_;
                p_ptcl->ang[1] += DEG_TO_RAD(ang[1]) * dt_;
                p_ptcl->ang[2] += DEG_TO_RAD(ang[2]) * dt_;
                INTO_ANGLE_VECTOR(p_ptcl->ang);



                break;

#ifdef VERSION_JPN
            default: SFXDBG_SET_MSG(0, "Invalid angle control type", 6041);
#else
            default: SFXDBG_SET_MSG(0, "Invalid angle control type", 6043);
#endif
                break;
            }
        }

        UpdateScale_Model2(p_ptcl);

        {
            sceVu0FVECTOR vAdd;

            sceVu0ScaleVector(vAdd, p_ptcl->n_speed, dt_);
            sceVu0AddVector(p_ptcl->loc, p_ptcl->loc, vAdd);
        }
        {
            float gravity;





            SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 1), life_cnt);




            if (0.0f != gravity)
            {
                if (!calc_gravity)
                {
                    sceVu0FMATRIX mrx;




                    if (p_sfx->p_matrix) SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, p_sfx->matrix);
                    else sceVu0CopyMatrix(mrx, p_sfx->matrix);

                    sceVu0InversMatrix(mrx, mrx);
                    sceVu0ApplyMatrix(vec_gravity, mrx, VY);
                    calc_gravity = 1;
                }
                SFX_ADD_SCALED(p_ptcl->n_speed, p_ptcl->n_speed, vec_gravity, gravity * dt_);
            }
        }


        UpdateColor_Model2(p_ptcl);











        switch (p_fix_param->anim_type) {
        case 0:
        {
            unsigned short rx = p_fix_param->h_div;
            unsigned short ry = p_fix_param->v_div;
            int curr = p_ext_data->frame_count * p_fix_param->cut_or_s;


            p_ptcl->add_uv[0] = CutToUV(curr % rx, rx);
            p_ptcl->add_uv[1] = CutToUV(curr / rx % ry, ry);

            break; }
        case 1:

            p_ptcl->add_uv[0] = p_ext_data->frame_count * p_fix_param->cut_or_s;
            p_ptcl->add_uv[1] = p_ext_data->frame_count * p_fix_param->t;
            if (1.0f < p_ptcl->add_uv[0]) p_ptcl->add_uv[0] = p_ptcl->add_uv[0] - (int)p_ptcl->add_uv[0];
            if (1.0f < p_ptcl->add_uv[1]) p_ptcl->add_uv[1] = p_ptcl->add_uv[1] - (int)p_ptcl->add_uv[1];
            if (p_ptcl->add_uv[0] < 0.0f) p_ptcl->add_uv[0] = 1.0f + (p_ptcl->add_uv[0] - (int)p_ptcl->add_uv[0]);
            if (p_ptcl->add_uv[1] < 0.0f) p_ptcl->add_uv[1] = 1.0f + (p_ptcl->add_uv[1] - (int)p_ptcl->add_uv[1]);

            break;
        }





        p_ext_data->frame_count++;



        if (p_ptcl->lifecnt != LIFE_ENDLESS)
        {
            p_ptcl->lifecnt--;
        }


        p_ptcl->cnt++;
        if (p_fix_param->loop != 0 && p_fix_param->loop <= p_ptcl->cnt)
        {


            p_ptcl->cnt = 0;
        }








        if (IsDrawable(p_sfx))
        {
            _Model2_SetMdlParamToMdlMng(p_ptcl);

            SfxMdl_EnableDraw(p_ext_data->model_id, 1);
        }

        else
        {
            SfxMdl_EnableDraw(p_ext_data->model_id, 0);
        }


        p_ptcl = p_ptcl->p_sibling;
    }

    p_sfx->p_ptcl_top = p_ptcl_top;
    p_sfx->ptcl_num = ptcl_num;
}

/* derived name: a rotation from the angles of a vector */
static void MakeMatrixPYR(sceVu0FMATRIX mrx, float *ang)
{
    SfxCalc_MakeMatrixFromPYR(mrx, ang[0], ang[1], ang[2]);
}

/* derived name: the same, with a position */
static void MakeMatrixPYRT(sceVu0FMATRIX mrx, float *ang, float *loc)
{
    SfxCalc_MakeMatrixFromPYR(mrx, ang[0], ang[1], ang[2]);
    sceVu0CopyVector(mrx[3], loc);
}























static void _Model2_SetMdlParamToMdlMng(struct PTCL_DATA_ST_ *pPtcl_)
{
    struct PTCL_EMTR_ST_ *p_sfx = pPtcl_->pEmitter;
    struct SFX_EXTDAT_MODEL2_ST_ *p_ext_data = (struct SFX_EXTDAT_MODEL2_ST_ *)pPtcl_->extra_data;
    sceVu0FMATRIX mrx;




    switch (((struct SFX_FPARAM_MODEL2_ST_ *)p_sfx->p_fix_param)->rot_ahead) {
    case 0:
    {
        sceVu0FMATRIX mPYR;

        SfxCalc_MakeMatrixFromPYR(mPYR, pPtcl_->ang[0], pPtcl_->ang[1], pPtcl_->ang[2]);
        SFX_MUL_MATRIX(mrx, pPtcl_->mRot, mPYR);












        sceVu0CopyVector(mrx[3], pPtcl_->loc);

        SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
        if (p_sfx->p_matrix)
        {
            SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);
        }

        break; }
    case 1:
    {
        sceVu0FVECTOR dir;
        sceVu0FVECTOR pos;


        MakeMatrixPYRT(mrx, (sceVu0FVECTOR){0.0f, pPtcl_->ang[1], 0.0f, 0.0f}, pPtcl_->loc);

        SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
        if (p_sfx->p_matrix)
        {
            SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);
        }




        sceVu0CopyVector(dir, mrx[2]);
        sceVu0CopyVector(pos, mrx[3]);
        dir[1] = 0.0f;
        sceVu0Normalize(dir, dir);
        SfxCalc_MakeMatrixFromDir(mrx, dir);
        sceVu0CopyVector(mrx[3], pos);


        break;
    }
    case 2:
    {
        sceVu0FMATRIX mRot;
        sceVu0FMATRIX mCam;

        SFX_SET_MATRIX(mrx, VX, VY, VZ, pPtcl_->loc);


        SFX_MUL_MATRIX(mrx, p_sfx->matrix, mrx);
        if (p_sfx->p_matrix)
        {
            SFX_MUL_MATRIX(mrx, *p_sfx->p_matrix, mrx);
        }









        SfxCalc_MakeMatrixFromPYR(mRot, pPtcl_->ang[0], pPtcl_->ang[1], pPtcl_->ang[2]);
        MakeMatrixPYR(mCam, lpDrawMng->camAng);
        sceVu0ScaleVector(mCam[0], mCam[0], -1.0f);
        sceVu0ScaleVector(mCam[2], mCam[2], -1.0f);
        SFX_MUL_MATRIX(mRot, mCam, mRot);


        sceVu0ScaleVector(mrx[0], mRot[0], sqrtf(sceVu0InnerProduct(p_sfx->matrix[0], p_sfx->matrix[0])));
        sceVu0ScaleVector(mrx[1], mRot[1], sqrtf(sceVu0InnerProduct(p_sfx->matrix[1], p_sfx->matrix[1])));
        sceVu0ScaleVector(mrx[2], mRot[2],
                          sqrtf(sceVu0InnerProduct(p_sfx->matrix[2], p_sfx->matrix[2])));



        break;
    }
    }

    {
        sceVu0FMATRIX mScale;

        SFX_SCALE_MATRIX(mScale, pPtcl_->scale);
        SFX_MUL_MATRIX(mrx, mrx, mScale);
    }


    SfxMdl_SetMatrix(p_ext_data->model_id, mrx);
    SfxMdl_SetColor(p_ext_data->model_id, pPtcl_->rgba[0], pPtcl_->rgba[1], pPtcl_->rgba[2]);
    SfxMdl_SetAlpha(p_ext_data->model_id, pPtcl_->rgba[3]);
    SfxMdl_SetTexScroll(p_ext_data->model_id, pPtcl_->add_uv[0], pPtcl_->add_uv[1]);
}
















































































static void __SFX_EndPtclModel2(struct PTCL_DATA_ST_ *pPtcl_)
{


    if (((struct SFX_EXTDAT_MODEL2_ST_ *)pPtcl_->extra_data)->model_id != MODEL_NONE)
    {
        SfxMdl_Free(((struct SFX_EXTDAT_MODEL2_ST_ *)pPtcl_->extra_data)->model_id);
    }

}
