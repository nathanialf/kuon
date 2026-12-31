#include "SfxMng.h"
#include "../Camera.h"
#include "../Damage.h"
#include "../Dizzy.h"
#include "../Ene.h"
#include "../Game.h"
#include "../Hmd.h"
#include "../Main.h"
#include "../MathUtil.h"
#include "../Memory.h"
#include "../Model.h"
#include "../Sound/SndVoice.h"
#include "PtclMng.h"
#include "Sfx.h"
#include "SfxBugs.h"
#include "SfxCommon.h"
#include "SfxDomanString.h"
#include "SfxFormat.h"
#include "SfxModel.h"
#include "SfxPLight.h"
#include "sce/libpkt.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stdio.h"
#include "sce/string.h"
/* derived names, to the end of the macros */
#define SFX_SEC 0.0166666f /* one step */
#define SFX_PI 3.1415927f
#define ANGLE_PI 3.14159f
#define LIFE_ENDLESS 0x7FFFFFFF
#define PROG_NUM 18
#define PARAM_NUM_MAX 1024
#define WORK_NUM 1024
#define CALL_ENDLESS 0xFFFF
#define PLIGHT_NONE 0xFFFF
#define MODEL_NONE 0xFFFF
#define SND_NONE 80
#define PARTS_ALL ((u_long128) - 1)
#define PARTS_LO(parts) (((unsigned long *)&(parts))[0])
#define PARTS_HI(parts) (((unsigned long *)&(parts))[1])
#define STATE_FREE 0
#define STATE_ALLOC 1
#define STATE_ROOT 2
#define STATE_CHILD 3
#define STATE_DELETE 4
#define SEQ_FLOAT 6
#define SEQ_U_CHAR 1
#define DEG_TO_RAD(deg) (0.01745f * (deg))
#define TURN_TO_RAD(turn) 2.0f * SFX_PI *(float)(turn) /* derived name */
#define RAND_RANGE(range) ((range)[0] + (range)[1] * (Rand01() - 0.5f))
#define SEQ_KEY(p_sfx, no) ((struct SeqQmdVecIPHeadSt *)(p_sfx)->p_seq_param[no].pKeyTop)
#define INTO_ANGLE_VECTOR(ang)                                                                     \
    {                                                                                              \
        (ang)[0] = IntoAngle((ang)[0]);                                                            \
        (ang)[1] = IntoAngle((ang)[1]);                                                            \
        (ang)[2] = IntoAngle((ang)[2]);                                                            \
    }
#define SFX_ADD_SCALED(dst, base, vec, scale)                                                      \
    {                                                                                              \
        sceVu0FVECTOR vt;                                                                          \
        sceVu0ScaleVector(vt, vec, scale);                                                         \
        sceVu0AddVector(dst, vt, base);                                                            \
    }
struct SFX_STATE_ST_ {
    unsigned char state;      /* 0 */
    unsigned char dmy[3];     /* 1 */
    unsigned int cframe : 20; /* 4 */
    unsigned int f_exec : 12;
};
struct SFX_WORK_ST_ {
    unsigned int work[8]; /* 0 */
};
struct SFX_PUBLIC_ST_ {
    sceVu0FVECTOR loc;   /* 0 */
    sceVu0FVECTOR ang;   /* 16 */
    sceVu0FVECTOR scale; /* 32 */
    sceVu0FVECTOR rgba;  /* 48 */
};
struct SFX_DATA_ST_ {
    struct SFX_PUBLIC_ST_ pb;            /* 0 */
    struct SFX_DATA_ST_ *pRoot;          /* 64 */
    struct SfxObjHeaderSt *p_sfx_data;   /* 68 */
    struct SfxFixParamSt *p_fix_param;   /* 72 */
    struct SfxSeqParamSt *p_seq_param;   /* 76 */
    struct SFX_DATA_ST_ *p_parent;       /* 80 */
    struct SFX_DATA_ST_ *p_child;        /* 84 */
    struct SFX_DATA_ST_ *p_sibling;      /* 88 */
    struct SFX_DATA_ST_ *p_prev_sibling; /* 92 */
    sceVu0FMATRIX *p_matrix;             /* 96 */
    sceVu0FMATRIX *p_parent_matrix;      /* 100 */
    void *p_arg;                         /* 104 */
    char *p_data;                        /* 108 */
    unsigned int life_cnt;               /* 112 */
    unsigned int cnt;                    /* 116 */
    int ptcl_handle;                     /* 120 */
    unsigned char atk_no;                /* 124 */
    unsigned char dmg_char_id;           /* 125 */
    struct {
        unsigned char f_independent : 1;
        unsigned char f_disable_draw : 1;
        unsigned char f_disable_draw_by_map : 1;
        unsigned char f_disable_act : 1;
        unsigned char f_disable_act_by_map : 1;
        unsigned char f_dummy : 3;
    } flags; /* 126 */
    unsigned char prog_no; /* 127 */
};
typedef struct SFX_MNG_ST_ {
    int num_max;                       /* 0 */
    int num;                           /* 4 */
    int param_max;                     /* 8 */
    unsigned int frame;                /* 12 */
    struct SFX_DATA_ST_ *p_sfx_buf;    /* 16 */
    struct SFX_DATA_ST_ *p_free;       /* 20 */
    struct SFX_DATA_ST_ *p_free_last;  /* 24 */
    struct SFX_STATE_ST_ *p_sfx_state; /* 28 */
    char *p_param_buf;                 /* 32 */
    struct {
        int num;                                         /* 0 */
        struct SFX_WORK_ST_ *p_work_buff;                /* 4 */
        unsigned int *p_work_flag;                       /* 8 */
    } work_mng;                                          /* 36 */
    struct SfxObjHeaderSt *p_param_table[PARAM_NUM_MAX]; /* 48 */
} SFX_MNG __attribute__((aligned(64)));                  /* derived name */
struct SFX_FUNCTABLE_ST_ {
    int (*initfunc)(struct SFX_DATA_ST_ *p_sfx); /* 0 */
    int (*actfunc)(struct SFX_DATA_ST_ *p_sfx);  /* 4 */
    int (*endfunc)(struct SFX_DATA_ST_ *p_sfx);  /* 8 */
};
/* What burns on a model: per character, two effects and the parts they are set on. */ struct SFX_FIREATTACHDATA_ST_ {
    unsigned short num_data;    /* 0 */
    unsigned short default_sfx; /* 2 */
    short default_skip;         /* 4 */
    struct {
        unsigned short char_id; /* 0 */
        struct {
            unsigned short sfx_idx; /* 0 */
            short skip;             /* 2 */
            u_long128 fParts;       /* 16 */
        } aAttach[2];               /* 16 */
    } aData[64];                    /* 16 */
};
static struct SFX_DATA_ST_ * __SFXMNG_SfxCreateFromData(struct SfxObjHeaderSt *p_sfx_data, float *loc, float *ang, float *scale, sceVu0FMATRIX *p_matrix, void *argp, struct SFX_DATA_ST_ *p_parent, unsigned char dmg_char_id_, unsigned char atk_no_);
static void __SFXMNG_ProcOne(struct SFX_DATA_ST_ *p_sfx, float sec_);
static int __SFXMNG_SfxDelete(struct SFX_DATA_ST_ *p_sfx, int bNotWait_);
static void __SFXMNG_HitObject_EneHit_CallBack(void *pData_, struct _mdlmng *pTarget_);
static char *__SFXMNG_DataAlloc(int size);
static void _InitFireAttachData(void);
static int __SFXMNG_Default_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Default_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Default_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Default2_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Default2_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Default2_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CallEmitter_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CallEmitter_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CallEmitter_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CallSfx_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CallSfx_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_HitObject_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_HitObject_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_HitObject_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Spirit_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Spirit_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Spirit_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_SE_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_SE_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_SE_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_PLight_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_PLight_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_PLight_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Karyu_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Karyu_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Karyu_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_WolfCard_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_WolfCard_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_WolfCard_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CameraVib_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_CameraVib_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Ground_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Ground_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Ground_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_EventCall_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_EventCall_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_WhirlPool_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_WhirlPool_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_WhirlPool_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Plume_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Plume_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Plume_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_DmyPolyHoming_Init(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_DmyPolyHoming_Act(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_DmyPolyHoming_End(struct SFX_DATA_ST_ *p_sfx);
static int __SFXMNG_Bugs_Init(struct SFX_DATA_ST_ *p_sfx);
static SFX_MNG s_SfxMng;
static SFX_MNG *s_pSfxMng = NULL;
static struct SFX_FIREATTACHDATA_ST_ s_fire_attach;
static struct SFX_FUNCTABLE_ST_ s_FuncTable[PROG_NUM] = {
    {NULL, NULL, NULL},
    {__SFXMNG_Default_Init, __SFXMNG_Default_Act, __SFXMNG_Default_End},
    {__SFXMNG_CallEmitter_Init, __SFXMNG_CallEmitter_Act, __SFXMNG_CallEmitter_End},
    {__SFXMNG_CallSfx_Init, __SFXMNG_CallSfx_Act, NULL},
    {__SFXMNG_HitObject_Init, __SFXMNG_HitObject_Act, __SFXMNG_HitObject_End},
    {__SFXMNG_Spirit_Init, __SFXMNG_Spirit_Act, __SFXMNG_Spirit_End},
    {__SFXMNG_Default2_Init, __SFXMNG_Default2_Act, __SFXMNG_Default2_End},
    {__SFXMNG_SE_Init, __SFXMNG_SE_Act, __SFXMNG_SE_End},
    {__SFXMNG_PLight_Init, __SFXMNG_PLight_Act, __SFXMNG_PLight_End},
    {__SFXMNG_Karyu_Init, __SFXMNG_Karyu_Act, __SFXMNG_Karyu_End},
    {__SFXMNG_WolfCard_Init, __SFXMNG_WolfCard_Act, __SFXMNG_WolfCard_End},
    {__SFXMNG_CameraVib_Init, __SFXMNG_CameraVib_Act, NULL},
    {__SFXMNG_Ground_Init, __SFXMNG_Ground_Act, __SFXMNG_Ground_End},
    {__SFXMNG_EventCall_Init, __SFXMNG_EventCall_Act, NULL},
    {__SFXMNG_WhirlPool_Init, __SFXMNG_WhirlPool_Act, __SFXMNG_WhirlPool_End},
    {__SFXMNG_Plume_Init, __SFXMNG_Plume_Act, __SFXMNG_Plume_End},
    {__SFXMNG_DmyPolyHoming_Init, __SFXMNG_DmyPolyHoming_Act, __SFXMNG_DmyPolyHoming_End},
    {__SFXMNG_Bugs_Init, NULL, NULL},
};
/* derived name: an effect's place in the buffer */ static int GetIndex(struct SFX_DATA_ST_ *p_sfx)
{
    if (!p_sfx)
        return 0;
    return p_sfx - s_pSfxMng->p_sfx_buf;
}
/* derived name */ static struct SFX_DATA_ST_ *GetSfx(int index)
{
    return &s_pSfxMng->p_sfx_buf[index];
}
/* derived name */ static struct SFX_STATE_ST_ *GetState(int index)
{
    return &s_pSfxMng->p_sfx_state[index];
}
/* derived name: the handle of the effect at a place of the buffer */ static int MakeHandle(int index)
{
    return (index & 0xFFF) | (s_pSfxMng->p_sfx_state[index].cframe << 12);
}
/* derived name */ static int GetHandle(struct SFX_DATA_ST_ *p_sfx)
{
    if (!p_sfx)
        return -1;
    return MakeHandle(GetIndex(p_sfx));
}
/* derived name: whether the effect a handle was given for still runs */ static int CheckHandle(int handle, int index)
{
    return ((handle >> 12) & 0xFFFFF) == s_pSfxMng->p_sfx_state[index].cframe;
}
/* derived name: 0 to 1 */ static float Rand01(void)
{
    return 1.0f / 65535.0f * (SfxCalc_RandU32() & 0xFFFF);
}
/* derived name */ static int IsAngleOver(float rad)
{
    return rad < -ANGLE_PI || ANGLE_PI < rad;
}
/* derived name */ static float IntoAngle(float rad)
{
    if (IsAngleOver(rad))
        return SfxCalc_IntoAngle_0_2PI(rad) - 2.0f * ANGLE_PI;
    return rad;
}
/* derived name: the middle of a character's height */ static void GetCharCenter(float *center, struct _mdlmng *pChar)
{
    sceVu0SubVector(center, pChar->Pos, (sceVu0FVECTOR){0.0f, 0.5f * pChar->HitHigh, 0.0f, 0.0f});
}
/* derived name */ static void MakeMatrixPYRT(sceVu0FMATRIX mrx, float *ang, float *pos)
{
    SfxCalc_MakeMatrixFromPYR(mrx, ang[0], ang[1], ang[2]);
    sceVu0CopyVector(mrx[3], pos);
}
/* derived name */
static void MakeMatrixQtnT(sceVu0FMATRIX mrx, float *qtn, float *pos)
{
    SfxCalc_MakeMatrixFromQtn(mrx, qtn);
    sceVu0CopyVector(mrx[3], pos);
}
/* derived name: an effect's own data */
static void *AllocData(struct SFX_DATA_ST_ *p_sfx, int size)
{
    p_sfx->p_data = __SFXMNG_DataAlloc(size);
    return p_sfx->p_data;
}
/* derived name */
static float Sign(float x)
{
    if (0.0f < x)
        return 1.0f;
    return -1.0f;
}
/* derived name */
static int IsActive(struct SFX_DATA_ST_ *p_sfx)
{
    return !(p_sfx->flags.f_disable_act || p_sfx->flags.f_disable_act_by_map);
}
void SfxMng_InitSystem(void *p_sfx_data, int num_max_, int allocate, int num_file_)
{ struct SFX_DATA_ST_ *ptr; struct SFX_DATA_ST_ *prev_ptr; int i;
    s_pSfxMng = &s_SfxMng;
    if (allocate) memset(s_pSfxMng, 0, sizeof(SFX_MNG));
    s_pSfxMng->frame = 0;
    s_pSfxMng->num = 0;
    s_pSfxMng->num_max = num_max_;


    if (allocate) s_pSfxMng->p_sfx_state = MemAllocAlign(num_max_ * sizeof(struct SFX_STATE_ST_), 16);

    memset(s_pSfxMng->p_sfx_state, 0, num_max_ * sizeof(struct SFX_STATE_ST_));


    if (allocate) s_pSfxMng->p_sfx_buf = MemAllocAlign(num_max_ * sizeof(struct SFX_DATA_ST_), 16);

    memset(s_pSfxMng->p_sfx_buf, 0, num_max_ * sizeof(struct SFX_DATA_ST_));






    s_pSfxMng->p_free = s_pSfxMng->p_sfx_buf;
    prev_ptr = s_pSfxMng->p_free;



    for (i = 1, ptr = prev_ptr + 1; i < s_pSfxMng->num_max; i++)
    {
        prev_ptr->p_sibling = ptr;
        prev_ptr = ptr;
        ptr++; }

    prev_ptr->p_sibling = NULL;
    s_pSfxMng->p_free_last = prev_ptr;



    s_pSfxMng->work_mng.num = WORK_NUM;
    if (allocate) s_pSfxMng->work_mng.p_work_buff = MemAllocAlign(WORK_NUM * sizeof(struct SFX_WORK_ST_), 16);

    memset(s_pSfxMng->work_mng.p_work_buff, 0, WORK_NUM * sizeof(struct SFX_WORK_ST_));

    if (allocate) s_pSfxMng->work_mng.p_work_flag = MemAllocAlign(WORK_NUM / 8, 16);

    memset(s_pSfxMng->work_mng.p_work_flag, 0, WORK_NUM / 8);







    s_pSfxMng->p_param_buf = p_sfx_data;
    s_pSfxMng->param_max =
        SFX_DataRemap(s_pSfxMng->p_param_buf, s_pSfxMng->p_param_table, num_file_);

    _InitFireAttachData();

}













































int SfxMng_SfxCreate(short sfx_id, float *loc, float *ang, float *scale, sceVu0FMATRIX *p_matrix,
                     void *argp, unsigned char dmg_char_id_, unsigned char atk_no_)
{
    struct SFX_DATA_ST_ *p_sfx;
    struct SfxObjHeaderSt *p_sfx_data;
    int index; /* derived name */


    if (s_pSfxMng->param_max < sfx_id) return -1;



    p_sfx_data = s_pSfxMng->p_param_table[sfx_id];
    if (!p_sfx_data)
    {

        return -1;
    }
    p_sfx = __SFXMNG_SfxCreateFromData(p_sfx_data, loc, ang, scale, p_matrix, argp, NULL,
                                       dmg_char_id_, atk_no_);














    if (!p_sfx)
    {
        if (!p_sfx) SFXDBG_SET_MSG(0, "SFX Create Failed", 435);
        return -1;
    }





    index = GetIndex(p_sfx);
    return MakeHandle(index);

}












































int SfxMng_SetPos(int hSfx_, float *vPos_)
{ int index;
    struct SFX_DATA_ST_ *p_sfx; /* derived name */
    if (hSfx_ == -1) return 0;


    index = hSfx_ & 0xFFF;
    p_sfx = GetSfx(index);
    if (!p_sfx) return 0;
    if (!s_pSfxMng->p_sfx_state[index].state) return 0;
    if (p_sfx->p_parent) return 0;
    if (p_sfx->p_parent_matrix != &MRX1) return 0;

    sceVu0CopyVector(p_sfx->pb.loc, vPos_);
    SfxCalc_MakeRotTransMatrix_I(*p_sfx->p_matrix, p_sfx->pb.loc, p_sfx->pb.ang, p_sfx->pb.scale);

    return 1;

}
/* derived name */
static void SetState(struct SFX_DATA_ST_ *p_sfx, unsigned char state)
{
    s_pSfxMng->p_sfx_state[GetIndex(p_sfx)].state = state;
}

/* derived name */
static struct SFX_DATA_ST_ *AllocSfx(void)
{
    struct SFX_DATA_ST_ *p_sfx;
    struct SFX_STATE_ST_ *p_state;

    if (s_pSfxMng->num >= s_pSfxMng->num_max)
        return NULL;

    p_sfx = s_pSfxMng->p_free;
    s_pSfxMng->num++;
    s_pSfxMng->p_free = s_pSfxMng->p_free->p_sibling;
    p_sfx->p_sibling = NULL;
    if (!s_pSfxMng->p_free)
        s_pSfxMng->p_free_last = NULL;

    p_state = GetState(GetIndex(p_sfx));
    p_state->state = STATE_ALLOC;
    p_state->cframe = s_pSfxMng->frame;
    memset(p_sfx, 0, sizeof(struct SFX_DATA_ST_));

    return p_sfx;
}

/* derived name */
static void FreeSfx(struct SFX_DATA_ST_ *p_sfx)
{
    if (s_pSfxMng->p_free_last)
        s_pSfxMng->p_free_last->p_sibling = p_sfx;
    s_pSfxMng->p_free_last = p_sfx;
    s_pSfxMng->num--;
    memset(s_pSfxMng->p_free_last, 0, sizeof(struct SFX_DATA_ST_));
    if (!s_pSfxMng->p_free)
        s_pSfxMng->p_free = s_pSfxMng->p_free_last;
}

/* derived name */
static void AddChild(struct SFX_DATA_ST_ *p_parent, struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_DATA_ST_ *p_last;
    struct SFX_DATA_ST_ *p_next;

    if (!p_parent || !p_sfx)
        return;
    p_last = p_parent->p_child;
    if (!p_last)
    {
        p_parent->p_child = p_sfx;
        return;
    }
    while ((p_next = p_last->p_sibling))
        p_last = p_next;
    p_last->p_sibling = p_sfx;
    p_sfx->p_prev_sibling = p_last;
}

/* derived name */
static void DataFree(void *ptr, int size)
{
    int cell_num = (size + sizeof(struct SFX_WORK_ST_) - 1) / sizeof(struct SFX_WORK_ST_);
    int index;
    int i;

    if ((char *)ptr < (char *)s_pSfxMng->work_mng.p_work_buff)
        return;
    if ((char *)ptr + cell_num * sizeof(struct SFX_WORK_ST_) >=
        (char *)s_pSfxMng->work_mng.p_work_buff +
            s_pSfxMng->work_mng.num * sizeof(struct SFX_WORK_ST_))
        return;

    index = ((char *)ptr - (char *)s_pSfxMng->work_mng.p_work_buff) / sizeof(struct SFX_WORK_ST_);
    memset(ptr, 0, cell_num * sizeof(struct SFX_WORK_ST_));
    for (i = 0; i < cell_num; i++)
    {
        s_pSfxMng->work_mng.p_work_flag[(index + i) / 32] &= ~(1 << (31 - (index + i) % 32));
    }
}

/* derived name: an effect's own matrix */
static void MatrixFree(sceVu0FMATRIX *p_matrix)
{
    DataFree(p_matrix, sizeof(sceVu0FMATRIX));
}























































void SfxMng_Action(float sec_)
{
    int i;
    struct SFX_STATE_ST_ *p_state;


    p_state = s_pSfxMng->p_sfx_state;
    for (i = 0; i < s_pSfxMng->num_max; i++, p_state++)
    {

        if (p_state->state == STATE_FREE) continue;
        if (p_state->state == STATE_CHILD)
            continue;




        __SFXMNG_ProcOne(&s_pSfxMng->p_sfx_buf[i], sec_);

    }


    p_state = s_pSfxMng->p_sfx_state;
    for (i = 0; i < s_pSfxMng->num_max; i++, p_state++)
    {
        p_state->f_exec = 0;
    }


    s_pSfxMng->frame++;
}







static void __SFXMNG_ProcOne(struct SFX_DATA_ST_ *p_sfx, float sec_)
{
    struct SfxObjHeaderSt *p_sfx_data = p_sfx->p_sfx_data;
    struct SfxObjHeaderSt *p_child_data;
    struct SFX_DATA_ST_ *p_child;

    struct SFX_STATE_ST_ *p_state = &s_pSfxMng->p_sfx_state[GetIndex(p_sfx)];


    if (p_state->state == STATE_FREE) return;
    if (p_state->f_exec == 1) return;
    if (p_sfx->flags.f_disable_act || p_sfx->flags.f_disable_act_by_map) return;


    p_state->f_exec = 1;


    if (p_state->state == STATE_DELETE)
    {
        __SFXMNG_SfxDelete(p_sfx, 0);
        return;
    }

    if (p_sfx->ptcl_handle != -1)
    {

        p_sfx->ptcl_handle = PtclMng_UpdateHandle(p_sfx->ptcl_handle);
    }

    if (p_sfx->life_cnt == 0)
    {
        __SFXMNG_SfxDelete(p_sfx, 0);
        return;
    }

    if (s_FuncTable[p_sfx_data->ProgramId].actfunc && !p_sfx->flags.f_disable_act)
    {
        if (!s_FuncTable[p_sfx_data->ProgramId].actfunc(p_sfx))


            return;
    }


    p_child_data = p_sfx_data->pChild;
    while (p_child_data)
    {
        if (p_child_data->CommonParam.Frame == p_sfx->cnt)
        {
            __SFXMNG_SfxCreateFromData(p_child_data, NULL, NULL, NULL, p_sfx->p_matrix,
                                       p_sfx->p_arg, p_sfx, p_sfx->dmg_char_id, p_sfx->atk_no);








        }

        p_child_data = p_child_data->pSibling;
    }

    p_child = p_sfx->p_child;
    while (p_child)
    {
        __SFXMNG_ProcOne(p_child, sec_);
        p_child = p_child->p_sibling;
    }


    if (p_sfx->life_cnt != LIFE_ENDLESS)
    {
        p_sfx->life_cnt--;
    }


    p_sfx->cnt++;
}














static struct SFX_DATA_ST_ *
__SFXMNG_SfxCreateFromData(struct SfxObjHeaderSt *p_sfx_data, float *loc, float *ang, float *scale,
                           sceVu0FMATRIX *p_matrix, void *argp, struct SFX_DATA_ST_ *p_parent,
                           unsigned char dmg_char_id_, unsigned char atk_no_)
{
    struct SFX_DATA_ST_ *p_sfx; /* derived names */
    int index;


    if (!p_sfx_data) return NULL;


    p_sfx = AllocSfx();
    index = GetIndex(p_sfx);
    if (!p_sfx) return NULL;


    p_sfx->p_sfx_data = p_sfx_data;
    p_sfx->p_fix_param = p_sfx_data->pFixParam;
    p_sfx->p_seq_param = p_sfx_data->pSeqParam;
    p_sfx->prog_no = p_sfx_data->ProgramId;
    p_sfx->p_parent = p_parent;
    p_sfx->p_arg = argp;
    p_sfx->cnt = 0;
    p_sfx->ptcl_handle = -1;
    p_sfx->dmg_char_id = dmg_char_id_;
    p_sfx->atk_no = atk_no_;
    p_sfx->pRoot = p_parent ? p_parent->pRoot : p_sfx;
    if (loc) sceVu0CopyVector(p_sfx->pb.loc, loc);
    else sceVu0CopyVector(p_sfx->pb.loc, VW);
    if (ang) sceVu0CopyVector(p_sfx->pb.ang, ang);
    else sceVu0CopyVector(p_sfx->pb.ang, VW);
    if (scale) sceVu0CopyVector(p_sfx->pb.scale, scale);
    else sceVu0CopyVector(p_sfx->pb.scale, V1);

    if (p_parent)
    {


        AddChild(p_parent, p_sfx);
        s_pSfxMng->p_sfx_state[index].state = STATE_CHILD;
        p_sfx->p_parent_matrix = p_parent->p_matrix;
    }

    else
    {
        s_pSfxMng->p_sfx_state[index].state = STATE_ROOT;
        if (p_matrix) p_sfx->p_parent_matrix = p_matrix;
        else p_sfx->p_parent_matrix = &MRX1;
    }

    if (p_sfx_data->ProgramId < PROG_NUM)
    {

        if (s_FuncTable[p_sfx_data->ProgramId].initfunc)
        {
            if (!s_FuncTable[p_sfx_data->ProgramId].initfunc(p_sfx))
            {
                __SFXMNG_SfxDelete(p_sfx, 1);
                return NULL;
            }
        }
    }


    __SFXMNG_ProcOne(p_sfx, 0.0f);

    return p_sfx;
}










static int __SFXMNG_SfxDelete(struct SFX_DATA_ST_ *p_sfx, int bNotWait_)
{
    struct SfxObjHeaderSt *p_sfx_data = p_sfx->p_sfx_data;
    int child_num = 0;
    struct SFX_DATA_ST_ *p_sibling;
    struct SFX_DATA_ST_ *p_sibling_del;
    int index; /* derived name */
    if (!p_sfx) return 0;





    index = GetIndex(p_sfx);
    if (s_pSfxMng->p_sfx_state[index].state == STATE_FREE) return 1;


    if (p_sfx->p_child)
    {
        p_sibling = p_sfx->p_child->p_sibling;


        while (p_sibling)
        {
            p_sibling_del = p_sibling;

            p_sibling = p_sibling->p_sibling;
            if (!__SFXMNG_SfxDelete(p_sibling_del, bNotWait_))
            {
                child_num++;
            }
        }

        if (!__SFXMNG_SfxDelete(p_sfx->p_child, bNotWait_))
        {
            child_num++;
        }
    }


    if (child_num)
    {
        s_pSfxMng->p_sfx_state[index].state = STATE_DELETE;
        return 0;
    }


    if (s_FuncTable[p_sfx_data->ProgramId].endfunc)
    {
        if (!s_FuncTable[p_sfx_data->ProgramId].endfunc(p_sfx))
        {
            s_pSfxMng->p_sfx_state[index].state = STATE_DELETE;

            return 0;
        }
    }


    if (p_sfx->ptcl_handle != -1)
    {
        if (bNotWait_)
        {

            PtclMng_SfxFreeAll(p_sfx->ptcl_handle);

            p_sfx->ptcl_handle = -1;
        }


        else
        {
            p_sfx->ptcl_handle = PtclMng_UpdateHandle(p_sfx->ptcl_handle);
            if (p_sfx->ptcl_handle != -1)
            {

                s_pSfxMng->p_sfx_state[index].state = STATE_DELETE;
                return 0;
            }
        }
    }


    if (p_sfx->p_parent && p_sfx->p_parent->p_child == p_sfx)
    {
        p_sfx->p_parent->p_child = p_sfx->p_sibling;
    }


    if (p_sfx->p_sibling) p_sfx->p_sibling->p_prev_sibling = p_sfx->p_prev_sibling;
    if (p_sfx->p_prev_sibling) p_sfx->p_prev_sibling->p_sibling = p_sfx->p_sibling;


    if (p_sfx->p_matrix)
    {
        MatrixFree(p_sfx->p_matrix);
        p_sfx->p_matrix = NULL;
    }

    FreeSfx(p_sfx);
    s_pSfxMng->p_sfx_state[index].state = STATE_FREE;

    return 1;
}










































































































































































































































int SfxMng_Kill(int handle)
{
    int index;
    if (handle == -1) return 0;


    index = handle & 0xFFF;



    if (((handle >> 12) & 0xFFFFF) != s_pSfxMng->p_sfx_state[index].cframe)
        return 0;



    return __SFXMNG_SfxDelete(GetSfx(index), 0);
}










void SfxMng_DeleteAll(int bImmediately_)
{ int i;
    struct SFX_DATA_ST_ *p_sfx; /* derived name */
    if (!s_pSfxMng)
        return;


    for (i = 0; i < s_pSfxMng->num_max; i++)
    {

        p_sfx = GetSfx(i);
        if (p_sfx)
        {








            __SFXMNG_SfxDelete(p_sfx, bImmediately_);
        }



    }



}

int SfxMng_AttachMatrix(int hSfx_, sceVu0FMATRIX mrx_)
{
    int index;









    if (hSfx_ == -1) return 0;


    index = hSfx_ & 0xFFF;




    if (!CheckHandle(hSfx_, index)) return 1;


    GetSfx(index)->p_parent_matrix = (sceVu0FMATRIX *)mrx_;











    return 1;
}





























































int SfxMng_EnableDraw(int hSfx_, int bEnable_, int bApplySibling_, unsigned short ctrl_)
{ int index; struct SFX_DATA_ST_ *p_sfx; /* derived names */
    int next;
    if (hSfx_ == -1) return 0;


    index = hSfx_ & 0xFFF;




    if (!CheckHandle(hSfx_, index)) return 0;


    p_sfx = GetSfx(index);
    if (p_sfx->ptcl_handle != -1)
    {
        PtclMng_EnableDraw(p_sfx->ptcl_handle, bEnable_, ctrl_);
    }


    switch (ctrl_) {
    case 0:
        p_sfx->flags.f_disable_draw = !bEnable_;
        break;
    case 1:
        p_sfx->flags.f_disable_draw_by_map = !bEnable_;


        break;
    }


    if (p_sfx->prog_no == 8)
    {




        if (s_FuncTable[p_sfx->p_sfx_data->ProgramId].actfunc && !p_sfx->flags.f_disable_act)
        {
            s_FuncTable[p_sfx->p_sfx_data->ProgramId].actfunc(p_sfx);
        }
    }



    if (p_sfx->p_child)
    {
        next = GetIndex(p_sfx->p_child);
        SfxMng_EnableDraw(MakeHandle(next), bEnable_, 1, ctrl_);
    }


    if (bApplySibling_)
    {
        if (p_sfx->p_sibling)
        {
            next = GetIndex(p_sfx->p_sibling);
            SfxMng_EnableDraw(MakeHandle(next), bEnable_, 1, ctrl_);
        }
    }


    return 1;
}















































int SfxMng_EnableAction(int hSfx_, int bEnable_, int bApplySibling_, unsigned short ctrl_)
{ int index; struct SFX_DATA_ST_ *p_sfx; /* derived names */
    int next;
    if (hSfx_ == -1) return 0;


    index = hSfx_ & 0xFFF;



    if (!CheckHandle(hSfx_, index)) return 0;




    p_sfx = GetSfx(index);





    if (p_sfx->ptcl_handle != -1)
    {
        PtclMng_EnableAction(p_sfx->ptcl_handle, bEnable_, ctrl_);
    }

    switch (ctrl_) {
    case 0:
        p_sfx->flags.f_disable_act = !bEnable_;
        break;
    case 1:
        p_sfx->flags.f_disable_act_by_map = !bEnable_;


        break;
    }



    if (p_sfx->prog_no == 7)
    {

        if (s_FuncTable[p_sfx->p_sfx_data->ProgramId].actfunc)
        {
            s_FuncTable[p_sfx->p_sfx_data->ProgramId].actfunc(p_sfx);
        }
    }



    if (p_sfx->p_child)
    {
        next = GetIndex(p_sfx->p_child);
        SfxMng_EnableAction(MakeHandle(next), bEnable_, 1, ctrl_);
    }


    if (bApplySibling_)
    {
        if (p_sfx->p_sibling)
        {
            next = GetIndex(p_sfx->p_sibling);
            SfxMng_EnableAction(MakeHandle(next), bEnable_, 1, ctrl_);
        }
    }



    return 1;
}

/* derived name: the state of the effect a handle was given for; the line table gives the call one line */
static unsigned char StateOf(int handle, unsigned short index)
{
    if (((handle >> 12) & 0xFFFFF) != s_pSfxMng->p_sfx_state[index].cframe)
        return STATE_FREE;
    return s_pSfxMng->p_sfx_state[index].state;
}

















































unsigned char SfxMng_GetSfxState(int hSfx_)
{

    return StateOf(hSfx_, hSfx_ & 0xFFF);

}






void SfxMng_DeleteBySfxIdx(unsigned short sfx_idx_)
{
    int i;
    struct SFX_STATE_ST_ *p_state = s_pSfxMng->p_sfx_state; int handle; /* derived names */
    for (i = 0; i < s_pSfxMng->num_max; i++, p_state++)
    {
        if (p_state->state == STATE_ROOT)
        {

            if (sfx_idx_ == GetSfx(i)->p_sfx_data->CommonParam.sfx_idx)
            {
                handle = GetHandle(GetSfx(i));
                SfxMng_Kill(handle);
            }
        }
    }
}










































































static char *__SFXMNG_DataAlloc(int size)
{
    int ii;
    int cell_num = (size + sizeof(struct SFX_WORK_ST_) - 1) / sizeof(struct SFX_WORK_ST_);
    unsigned int flag = 1;
    unsigned int bit_flag;
    int jj;
    int kk;

    for (ii = 0; ii < cell_num - 1; ii++)
    {
        flag <<= 1;
        flag |= 1;
    }

    for (ii = 0; ii < s_pSfxMng->work_mng.num / 32; ii++)
    {
        if (s_pSfxMng->work_mng.p_work_flag[ii] != 0xFFFFFFFF)
        {
            bit_flag = s_pSfxMng->work_mng.p_work_flag[ii];


            for (jj = cell_num - 1, kk = 0; jj < 32; jj++, kk++)
            {
                if (!(flag & (bit_flag >> (31 - jj))))
                {


                    s_pSfxMng->work_mng.p_work_flag[ii] |= flag << (31 - jj);




                    return (char *)&s_pSfxMng->work_mng.p_work_buff[ii * 32 + kk];
                }
            }
        }
    }




    return NULL;
}

struct SFX_FPARAM_DEF_ST_ {
    unsigned int life;        /* 0 */
    unsigned int life_margin; /* 4 */
    float ang[2][2];          /* 8 */
    float spd[2];             /* 24 */
    float offset[3];          /* 32 */
    unsigned char bScaleSync; /* 44 */
    unsigned char dmy;        /* 45 */
    unsigned short dmy1;      /* 46 */
    unsigned int dmy2;        /* 48 */
};

struct SFX_DATA_DEF_ST_ {
    sceVu0FVECTOR n_speed; /* 0 */
};

/* derived name */
static void UpdateScale(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_DEF_ST_ *p_fix_param = (struct SFX_FPARAM_DEF_ST_ *)p_sfx->p_fix_param;
    float scl[3][2];

    SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 4), p_sfx->cnt);
    if (p_fix_param->bScaleSync)
    {
        p_sfx->pb.scale[0] = p_sfx->pb.scale[1] = p_sfx->pb.scale[2] = scl[0][0];
    }
    else
    {
        SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 5), p_sfx->cnt);
        SFX_GetSeqParam(scl[2], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 6), p_sfx->cnt);
        p_sfx->pb.scale[0] = scl[0][0];
        p_sfx->pb.scale[1] = scl[1][0];
        p_sfx->pb.scale[2] = scl[2][0];
    }
}







































































static int __SFXMNG_Default_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_DEF_ST_ *p_fix_param = (struct SFX_FPARAM_DEF_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_DEF_ST_ *p_sfx_data;



    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) SFXDBG_SET_MSG(0, "Failed to alloc matrix.", 1862);
    if (!p_sfx->p_matrix) return 0;


    p_sfx_data = (struct SFX_DATA_DEF_ST_ *)AllocData(p_sfx, sizeof(struct SFX_DATA_DEF_ST_));
    if (!p_sfx_data) return 0;










    p_sfx->life_cnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);




    p_sfx->pb.ang[0] += DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[0]));
    p_sfx->pb.ang[1] += DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[1]));
    INTO_ANGLE_VECTOR(p_sfx->pb.ang);





    p_sfx->pb.loc[0] += p_fix_param->offset[0];
    p_sfx->pb.loc[1] += p_fix_param->offset[1];
    p_sfx->pb.loc[2] += p_fix_param->offset[2];




    sceVu0CopyVector(p_sfx_data->n_speed, V0);
    p_sfx_data->n_speed[2] = RAND_RANGE(p_fix_param->spd);
    {
        sceVu0FMATRIX mrx;


        SfxCalc_MakeRotTransMatrix_I(mrx, p_sfx->pb.loc, p_sfx->pb.ang, p_sfx->pb.scale);
        sceVu0ApplyMatrix(p_sfx_data->n_speed, mrx, p_sfx_data->n_speed);
    }



    return 1;
}




static int __SFXMNG_Default_Act(struct SFX_DATA_ST_ *p_sfx)
{
    int life_cnt = p_sfx->cnt;

    struct SFX_DATA_DEF_ST_ *p_sfx_data = (struct SFX_DATA_DEF_ST_ *)p_sfx->p_data;

    {
        float ang[3];


        SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 3), life_cnt);



        p_sfx->pb.ang[0] += SFX_SEC * DEG_TO_RAD(ang[0]);
        p_sfx->pb.ang[1] += SFX_SEC * DEG_TO_RAD(ang[1]);
        p_sfx->pb.ang[2] += SFX_SEC * DEG_TO_RAD(ang[2]);
        INTO_ANGLE_VECTOR(p_sfx->pb.ang);
    }


    UpdateScale(p_sfx);



    SFX_ADD_SCALED(p_sfx->pb.loc, p_sfx->pb.loc, p_sfx_data->n_speed, SFX_SEC);

    {
        sceVu0FVECTOR vec;
        float acc[2];



        SFX_GetSeqParam(acc, SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 1), life_cnt);



        SfxCalc_Angle2VectorZXY(vec, p_sfx->pb.ang);
        SFX_ADD_SCALED(p_sfx_data->n_speed, p_sfx_data->n_speed, vec, SFX_SEC * acc[0]);
    }
    {
        float gravity;


        SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 2), life_cnt);



        p_sfx_data->n_speed[1] += SFX_SEC * gravity * life_cnt;
    }



    SfxCalc_MakeRotTransMatrix_I(*p_sfx->p_matrix, p_sfx->pb.loc, p_sfx->pb.ang, p_sfx->pb.scale);
    if (p_sfx->p_parent_matrix)
    {

        SFX_MUL_MATRIX(*p_sfx->p_matrix, *p_sfx->p_parent_matrix, *p_sfx->p_matrix);
    }


    return 1;
}




static int __SFXMNG_Default_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {

        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_DEF_ST_));
        p_sfx->p_data = NULL;
    }
    return 1;
}
































































struct SFX_FPARAM_DEF2_ST_ {
    unsigned int life;        /* 0 */
    unsigned int life_margin; /* 4 */
    float ang[2][2];          /* 8 */
    float dmy[6];             /* 24 */
    float spd[2];             /* 48 */
    unsigned char dir_ctrl;   /* 56 */
};

struct SFX_DATA_DEF2_ST_ {
    sceVu0FVECTOR vSpd; /* 0 */
};

static int __SFXMNG_Default2_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_DEF2_ST_ *p_fix_param = (struct SFX_FPARAM_DEF2_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_DEF2_ST_ *p_sfx_data;


    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) SFXDBG_SET_MSG(0, "Failed to alloc matrix.", 2077);
    if (!p_sfx->p_matrix) return 0;


    p_sfx_data = (struct SFX_DATA_DEF2_ST_ *)AllocData(p_sfx, sizeof(struct SFX_DATA_DEF2_ST_));
    if (!p_sfx_data) return 0;









    p_sfx->life_cnt = p_fix_param->life + p_fix_param->life_margin * (Rand01() - 0.5f);




    switch (p_fix_param->dir_ctrl) {
    case 0:

        p_sfx->pb.ang[0] += DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[0]));
        p_sfx->pb.ang[1] += DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[1]));
        INTO_ANGLE_VECTOR(p_sfx->pb.ang);
        break;
    case 1:
        break;





    case 2:
        break;
    }




    switch (p_fix_param->dir_ctrl)
    {
    case 0:
        p_sfx_data->vSpd[0] = 0.0f;
        p_sfx_data->vSpd[1] = 0.0f;
        p_sfx_data->vSpd[2] = RAND_RANGE(p_fix_param->spd);
        p_sfx_data->vSpd[3] = 0.0f;
        break;
    case 1:
        break;
    case 2:
        break;
    }

    {
        sceVu0FMATRIX mrx;

        SfxCalc_MakeRotTransMatrix_I(mrx, p_sfx->pb.loc, p_sfx->pb.ang, p_sfx->pb.scale);
        sceVu0ApplyMatrix(p_sfx_data->vSpd, mrx, p_sfx_data->vSpd);
    }


    return 1;
}




static int __SFXMNG_Default2_Act(struct SFX_DATA_ST_ *p_sfx)
{
    int life_cnt = p_sfx->cnt;

    struct SFX_DATA_DEF2_ST_ *p_sfx_data = (struct SFX_DATA_DEF2_ST_ *)p_sfx->p_data;

    {
        float ang[3];



        SFX_GetSeqParam(ang, SEQ_FLOAT, 3, SEQ_KEY(p_sfx, 2), life_cnt);



        p_sfx->pb.ang[0] += SFX_SEC * DEG_TO_RAD(ang[0]);
        p_sfx->pb.ang[1] += SFX_SEC * DEG_TO_RAD(ang[1]);
        p_sfx->pb.ang[2] += SFX_SEC * DEG_TO_RAD(ang[2]);
        INTO_ANGLE_VECTOR(p_sfx->pb.ang);
    }

    {
        float scl[3][2];



















        SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 3), life_cnt);



        SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 4), life_cnt);



        SFX_GetSeqParam(scl[2], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 5), life_cnt);




        p_sfx->pb.scale[0] = scl[0][0];
        p_sfx->pb.scale[1] = scl[1][0];
        p_sfx->pb.scale[2] = scl[2][0];
    }
    {
        sceVu0FVECTOR vDs;


        sceVu0ScaleVector(vDs, p_sfx_data->vSpd, SFX_SEC);
        sceVu0AddVector(p_sfx->pb.loc, p_sfx->pb.loc, vDs);
    }
    {
        sceVu0FVECTOR vAdd;
        float accel[2];



        SFX_GetSeqParam(accel, SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 0), life_cnt);




        SfxCalc_Angle2VectorZXY(vAdd, p_sfx->pb.ang);



        sceVu0ScaleVector(vAdd, vAdd, SFX_SEC * (accel[0] + accel[1]));
        sceVu0AddVector(p_sfx_data->vSpd, p_sfx_data->vSpd, vAdd);
    }
    {
        float gravity;



        SFX_GetSeqParam(&gravity, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 1), life_cnt);



        p_sfx_data->vSpd[1] += SFX_SEC * gravity;
    }


    SfxCalc_MakeRotTransMatrix_I(*p_sfx->p_matrix, p_sfx->pb.loc, p_sfx->pb.ang, p_sfx->pb.scale);
    if (p_sfx->p_parent_matrix)
    {

        SFX_MUL_MATRIX(*p_sfx->p_matrix, *p_sfx->p_parent_matrix, *p_sfx->p_matrix);
    }

    return 1;
}




static int __SFXMNG_Default2_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {

        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_DEF2_ST_));
        p_sfx->p_data = NULL;
    }
    return 1;
}












struct SFX_FPARAM_CE_ST_ {
    unsigned int id;            /* 0 */
    int life;                   /* 4 */
    unsigned int frame;         /* 8 */
    unsigned int num;           /* 12 */
    unsigned short independent; /* 16 */
    unsigned short kill_ptcl;   /* 18 */
    float loc[3];               /* 20 */
    float ang[3];               /* 32 */
    unsigned short call_num;    /* 44 */
    short gen_rnd;              /* 46 */
};

struct SFX_DATA_CE_ST_ {
    unsigned short gen_wait; /* 0 */
    unsigned short call_num; /* 2 */
};

static int __SFXMNG_CallEmitter_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_CE_ST_ *p_fix_param = (struct SFX_FPARAM_CE_ST_ *)p_sfx->p_fix_param;


    p_sfx->p_data = __SFXMNG_DataAlloc(sizeof(struct SFX_DATA_CE_ST_));
    if (!p_sfx->p_data)
    {
        SFXDBG_SET_MSG(0, "DataAlloc Failed", 2304);
        return 0;
    }




    if (p_fix_param->life < 0) p_sfx->life_cnt = LIFE_ENDLESS;
    else p_sfx->life_cnt = p_fix_param->life;

    p_sfx->flags.f_independent = p_fix_param->independent;



    {
        struct SFX_DATA_CE_ST_ *p_sfx_data = (struct SFX_DATA_CE_ST_ *)p_sfx->p_data;
        p_sfx_data->gen_wait = 0;
        p_sfx_data->call_num = p_fix_param->call_num;
    }















    return 1;
}






static int __SFXMNG_CallEmitter_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_CE_ST_ *p_fix_param = (struct SFX_FPARAM_CE_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_CE_ST_ *p_sfx_data = (struct SFX_DATA_CE_ST_ *)p_sfx->p_data;


    if (p_sfx_data->gen_wait == 0 && 0 < p_sfx_data->call_num)
    {
        struct PTCL_DESC_ST_ desc;
        sceVu0FVECTOR add_loc;
        sceVu0FMATRIX mRot;
        int handle;
        int next;







        memset(&desc, 0, sizeof(desc));
        desc.prog_no = p_fix_param->id;
        desc.prev_ptcl = p_sfx->ptcl_handle;
        desc.ptcl_num = p_fix_param->num;
        desc.sfx_sttdata_idx = p_sfx->p_sfx_data->CommonParam.sfx_idx;



























































        if (p_sfx->flags.f_independent)
        {





            add_loc[0] = p_fix_param->loc[0];
            add_loc[1] = p_fix_param->loc[1];
            add_loc[2] = p_fix_param->loc[2];
            add_loc[3] = 1.0f;
            sceVu0ApplyMatrix(desc.loc, *p_sfx->p_parent_matrix, add_loc);


            SfxCalc_PYRfromRotMatrix(*p_sfx->p_parent_matrix, &desc.ang[0], &desc.ang[1], &desc.ang[2]);
            desc.ang[0] += DEG_TO_RAD(p_fix_param->ang[0]);
            desc.ang[1] += DEG_TO_RAD(p_fix_param->ang[1]);
            desc.ang[2] += DEG_TO_RAD(p_fix_param->ang[2]);
            INTO_ANGLE_VECTOR(desc.ang);










            sceVu0CopyMatrix(desc.mRot, *p_sfx->p_parent_matrix);
            sceVu0Normalize(desc.mRot[0], desc.mRot[0]);
            sceVu0Normalize(desc.mRot[1], desc.mRot[1]);
            sceVu0Normalize(desc.mRot[2], desc.mRot[2]);
            sceVu0CopyVector(desc.mRot[3], VW);




            if (p_sfx->p_parent) sceVu0CopyVector(desc.scale, p_sfx->p_parent->pb.scale);
            else { SFX_SET_VECTOR(desc.scale, 1.0f, 1.0f, 1.0f, 0.0f); }

            desc.p_matrix = NULL;
        }

        else
        {
            desc.loc[0] = p_fix_param->loc[0];
            desc.loc[1] = p_fix_param->loc[1];
            desc.loc[2] = p_fix_param->loc[2];
            desc.loc[3] = 1.0f;
            desc.ang[0] = DEG_TO_RAD(p_fix_param->ang[0]);
            desc.ang[1] = DEG_TO_RAD(p_fix_param->ang[1]);
            desc.ang[2] = DEG_TO_RAD(p_fix_param->ang[2]);
            desc.ang[3] = 0.0f;
            desc.scale[0] = desc.scale[1] = desc.scale[2] = 1.0f;



            INTO_ANGLE_VECTOR(desc.ang);


            sceVu0CopyMatrix(desc.mRot, MRX1);

            desc.p_matrix = p_sfx->p_parent_matrix;
        }





        SfxCalc_MakeMatrixFromPYR(mRot, p_fix_param->ang[0], p_fix_param->ang[1], p_fix_param->ang[2]);
        SFX_MUL_MATRIX(desc.mRot, desc.mRot, mRot);



        desc.flag.disable_draw_scr = p_sfx->flags.f_disable_draw;
        desc.flag.disable_draw_map = p_sfx->flags.f_disable_draw_by_map;




        handle = PtclMng_SfxCreate(&desc);
        if (p_sfx->ptcl_handle == -1)
        {
            p_sfx->ptcl_handle = handle;
        }



        if (p_fix_param->frame)
        {
            next = p_fix_param->frame - 1;
            if (0 < p_fix_param->gen_rnd) next += p_fix_param->gen_rnd * (Rand01() - 0.5f);
            p_sfx_data->gen_wait = 0 < next ? (unsigned short)next : 0;
        }

        else
        {
            p_sfx_data->gen_wait = CALL_ENDLESS;
        }


        if (p_sfx_data->call_num != CALL_ENDLESS)
        {
            p_sfx_data->call_num--;
        }
    }

    else
    {
        if (p_fix_param->frame) p_sfx_data->gen_wait--;
    }

    return 1;
}






static int __SFXMNG_CallEmitter_End(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_CE_ST_ *p_fix_param = (struct SFX_FPARAM_CE_ST_ *)p_sfx->p_fix_param;



    if (p_sfx->ptcl_handle != -1 && p_fix_param->kill_ptcl == 1)
    {


        if (!PtclMng_SfxFreeAll(p_sfx->ptcl_handle))
        {
            p_sfx->ptcl_handle = -1;
        }
    }


    if (p_sfx->p_data)
    {
        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_CE_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}












typedef struct {
    unsigned int id;            /* 0 */
    int life;                   /* 4 */
    unsigned int frame;         /* 8 */
    unsigned int num;           /* 12 */
    unsigned short independent; /* 16 */
    unsigned short kill_ptcl;   /* 18 */
    float loc[3];               /* 20 */
    float ang[3];               /* 32 */
    unsigned short call_num;    /* 44 */
    short gen_rnd;              /* 46 */
} SFX_FPARAM_CALLSFX;           /* derived name */

struct SFX_DATA_CALLSFX_ST_ {
    unsigned short gen_wait; /* 0 */
    unsigned short call_num; /* 2 */
};

static int __SFXMNG_CallSfx_Init(struct SFX_DATA_ST_ *p_sfx)
{
    SFX_FPARAM_CALLSFX *p_fix_param = (SFX_FPARAM_CALLSFX *)p_sfx->p_fix_param;



    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) return 0;

    MakeMatrixPYRT(*p_sfx->p_matrix, p_sfx->pb.ang, p_sfx->pb.loc);



    p_sfx->p_data = __SFXMNG_DataAlloc(sizeof(struct SFX_DATA_CALLSFX_ST_));
    if (!p_sfx->p_data)
    {
        SFXDBG_SET_MSG(0, "DataAlloc Failed", 2622);
        return 0;
    }



    if (p_fix_param->life < 0) p_sfx->life_cnt = LIFE_ENDLESS;
    else p_sfx->life_cnt = p_fix_param->life;
    p_sfx->flags.f_independent = p_fix_param->independent;



    {
        struct SFX_DATA_CALLSFX_ST_ *p_sfx_data = (struct SFX_DATA_CALLSFX_ST_ *)p_sfx->p_data;
        p_sfx_data->gen_wait = 0;
        p_sfx_data->call_num = p_fix_param->call_num;
    }

    return 1;
}




static int __SFXMNG_CallSfx_Act(struct SFX_DATA_ST_ *p_sfx)
{
    SFX_FPARAM_CALLSFX *p_fix_param = (SFX_FPARAM_CALLSFX *)p_sfx->p_fix_param;
    struct SFX_DATA_CALLSFX_ST_ *pExData = (struct SFX_DATA_CALLSFX_ST_ *)p_sfx->p_data;





    if (pExData->gen_wait == 0 && 0 < pExData->call_num)
    {
        int ii;
        struct SFX_DATA_ST_ *p_parent;
        sceVu0FVECTOR loc;
        sceVu0FVECTOR ang;
        sceVu0FVECTOR scale;

        struct SfxObjHeaderSt *p_sfx_data = s_pSfxMng->p_param_table[p_fix_param->id];


        if (p_sfx->p_parent && p_sfx->flags.f_independent)
        {

            if (p_sfx->p_parent_matrix)
            {
                sceVu0FVECTOR offset;

                offset[0] = p_fix_param->loc[0];
                offset[1] = p_fix_param->loc[1];
                offset[2] = p_fix_param->loc[2];
                offset[3] = 1.0f;

                sceVu0ApplyMatrix(loc, *p_sfx->p_parent_matrix, offset);
                SfxCalc_Vector2Angle(ang, (*p_sfx->p_parent_matrix)[2]);
            }
            else
            {
                sceVu0CopyVector(loc, p_sfx->pb.loc);
                sceVu0CopyVector(ang, p_sfx->pb.ang);

                loc[0] += p_fix_param->loc[0];
                loc[1] += p_fix_param->loc[1];
                loc[2] += p_fix_param->loc[2];
            }
            sceVu0CopyVector(scale, p_sfx->p_parent->pb.scale);

            ang[0] += DEG_TO_RAD(p_fix_param->ang[0]);
            ang[1] += DEG_TO_RAD(p_fix_param->ang[1]);
            ang[2] += DEG_TO_RAD(p_fix_param->ang[2]);
            INTO_ANGLE_VECTOR(ang);

            p_parent = NULL;
        }

        else
        {
            sceVu0CopyVector(loc, p_sfx->pb.loc);
            sceVu0CopyVector(ang, p_sfx->pb.ang);

            loc[0] += p_fix_param->loc[0];
            loc[1] += p_fix_param->loc[1];
            loc[2] += p_fix_param->loc[2];
            loc[3] = 1.0f;
            ang[0] += DEG_TO_RAD(p_fix_param->ang[0]);
            ang[1] += DEG_TO_RAD(p_fix_param->ang[1]);
            ang[2] += DEG_TO_RAD(p_fix_param->ang[2]);
            ang[3] = 0.0f;
            scale[0] = scale[1] = scale[2] = scale[3] = 1.0f;





            p_parent = NULL;
        }


        for (ii = 0; ii < p_fix_param->num; ii++)
        {
            __SFXMNG_SfxCreateFromData(p_sfx_data, loc, ang, scale, NULL, p_sfx->p_arg, p_parent,
                                       p_sfx->dmg_char_id, p_sfx->atk_no);














        }


        if (p_fix_param->frame)
        {
            int next = p_fix_param->frame - 1;
            if (0 < p_fix_param->gen_rnd) next += p_fix_param->gen_rnd * (Rand01() - 0.5f);
            pExData->gen_wait = 0 < next ? (unsigned short)next : 0;
        }

        else
        {
            pExData->gen_wait = CALL_ENDLESS;
        }


        if (pExData->call_num != CALL_ENDLESS)
        {
            pExData->call_num--;

            if (pExData->call_num == 0)
            {
                p_sfx->life_cnt = 0;
                return 0;
            }
        }
    }

    else
    {
        if (p_fix_param->frame) pExData->gen_wait--;
    }



    SfxCalc_MakeMatrix_SPYRT(*p_sfx->p_matrix, p_sfx->pb.scale, p_sfx->pb.ang, p_sfx->pb.loc);
    if (p_sfx->p_parent_matrix)
    {
        SFX_MUL_MATRIX(*p_sfx->p_matrix, *p_sfx->p_parent_matrix, *p_sfx->p_matrix);
    }


    return 1;
}

typedef struct {
    unsigned int life;              /* 0 */
    float sphereR;                  /* 4 */
    short hit_sfx_id[4];            /* 8 */
    unsigned char bFire;            /* 16 */
    unsigned char bNotHitVanish;    /* 17 */
    unsigned char bStraightLineHit; /* 18 */
    unsigned char dmy;              /* 19 */
} SFX_FPARAM_HITOBJ;                /* derived name */

typedef struct {
    sceVu0FVECTOR vPredictHitPos; /* 0 */
    HIT_RESULT vPredictHitResult; /* 16 */
    unsigned short bHit;          /* 48 */
} SFX_DATA_HITOBJ;                /* derived name */

/* derived names, to __SFXMNG_HitObject_Init: which surfaces show the effect of a hit */
static int IsHitGround(HIT_RESULT *pResult)
{
    int bEffect = 1;

    if ((pResult->Hit & 0x1) == 0 && (pResult->Hit & 0x40) == 0)
        bEffect = 0;

    return bEffect;
}

static int IsHitEffect(HIT_RESULT *pResult)
{
    int bEffect = 1;

    if (IsHitGround(pResult) == 0 && (pResult->Hit & 0x10000) == 0)
        bEffect = 0;

    return bEffect;
}
static void HitObject_CreateHitSfx(void *pData, int no, float *vNml)
{
    struct SFX_DATA_ST_ *p_sfx = pData;
    SFX_FPARAM_HITOBJ *p_fix_param = (SFX_FPARAM_HITOBJ *)p_sfx->p_fix_param;
    if (0 < p_fix_param->hit_sfx_id[no])
    {
        if (vNml != NULL)
            SFX_Create_OnDir(p_fix_param->hit_sfx_id[no], p_sfx->pb.loc, vNml);
        else
            SFX_Create_OnAng(p_fix_param->hit_sfx_id[no], p_sfx->pb.loc, p_sfx->pb.ang);
    }
    if (!p_fix_param->bNotHitVanish)
        __SFXMNG_SfxDelete(p_sfx->p_parent, 0);
}
static int __SFXMNG_HitObject_Init(struct SFX_DATA_ST_ *p_sfx)
{
    SFX_FPARAM_HITOBJ *p_fix_param = (SFX_FPARAM_HITOBJ *)p_sfx->p_fix_param;
    SFX_DATA_HITOBJ *p_sfx_data;
    sceVu0FVECTOR vel;


    p_sfx_data = (SFX_DATA_HITOBJ *)AllocData(p_sfx, sizeof(SFX_DATA_HITOBJ));
    if (!p_sfx_data) return 0;






    sceVu0Normalize(vel, (*p_sfx->p_parent_matrix)[2]);
    SfxCalc_Vector2Angle(p_sfx->pb.ang, vel);
    p_sfx->pb.ang[2] = 0.0f;
    sceVu0CopyVector(p_sfx->pb.loc, (*p_sfx->p_parent_matrix)[3]);





    p_sfx->life_cnt = p_fix_param->life;



    if (p_fix_param->bStraightLineHit)
    {
        if (0 <= p_fix_param->hit_sfx_id[0])
        {
            float ratio;
            sceVu0FVECTOR vec;
            sceVu0ScaleVector(vec, (*p_sfx->p_parent_matrix)[2], 100.0f);
            ratio = CheckHitMapLineGetNormal(&p_sfx->pb.loc, &vec, &p_sfx_data->vPredictHitResult);
            if (1.0f != ratio)
            {
                SFX_ADD_SCALED(p_sfx_data->vPredictHitPos, p_sfx->pb.loc, vec, ratio);
                p_sfx_data->bHit = 1;
            }
        }
    }

    return 1;
}






static int __SFXMNG_HitObject_Act(struct SFX_DATA_ST_ *p_sfx)
{
    SFX_FPARAM_HITOBJ *p_fix_param = (SFX_FPARAM_HITOBJ *)p_sfx->p_fix_param;
    SFX_DATA_HITOBJ *p_sfx_data = (SFX_DATA_HITOBJ *)p_sfx->p_data;
    sceVu0FVECTOR old_loc;
    sceVu0FVECTOR vel;




    sceVu0CopyVector(old_loc, p_sfx->pb.loc);



    sceVu0CopyVector(p_sfx->pb.loc, (*p_sfx->p_parent_matrix)[3]);
    sceVu0SubVector(vel, p_sfx->pb.loc, old_loc);



    if (p_sfx->cnt)
    {
        HIT_RESULT hit_result;
        int bHit = 0;


        if (p_fix_param->bStraightLineHit)
        {
            if (p_sfx_data->bHit)
            {
                sceVu0FVECTOR vToHit;
                sceVu0FVECTOR vDir;

                sceVu0SubVector(vToHit, p_sfx_data->vPredictHitPos, p_sfx->pb.loc);
                sceVu0Normalize(vToHit, vToHit);
                sceVu0Normalize(vDir, vel);
                if (sceVu0InnerProduct(vToHit, vDir) <= 0.0f)
                {

                    bHit = 1;
                    hit_result = p_sfx_data->vPredictHitResult;
                }
            }
        }

        else
        {
            if (0 <= p_fix_param->hit_sfx_id[0])
            {
                sceVu0FVECTOR vec;
                sceVu0SubVector(vec, p_sfx->pb.loc, old_loc);

                bHit = 1.0f != CheckHitMapLineGetNormal(&old_loc, &vec, &hit_result);
            }
        }


        if (bHit)
        {
            int bEffect = IsHitEffect(&hit_result); /* derived name */


            if (bEffect) { HitObject_CreateHitSfx(p_sfx, 0, hit_result.Normal); }
        }



        if (!bHit)
        {

            if (0 <= p_fix_param->hit_sfx_id[1])
            {
                SetDamageMng(NULL, 255, &p_sfx->pb.loc, p_fix_param->sphereR, 0, p_sfx,
                             __SFXMNG_HitObject_EneHit_CallBack, p_sfx->dmg_char_id, p_sfx->atk_no);







            }

            if (0 <= p_fix_param->hit_sfx_id[2])
            {
                SetDamageMng(NULL, 255, &p_sfx->pb.loc, p_fix_param->sphereR, 1, p_sfx,
                             __SFXMNG_HitObject_EneHit_CallBack, p_sfx->dmg_char_id, p_sfx->atk_no);
            }
        }







    }

    return 1;
}






static int __SFXMNG_HitObject_End(struct SFX_DATA_ST_ *p_sfx)
{



    if (p_sfx->p_data)
    {

        DataFree(p_sfx->p_data, sizeof(SFX_DATA_HITOBJ));
        p_sfx->p_data = NULL;
    }

    return 1;
}







static void __SFXMNG_HitObject_EneHit_CallBack(void *pData_, struct _mdlmng *pTarget_)
{





    if (!((struct SFX_DATA_ST_ *)pData_)->p_fix_param)
    {
        SFXDBG_SET_MSG(0, "ABNORMAL HIT-CB", 3023);
        return;
    }





    if (pTarget_->TeamNo == 1) HitObject_CreateHitSfx(pData_, 1, NULL);
    else HitObject_CreateHitSfx(pData_, 2, NULL);
}





































































































struct SFX_FPARAM_SPIRIT_ST_ {
    unsigned int life;         /* 0 */
    unsigned int dmy;          /* 4 */
    unsigned short vanish_sfx; /* 8 */
    unsigned short dmy1;       /* 10 */
    float vanish_dist;         /* 12 */
};

struct SFX_DATA_SPIRIT_ST_ {
    sceVu0FVECTOR dmytgt_pos; /* 0 */
    float rotX;               /* 16 */
    float rotY;               /* 20 */
    float dist;               /* 24 */
    float time;               /* 28 */
    int recover;              /* 32 */
};

static int __SFXMNG_Spirit_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_SPIRIT_ST_ *p_fix_param = (struct SFX_FPARAM_SPIRIT_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_SPIRIT_ST_ *p_sfx_data;
    struct SFX_ADD_CREATE_DATA_ *pAdd;

    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) return 0;


    p_sfx->p_data = __SFXMNG_DataAlloc(sizeof(struct SFX_DATA_SPIRIT_ST_));
    if (!p_sfx->p_data) return 0;




    p_sfx->life_cnt = p_fix_param->life;
    p_sfx_data = (struct SFX_DATA_SPIRIT_ST_ *)p_sfx->p_data;

    p_sfx_data->time = 0.0f;
    sceVu0CopyVector(p_sfx_data->dmytgt_pos, p_sfx->pb.loc);
    p_sfx_data->rotX = 0.0f;
    p_sfx_data->rotY = 0.0f;
    p_sfx_data->dist = 0.5f;

    pAdd = p_sfx->p_arg;
    if (pAdd && pAdd->pCreater)
    {
        p_sfx_data->recover = pAdd->pCreater->remnant_HP;
    }



    return p_sfx->p_matrix ? 1 : 0;
}






static int __SFXMNG_Spirit_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_SPIRIT_ST_ *p_fix_param = (struct SFX_FPARAM_SPIRIT_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_SPIRIT_ST_ *p_sfx_data = (struct SFX_DATA_SPIRIT_ST_ *)p_sfx->p_data; sceVu0FVECTOR head_pos;
    float speed;
    float dist;
    sceVu0FVECTOR mov;
    NM_GetPcHeadPos(head_pos);





    SFX_GetSeqParam(&speed, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), p_sfx->cnt);



    dist = Math_GetDist(head_pos, p_sfx->pb.loc);
    speed *= SFX_SEC;
    if (dist < speed) speed = dist;



    if (dist < p_fix_param->vanish_dist)
    {
        int index; /* derived name */
        if (0 < p_fix_param->vanish_sfx)
        {
            SFX_Create_OnAng(p_fix_param->vanish_sfx, p_sfx->pb.loc, p_sfx->pb.ang);
        }








        index = GetIndex(p_sfx);
        s_pSfxMng->p_sfx_state[index].state = STATE_DELETE;

        MdlMng[160].Hp += 0.25f * p_sfx_data->recover;


        return 1;
    }





    sceVu0SubVector(mov, head_pos, p_sfx_data->dmytgt_pos);
    sceVu0Normalize(mov, mov);
    sceVu0ScaleVector(mov, mov, speed);


    sceVu0AddVector(p_sfx_data->dmytgt_pos, p_sfx_data->dmytgt_pos, mov);
    {
        sceVu0FVECTOR pos;
        sceVu0FMATRIX mrx;
        float r;
        static float param1 = 0.5f;
        static float param2 = 0.3f;




        r = Math_GetDist(p_sfx_data->dmytgt_pos, head_pos) / 5.0f;
        if (0.5f < r) r = 0.5f;

        sceVu0RotMatrixX(mrx, MRX1, NORMALIZE_ANGLE(p_sfx_data->rotX));
        sceVu0RotMatrixY(mrx, mrx, NORMALIZE_ANGLE(p_sfx_data->rotY));
        sceVu0ApplyMatrix(pos, mrx, (sceVu0FVECTOR){0.0f, 0.0f, r, 0.0f});
        sceVu0AddVector(pos, p_sfx_data->dmytgt_pos, pos);
        sceVu0CopyVector(p_sfx->pb.loc, pos);
        MakeMatrixPYRT(*p_sfx->p_matrix, p_sfx->pb.ang, pos);

        p_sfx_data->time += SFX_SEC;
        p_sfx_data->rotX += SFX_SEC * (2.0f * SFX_PI) * param1;
        p_sfx_data->rotY += SFX_SEC * (2.0f * SFX_PI) * param2;
    }

    return 1;
}






static int __SFXMNG_Spirit_End(struct SFX_DATA_ST_ *p_sfx)
{

    if (p_sfx->p_data)
    {
        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_SPIRIT_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}

struct SFX_FPARAM_SE_ST_ {
    unsigned short se_id;      /* 0 */
    unsigned short volume;     /* 2 */
    unsigned short volume_rnd; /* 4 */
    short pitch;               /* 6 */
    unsigned short pitch_rnd;  /* 8 */
    unsigned char control;     /* 10 */
    unsigned char dmy;         /* 11 */
    float dist;                /* 12 */
    float interval;            /* 16 */
};

struct SFX_DATA_SE_ST_ {
    int hSE;               /* 0 */
    unsigned int last_cnt; /* 4 */
};

/* derived name */
static int IsPlay(struct SFX_FPARAM_SE_ST_ *p_fix_param, struct SFX_DATA_ST_ *p_sfx)
{
    if (!p_fix_param->control)
        return 1;
    return IsActive(p_sfx);
}




static int __SFXMNG_SE_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_DATA_SE_ST_ *p_sfx_data;
    p_sfx_data = (struct SFX_DATA_SE_ST_ *)AllocData(p_sfx, sizeof(struct SFX_DATA_SE_ST_));
    if (!p_sfx_data) return 0;







    p_sfx->life_cnt = LIFE_ENDLESS;

    p_sfx_data->hSE = SND_NONE;
    p_sfx_data->last_cnt = -1;


    return 1;
}






static int __SFXMNG_SE_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_SE_ST_ *p_fix_param = (struct SFX_FPARAM_SE_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_SE_ST_ *p_sfx_data = (struct SFX_DATA_SE_ST_ *)p_sfx->p_data;
    unsigned int interval = 60.0f * p_fix_param->interval;



    if (IsPlay(p_fix_param, p_sfx))
    {
        if (p_sfx_data->last_cnt != p_sfx->cnt &&
            (p_sfx_data->hSE == SND_NONE || (interval > 0 && p_sfx->cnt % interval == 0)))
        {
            short vol_rnd;
            short pitch_rnd; /* derived name */
            if (p_sfx_data->hSE < SND_NONE)
            {
                SND_Stop(p_sfx_data->hSE);
            }



            vol_rnd = p_fix_param->volume_rnd * (Rand01() - 0.5f);
            pitch_rnd = p_fix_param->pitch_rnd * (Rand01() - 0.5f);
            p_sfx_data->hSE = SND_Play3D(p_fix_param->se_id, p_fix_param->volume + vol_rnd,
                                         p_fix_param->pitch + pitch_rnd,
                                         &(*p_sfx->p_parent_matrix)[3], p_fix_param->dist);





            p_sfx_data->last_cnt = p_sfx->cnt;
        }
    }
    else { if (p_sfx_data->hSE < SND_NONE)
        {

            SND_Stop(p_sfx_data->hSE);
            p_sfx_data->hSE = SND_NONE;
        }
    }
    return 1;
}






static int __SFXMNG_SE_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {



        SND_Stop(((struct SFX_DATA_SE_ST_ *)p_sfx->p_data)->hSE);



        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_SE_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}

















struct SFX_FPARAM_PLIGHT_ST_ {
    unsigned short fadeout;     /* 0 */
    unsigned short blink_frame; /* 2 */
    float blink_range;          /* 4 */
    char bEnableWind;           /* 8 */
    char bDisableShadow;        /* 9 */
    short dmy1;                 /* 10 */
    int dmy2;                   /* 12 */
};

struct SFX_DATA_PLIGHT_ST_ {
    unsigned short hPLight;  /* 0 */
    unsigned short progress; /* 2 */
    float next_ratio;        /* 4 */
    float prev_ratio;        /* 8 */
    int dmy;                 /* 12 */
};

static int __SFXMNG_PLight_Init(struct SFX_DATA_ST_ *p_sfx)
{ struct SFX_FPARAM_PLIGHT_ST_ *p_fix_param;
    struct SFX_DATA_PLIGHT_ST_ *p_sfx_data;
    p_sfx_data = (struct SFX_DATA_PLIGHT_ST_ *)AllocData(p_sfx, sizeof(struct SFX_DATA_PLIGHT_ST_));
    if (!p_sfx_data) return 0;



    p_fix_param = (struct SFX_FPARAM_PLIGHT_ST_ *)p_sfx->p_fix_param;



    p_sfx->life_cnt = LIFE_ENDLESS;


    p_sfx_data->hPLight = SfxPLight_Create(0.0f);


    if (0 < p_fix_param->blink_frame)
    {
        SfxPLight_EnableBlink(p_sfx_data->hPLight, 1);
        SfxPLight_SetBlink(p_sfx_data->hPLight, SFX_SEC * p_fix_param->blink_frame, p_fix_param->blink_range);
    }


    if (p_fix_param->bEnableWind)
    {
        SfxPLight_EnableWindEffect(p_sfx_data->hPLight, 1);

        SfxPLight_SetWindParam(p_sfx_data->hPLight, 0.5f, 0.5f);
    }


    if (p_fix_param->bDisableShadow)
    {
        SfxPLight_EnableShadow(p_sfx_data->hPLight, !p_fix_param->bDisableShadow);
    }


    return 1;
}






static int __SFXMNG_PLight_Act(struct SFX_DATA_ST_ *p_sfx)
{

    struct SFX_DATA_PLIGHT_ST_ *p_sfx_data = (struct SFX_DATA_PLIGHT_ST_ *)p_sfx->p_data;

    if (p_sfx_data->hPLight != PLIGHT_NONE) {
        int life_cnt = p_sfx->cnt;
        float radius;
        unsigned char rgb[3];
        sceVu0FVECTOR col_f;
        if (p_sfx->flags.f_disable_draw || p_sfx->flags.f_disable_draw_by_map)
        {
            SfxPLight_Enable(p_sfx_data->hPLight, 0);
        }
        else
        {
            SfxPLight_Enable(p_sfx_data->hPLight, 1);
        }


        SfxPLight_SetPos(p_sfx_data->hPLight, (*p_sfx->p_parent_matrix)[3]);




        SFX_GetSeqParam(&radius, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), life_cnt);




        SfxPLight_SetRadius(p_sfx_data->hPLight, radius);






        SFX_GetSeqParam(rgb, SEQ_U_CHAR, 3, SEQ_KEY(p_sfx, 1), life_cnt);




        col_f[0] = rgb[0] / 255.0f;
        col_f[1] = rgb[1] / 255.0f;
        col_f[2] = rgb[2] / 255.0f;
        col_f[3] = 1.0f;

        SfxPLight_SetColor(p_sfx_data->hPLight, col_f);

    }

    return 1;
}






static int __SFXMNG_PLight_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {
        struct SFX_FPARAM_PLIGHT_ST_ *p_fix_param =
            (struct SFX_FPARAM_PLIGHT_ST_ *)p_sfx->p_fix_param;

        if (((struct SFX_DATA_PLIGHT_ST_ *)p_sfx->p_data)->hPLight != PLIGHT_NONE)
        {
            SfxPLight_Delete(((struct SFX_DATA_PLIGHT_ST_ *)p_sfx->p_data)->hPLight,
                             SFX_SEC * p_fix_param->fadeout);
        }


        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_PLIGHT_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}



















struct SFX_FPARAM_KARYU_ST_ {
    unsigned char bFirst; /* 0 */
    unsigned char target; /* 1 */
    unsigned short dmy1;  /* 2 */
    unsigned int life;    /* 4 */
    float acc;            /* 8 */
    float spd_limit;      /* 12 */
};

struct SFX_DATA_KARYU_ST_ {
    sceVu0FVECTOR qtn;       /* 0 */
    sceVu0FVECTOR vSpeed;    /* 16 */
    float phase_time;        /* 32 */
    struct _mdlmng *pTarget; /* 36 */
    unsigned short phase;    /* 40 */
};

static int __SFXMNG_Karyu_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_KARYU_ST_ *p_fix_param = (struct SFX_FPARAM_KARYU_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_KARYU_ST_ *p_sfx_data;


    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) return 0;


    p_sfx->p_data = __SFXMNG_DataAlloc(sizeof(struct SFX_DATA_KARYU_ST_));
    if (!p_sfx->p_data) return 0;



    p_sfx->life_cnt = p_fix_param->life;



    p_sfx_data = (struct SFX_DATA_KARYU_ST_ *)p_sfx->p_data;
    p_sfx_data->phase_time = 0.0f;
    p_sfx_data->pTarget = NULL;
    if (p_fix_param->bFirst) p_sfx_data->phase = 0;
    else p_sfx_data->phase = 1;

    /* The base passes the fourth row where the matrix belongs. */
    sceVu0CopyMatrix(*p_sfx->p_matrix, &(*p_sfx->p_parent_matrix)[3]);




    p_sfx_data->pTarget = SfxUtil_FindChar_Sphere(!p_fix_param->target, p_sfx->pb.loc, 20.0f, 1);
    {
        float pitch;
        float yaw; /* derived name */

        pitch = p_sfx->pb.ang[0] + DEG_TO_RAD(10.0f) * (Rand01() - 0.5f);
        yaw = p_sfx->pb.ang[1] + DEG_TO_RAD(10.0f) * (Rand01() - 0.5f);
        SfxCalc_MakeMatrixFromPYR(*p_sfx->p_matrix, pitch, yaw, p_sfx->pb.ang[2]);
        SfxCalc_QtnMakeFromMatrix(p_sfx_data->qtn, *p_sfx->p_matrix);
    }


    if (p_fix_param->bFirst)
    {
        SFX_SET_VECTOR(p_sfx_data->vSpeed, 0.0f, -1.0f, 0.0f, 0.0f);
    }


    else
    {
        sceVu0ApplyMatrix(p_sfx_data->vSpeed, *p_sfx->p_matrix,
                          (sceVu0FVECTOR){0.0f, 0.0f, 2.0f, 0.0f});
    }

    sceVu0CopyVector((*p_sfx->p_matrix)[3], p_sfx->pb.loc);


    return p_sfx->p_matrix ? 1 : 0;
}






static int __SFXMNG_Karyu_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_KARYU_ST_ *p_fix_param = (struct SFX_FPARAM_KARYU_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_KARYU_ST_ *p_sfx_data = (struct SFX_DATA_KARYU_ST_ *)p_sfx->p_data; sceVu0FMATRIX mRot;
    sceVu0FVECTOR vPos;
    sceVu0FVECTOR dv;
    sceVu0FVECTOR vDrag;
    float spd;
    SfxCalc_MakeMatrixFromQtn(mRot, p_sfx_data->qtn);
    sceVu0CopyVector(vPos, (*p_sfx->p_matrix)[3]);


    if (!p_sfx_data->pTarget)
    {
        p_sfx_data->pTarget = SfxUtil_FindChar_Sphere(!p_fix_param->target, p_sfx->pb.loc, 20.0f, 1);
    }


    switch (p_sfx_data->phase)
    {
    case 0:

        if (1.0f < p_sfx_data->phase_time) {
            p_sfx_data->phase++; }
        break;
    case 1:






        sceVu0ScaleVector(vDrag, p_sfx_data->vSpeed, -0.5f / 60.0f);
        sceVu0AddVector(p_sfx_data->vSpeed, p_sfx_data->vSpeed, vDrag);



        sceVu0ScaleVector(dv, mRot[2], SFX_SEC * p_fix_param->acc);
        sceVu0AddVector(p_sfx_data->vSpeed, p_sfx_data->vSpeed, dv);


        if (p_fix_param->life < p_sfx_data->phase_time)
        {
            p_sfx->life_cnt = 0;
        }

        break;
    }



    spd = sqrtf(sceVu0InnerProduct(p_sfx_data->vSpeed, p_sfx_data->vSpeed));
    if (p_fix_param->spd_limit < spd)
    {
        sceVu0Normalize(p_sfx_data->vSpeed, p_sfx_data->vSpeed);
        sceVu0ScaleVector(p_sfx_data->vSpeed, p_sfx_data->vSpeed, p_fix_param->spd_limit);
    }




    SFX_ADD_SCALED(vPos, vPos, p_sfx_data->vSpeed, SFX_SEC);



    if (p_sfx_data->pTarget)
    {
        sceVu0FVECTOR vTgtPos;
        sceVu0FVECTOR vDir;
        sceVu0FVECTOR qToTgt;

        GetCharCenter(vTgtPos, p_sfx_data->pTarget);
        sceVu0SubVector(vDir, vTgtPos, (*p_sfx->p_matrix)[3]);
        sceVu0Normalize(vDir, vDir);
        SfxCalc_QtnMakeFromDir(qToTgt, vDir);


        SfxCalc_QtnSLerp(p_sfx_data->qtn, p_sfx_data->qtn, qToTgt, 1.0f);
    }




    SfxCalc_MakeMatrixFromQtn(*p_sfx->p_matrix, p_sfx_data->qtn);
    sceVu0CopyVector((*p_sfx->p_matrix)[3], vPos);



    p_sfx_data->phase_time += SFX_SEC;

    return 1;
}






static int __SFXMNG_Karyu_End(struct SFX_DATA_ST_ *p_sfx)
{

    if (p_sfx->p_data)
    {
        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_KARYU_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}



















struct SFX_FPARAM_WOLFCARD_ST_ {
    unsigned int life;       /* 0 */
    unsigned int climb_time; /* 4 */
    float acc;               /* 8 */
    float spd_limit;         /* 12 */
};

struct SFX_DATA_WOLFCARD_ST_ {
    sceVu0FVECTOR qtn;       /* 0 */
    sceVu0FVECTOR vSpeed;    /* 16 */
    unsigned int phase_time; /* 32 */
    struct _mdlmng *pTarget; /* 36 */
    unsigned short phase;    /* 40 */
    unsigned int count;      /* 44 */
};

static int __SFXMNG_WolfCard_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_DATA_WOLFCARD_ST_ *p_sfx_data;



    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) return 0;


    p_sfx->p_data = __SFXMNG_DataAlloc(sizeof(struct SFX_DATA_WOLFCARD_ST_));
    if (!p_sfx->p_data) return 0;


    p_sfx->life_cnt = LIFE_ENDLESS;



    p_sfx_data = (struct SFX_DATA_WOLFCARD_ST_ *)p_sfx->p_data;
    p_sfx_data->phase_time = 0;
    p_sfx_data->pTarget = NULL;
    p_sfx_data->phase = 0;


    sceVu0CopyMatrix(*p_sfx->p_matrix, &(*p_sfx->p_parent_matrix)[3]);




    p_sfx_data->pTarget = SfxUtil_FindChar_Sphere(1, p_sfx->pb.loc, 20.0f, 1);
    {
        float pitch;
        float yaw; /* derived name */

        pitch = p_sfx->pb.ang[0] + DEG_TO_RAD(10.0f) * (Rand01() - 0.5f);
        yaw = p_sfx->pb.ang[1] + DEG_TO_RAD(10.0f) * (Rand01() - 0.5f);
        SfxCalc_MakeMatrixFromPYR(*p_sfx->p_matrix, pitch, yaw, p_sfx->pb.ang[2]);
        SfxCalc_QtnMakeFromMatrix(p_sfx_data->qtn, *p_sfx->p_matrix);
    }



    SFX_SET_VECTOR(p_sfx_data->vSpeed, 0.0f, -1.0f, 0.0f, 0.0f);



    sceVu0CopyVector((*p_sfx->p_matrix)[3], p_sfx->pb.loc);


    return p_sfx->p_matrix ? 1 : 0;
}






static int __SFXMNG_WolfCard_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_WOLFCARD_ST_ *p_fix_param = (struct SFX_FPARAM_WOLFCARD_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_WOLFCARD_ST_ *p_sfx_data = (struct SFX_DATA_WOLFCARD_ST_ *)p_sfx->p_data;
    sceVu0FMATRIX mRot;
    sceVu0FVECTOR vPos;
    sceVu0FVECTOR dv;
    float spd;
    SfxCalc_MakeMatrixFromQtn(mRot, p_sfx_data->qtn);
    sceVu0CopyVector(vPos, (*p_sfx->p_matrix)[3]);


    if (!p_sfx_data->pTarget)
    {
        p_sfx_data->pTarget = SfxUtil_FindChar_Sphere(1, p_sfx->pb.loc, 20.0f, 1);
    }


    switch (p_sfx_data->phase)
    {
    case 0:

        if (p_fix_param->climb_time < p_sfx_data->phase_time)
        {
            p_sfx_data->phase_time = 0;
            p_sfx_data->phase++;
        }

        break;



    case 1:
        sceVu0ScaleVector(dv, mRot[2], SFX_SEC * p_fix_param->acc);
        sceVu0AddVector(p_sfx_data->vSpeed, p_sfx_data->vSpeed, dv);


        if (p_fix_param->life < p_sfx_data->phase_time)
        {

            __SFXMNG_SfxDelete(p_sfx, 0);
            return 0;
        }

        break;
    }



    spd = sqrtf(sceVu0InnerProduct(p_sfx_data->vSpeed, p_sfx_data->vSpeed));
    if (p_fix_param->spd_limit < spd)
    {
        sceVu0Normalize(p_sfx_data->vSpeed, p_sfx_data->vSpeed);
        sceVu0ScaleVector(p_sfx_data->vSpeed, p_sfx_data->vSpeed, p_fix_param->spd_limit);
    }




    SFX_ADD_SCALED(vPos, vPos, p_sfx_data->vSpeed, SFX_SEC);



    if (p_sfx_data->pTarget)
    {
        sceVu0FVECTOR vTgtPos;
        sceVu0FVECTOR vDir;
        sceVu0FVECTOR qToTgt;

        GetCharCenter(vTgtPos, p_sfx_data->pTarget);
        sceVu0SubVector(vDir, vTgtPos, (*p_sfx->p_matrix)[3]);
        sceVu0Normalize(vDir, vDir);
        SfxCalc_QtnMakeFromDir(qToTgt, vDir);


        SfxCalc_QtnSLerp(p_sfx_data->qtn, p_sfx_data->qtn, qToTgt, 1.0f);
    }



    SfxCalc_MakeMatrixFromQtn(*p_sfx->p_matrix, p_sfx_data->qtn);
    sceVu0CopyVector((*p_sfx->p_matrix)[3], vPos);



    p_sfx_data->phase_time++;
















    return 1;
}






static int __SFXMNG_WolfCard_End(struct SFX_DATA_ST_ *p_sfx)
{

    if (p_sfx->p_data)
    {
        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_WOLFCARD_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}










struct SFX_FPARAM_CAMERAVIB_ST_ {
    float range_holy; /* 0 */
    float range_vert; /* 4 */
    float freq_holy;  /* 8 */
    float freq_vert;  /* 12 */
    float time;       /* 16 */
    float dmy;        /* 20 */
};

static int __SFXMNG_CameraVib_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_CAMERAVIB_ST_ *p_fix_param =
        (struct SFX_FPARAM_CAMERAVIB_ST_ *)p_sfx->p_fix_param;
    CAM_VIB vib;


    vib.range_holy = DEG_TO_RAD(p_fix_param->range_holy);
    vib.range_vert = DEG_TO_RAD(p_fix_param->range_vert);
    vib.freq_holy = p_fix_param->freq_holy;
    vib.freq_vert = p_fix_param->freq_vert;
    SetCamVibration(&vib);



    StartCamVibration(p_fix_param->time, 2);

    return 1;
}








static int __SFXMNG_CameraVib_Act(struct SFX_DATA_ST_ *p_sfx)
{
    return 1;
}




















struct SFX_FPARAM_GRNDSFX_ST_ {
    unsigned int life;   /* 0 */
    float offset[3];     /* 4 */
    unsigned int dmy[4]; /* 16 */
};

static int __SFXMNG_Ground_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_GRNDSFX_ST_ *p_fix_param =
        (struct SFX_FPARAM_GRNDSFX_ST_ *)p_sfx->p_fix_param;



    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) SFXDBG_SET_MSG(0, "Failed to alloc matrix.", 4085);
    if (!p_sfx->p_matrix) return 0;


    p_sfx->p_data = __SFXMNG_DataAlloc(1);
    if (!p_sfx->p_data) return 0;










    p_sfx->life_cnt = p_fix_param->life;





    p_sfx->pb.loc[0] += p_fix_param->offset[0];
    p_sfx->pb.loc[1] += p_fix_param->offset[1];
    p_sfx->pb.loc[2] += p_fix_param->offset[2];
    {
        int bHit;
        sceVu0FVECTOR vPos;
        sceVu0FVECTOR vVec;
        sceVu0FVECTOR vHitNml;
        sceVu0FVECTOR vHitPos;




        if (p_sfx->p_parent_matrix) sceVu0ApplyMatrix(vPos, *p_sfx->p_parent_matrix, p_sfx->pb.loc);
        else sceVu0CopyVector(vPos, p_sfx->pb.loc);



        vPos[1] -= 1.0f;
        sceVu0ScaleVector(vVec, VY, 10.0f);
        bHit = SfxUtil_HitCheck_Line_Map(vPos, vVec, &vHitPos, &vHitNml, NULL);
        if (bHit)
        {
            sceVu0FMATRIX mRot;
            sceVu0FVECTOR vDir;

            SFX_OuterProduct(vDir, vHitNml, VX);
            SFX_OuterProduct(mRot[0], vDir, vHitNml);
            sceVu0ScaleVector(mRot[1], vHitNml, -1.0f);
            sceVu0CopyVector(mRot[2], vDir);


            if (p_sfx->p_parent_matrix)
            {
                sceVu0FMATRIX mInv;
                sceVu0InversMatrix(mInv, *p_sfx->p_parent_matrix);
                SFX_MUL_MATRIX(mRot, mInv, mRot);
                sceVu0CopyVector(mRot[3], VW);
            }

            SfxCalc_PYRfromRotMatrix(mRot, &p_sfx->pb.ang[0], &p_sfx->pb.ang[1], &p_sfx->pb.ang[2]);
            p_sfx->pb.ang[3] = 0.0f;
        }
    }


    return 1;
}




static int __SFXMNG_Ground_Act(struct SFX_DATA_ST_ *p_sfx)
{
    int life_cnt = p_sfx->cnt;
    float scl[3][2];






    SFX_GetSeqParam(scl[0], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 0), life_cnt);



    SFX_GetSeqParam(scl[1], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 1), life_cnt);



    SFX_GetSeqParam(scl[2], SEQ_FLOAT, 2, SEQ_KEY(p_sfx, 2), life_cnt);




    p_sfx->pb.scale[0] = scl[0][0];
    p_sfx->pb.scale[1] = scl[1][0];
    p_sfx->pb.scale[2] = scl[2][0];



    SfxCalc_MakeRotTransMatrix_I(*p_sfx->p_matrix, p_sfx->pb.loc, p_sfx->pb.ang, p_sfx->pb.scale);
    if (p_sfx->p_parent_matrix)
    {


        SFX_MUL_MATRIX(*p_sfx->p_matrix, *p_sfx->p_parent_matrix, *p_sfx->p_matrix);





    }

    return 1;
}




static int __SFXMNG_Ground_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {

        DataFree(p_sfx->p_data, 1);
        p_sfx->p_data = NULL;
    }
    return 1;
}























static int __SFXMNG_EventCall_Init(struct SFX_DATA_ST_ *p_sfx)
{


    switch (*(unsigned char *)p_sfx->p_fix_param) {
    case 0:
    {
        sceVu0FVECTOR pos;

        if (p_sfx->p_parent_matrix) sceVu0ApplyMatrix(pos, *p_sfx->p_parent_matrix, p_sfx->pb.loc);
        else sceVu0CopyVector(pos, p_sfx->pb.loc);
        SfxDomanString_SetPos(pos);
        SfxDomanString_SetAzim(p_sfx->pb.ang[1]);
        SfxDomanString_Start(1.0f, p_sfx->dmg_char_id);
        break;
    }
    }

    return 1;
}






static int __SFXMNG_EventCall_Act(struct SFX_DATA_ST_ *p_sfx)
{
    return 1;
}













struct SFX_FPARAM_WHIRLPOOL_ST_ {
    unsigned int life; /* 0 */
};

struct SFX_DATA_WHIRLPOOL_ST_ {
    int hWhirlPool; /* 0 */
};

static int __SFXMNG_WhirlPool_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_WHIRLPOOL_ST_ *p_fix_param =
        (struct SFX_FPARAM_WHIRLPOOL_ST_ *)p_sfx->p_fix_param;
    void *p_data; /* derived name */
    float size;


    p_data = AllocData(p_sfx, sizeof(struct SFX_DATA_WHIRLPOOL_ST_));
    if (!p_data) return 0;





    p_sfx->life_cnt = p_fix_param->life;




    SFX_GetSeqParam(&size, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), 0);







    ((struct SFX_DATA_WHIRLPOOL_ST_ *)p_data)->hWhirlPool = SetAppearEffect(p_sfx->pb.loc, size);


    return 1;
}





static int __SFXMNG_WhirlPool_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_DATA_WHIRLPOOL_ST_ *p_sfx_data = (struct SFX_DATA_WHIRLPOOL_ST_ *)p_sfx->p_data;
    float size;



    SFX_GetSeqParam(&size, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), p_sfx->cnt);







    UpdateAppearEffect(p_sfx_data->hWhirlPool, p_sfx->pb.loc, size);


    return 1;
}




static int __SFXMNG_WhirlPool_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {


        DeleteAppearEffect(((struct SFX_DATA_WHIRLPOOL_ST_ *)p_sfx->p_data)->hWhirlPool);


        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_WHIRLPOOL_ST_));
        p_sfx->p_data = NULL;
    }
    return 1;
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

struct SFX_DATA_PLUME_ST_ {
    float press_coeff;     /* 0 */
    float valance;         /* 4 */
    float pitch_coeff;     /* 8 */
    unsigned short hModel; /* 12 */
    unsigned short dmy;    /* 14 */
    sceVu0FVECTOR speed;   /* 16 */
};

static void _SubFunc_Plume_Move(struct SFX_DATA_ST_ *p_sfx, float dt_)
{

    struct SFX_DATA_PLUME_ST_ *p_sfx_data = (struct SFX_DATA_PLUME_ST_ *)p_sfx->p_data;


    float SPEED = sqrtf(sceVu0InnerProduct(p_sfx_data->speed, p_sfx_data->speed));
    sceVu0FVECTOR vMovDir;
    sceVu0FMATRIX mrx;


    float C_PRESS = p_sfx_data->press_coeff;



    float C_PITCH_SPD = TURN_TO_RAD(p_sfx_data->pitch_coeff);
    float C_PITCH_VAL = 3.0f * TURN_TO_RAD(p_sfx_data->valance);
    float pitch_mov;
    sceVu0FVECTOR vPress;
    sceVu0FVECTOR vGrav;
    float sign; /* derived name */





    sceVu0Normalize(vMovDir, p_sfx_data->speed);
    sceVu0CopyMatrix(mrx, *p_sfx->p_matrix);
    {




        float grav[4] = {0.0f, 9.8f, 0.0f, 0.0f};
        sceVu0ScaleVector(vGrav, grav, dt_);
    }
    {


        float speed = SPEED + sqrtf(sceVu0InnerProduct(vGrav, vGrav));
        float dot = sceVu0InnerProduct(vMovDir, mrx[1]); float press;
        sign = Sign(dot);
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





        sceVu0AddVector(p_sfx_data->speed, p_sfx_data->speed, vGrav);
        sceVu0AddVector(p_sfx_data->speed, p_sfx_data->speed, vPress);




        SFX_ADD_SCALED(p_sfx->pb.loc, p_sfx->pb.loc, p_sfx_data->speed, dt_);
        sceVu0CopyVector((*p_sfx->p_matrix)[3], p_sfx->pb.loc);
        {
            sceVu0FMATRIX mRot;






            float pitch = pitch_mov + sign * rot;
            sceVu0RotMatrixX(mRot, MRX1, NORMALIZE_ANGLE(pitch * dt_));
            SFX_MUL_MATRIX(*p_sfx->p_matrix, *p_sfx->p_matrix, mRot);
        }
    }
}




static int __SFXMNG_Plume_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_PLUME_ST_ *p_fix_param = (struct SFX_FPARAM_PLUME_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_PLUME_ST_ *p_sfx_data;
    sceVu0FVECTOR pos;



    p_sfx_data = (struct SFX_DATA_PLUME_ST_ *)AllocData(p_sfx, sizeof(struct SFX_DATA_PLUME_ST_));
    if (!p_sfx_data) return 0;





    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) return 0;







    if (p_fix_param->life < 0) p_sfx->life_cnt = LIFE_ENDLESS;
    else p_sfx->life_cnt = p_fix_param->life;



    if (p_fix_param->bDirRand)
    {

        float r0 = Rand01(); /* derived names */
        float r1 = Rand01();
        SfxCalc_MakeMatrixFromPYR(*p_sfx->p_matrix, 2.0f * SFX_PI * (r0 - 0.5f), 2.0f * SFX_PI * (r1 - 0.5f), 0.0f);
    }
    else
    {
        if (p_sfx->p_parent_matrix) sceVu0CopyMatrix(*p_sfx->p_matrix, *p_sfx->p_parent_matrix);
    }




    SFX_SET_VECTOR(p_sfx_data->speed, 0.0f, 0.0f, RAND_RANGE(p_fix_param->ini_spd), 0.0f);
    sceVu0ApplyMatrix(p_sfx_data->speed, *p_sfx->p_matrix, p_sfx_data->speed);





    SfxUtil_CalcRndPos(pos, p_fix_param->type, p_fix_param->area);
    sceVu0AddVector(p_sfx->pb.loc, p_sfx->pb.loc, pos);
    p_sfx->pb.loc[3] = 1.0f;




    p_sfx_data->press_coeff = RAND_RANGE(p_fix_param->pressure);
    p_sfx_data->valance = RAND_RANGE(p_fix_param->valance);
    p_sfx_data->pitch_coeff = RAND_RANGE(p_fix_param->pitchspd);



    p_sfx_data->hModel = SfxMdl_Alloc(p_fix_param->model_id, SFX_ConfirmReflect(p_sfx->p_sfx_data->CommonParam.sfx_idx, 0));
    if (p_sfx_data->hModel == MODEL_NONE) SFXDBG_SET_MSG(0, "3D\xD3\xC3\xDE\xD9\x8A\x84\x82\xE8\x93\x96\x82\xC4\x8E\xB8\x94s", 4564);





    sceVu0CopyVector((*p_sfx->p_matrix)[3], p_sfx->pb.loc);


    SfxMdl_SetMatrix(p_sfx_data->hModel, *p_sfx->p_matrix);



    return 1;
}





static int __SFXMNG_Plume_Act(struct SFX_DATA_ST_ *p_sfx)
{

    struct SFX_DATA_PLUME_ST_ *p_sfx_data = (struct SFX_DATA_PLUME_ST_ *)p_sfx->p_data;


    _SubFunc_Plume_Move(p_sfx, SFX_SEC);


    SfxMdl_SetMatrix(p_sfx_data->hModel, *p_sfx->p_matrix);

    return 1;
}




static int __SFXMNG_Plume_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {



        if (((struct SFX_DATA_PLUME_ST_ *)p_sfx->p_data)->hModel != MODEL_NONE)
        {
            SfxMdl_Free(((struct SFX_DATA_PLUME_ST_ *)p_sfx->p_data)->hModel);

        }


        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_PLUME_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}
















struct SFX_FPARAM_DMYPOLYHOMING_ST_ {
    unsigned int life;        /* 0 */
    float ang[2][2];          /* 4 */
    float spd[2];             /* 20 */
    unsigned char tgt_char;   /* 28 */
    unsigned char dmypoly_id; /* 29 */
};

struct SFX_DATA_DMYPOLYHOMING_ST_ {
    sceVu0FVECTOR qtn; /* 0 */
    float spd;         /* 16 */
};

static int __SFXMNG_DmyPolyHoming_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_DMYPOLYHOMING_ST_ *p_fix_param =
        (struct SFX_FPARAM_DMYPOLYHOMING_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_DMYPOLYHOMING_ST_ *p_sfx_data;

    p_sfx_data = (struct SFX_DATA_DMYPOLYHOMING_ST_ *)AllocData(p_sfx, sizeof(struct SFX_DATA_DMYPOLYHOMING_ST_));
    if (!p_sfx_data) return 0;



    p_sfx->p_matrix = (sceVu0FMATRIX *)__SFXMNG_DataAlloc(sizeof(sceVu0FMATRIX));
    if (!p_sfx->p_matrix) SFXDBG_SET_MSG(0, "Failed to alloc matrix.", 4662);
    if (!p_sfx->p_matrix) { return 0;


    }
    p_sfx->life_cnt = p_fix_param->life;


    p_sfx->pb.ang[0] += DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[0]));
    p_sfx->pb.ang[1] += DEG_TO_RAD(RAND_RANGE(p_fix_param->ang[1]));
    INTO_ANGLE_VECTOR(p_sfx->pb.ang);


    SfxCalc_QtnMakeFromPYR(p_sfx_data->qtn, p_sfx->pb.ang[0], p_sfx->pb.ang[1], p_sfx->pb.ang[2]);


    p_sfx_data->spd = RAND_RANGE(p_fix_param->spd);

    return 1;
}





static int __SFXMNG_DmyPolyHoming_Act(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_DMYPOLYHOMING_ST_ *p_fix_param = (struct SFX_FPARAM_DMYPOLYHOMING_ST_ *)p_sfx->p_fix_param;
    struct SFX_DATA_DMYPOLYHOMING_ST_ *p_sfx_data =
        (struct SFX_DATA_DMYPOLYHOMING_ST_ *)p_sfx->p_data;
    sceVu0FVECTOR vTgtPos;
    sceVu0FVECTOR qToTgt;
    sceVu0FVECTOR dir;
    float correction;
    struct _mdlmng *pTgtMdlMng;
    DMY_POLY *pDmyPoly;



    if (GameSt.GameMode == 1)
        pTgtMdlMng = &MdlMng[219 + p_fix_param->tgt_char];
    else
        pTgtMdlMng = &MdlMng[160];
    if (!pTgtMdlMng->bUse) return 1;


    pDmyPoly = GetDummyPolyData(pTgtMdlMng->lpMdlData, 0, p_fix_param->dmypoly_id);
    if (!pDmyPoly)
    {

        return 0;
    }
    sceVu0ApplyMatrix(vTgtPos, pTgtMdlMng->lpObjMat[pDmyPoly->ObjectId], pDmyPoly->Pos);
    {
        sceVu0FVECTOR vDir;



        sceVu0SubVector(vDir, vTgtPos, (*p_sfx->p_matrix)[3]);
        sceVu0Normalize(vDir, vDir);
        SfxCalc_QtnMakeFromDir(qToTgt, vDir);
    }



    SFX_GetSeqParam(&correction, SEQ_FLOAT, 1, SEQ_KEY(p_sfx, 0), p_sfx->cnt);








    SfxCalc_QtnSLerp(p_sfx_data->qtn, p_sfx_data->qtn, qToTgt, correction);


    SfxCalc_DirMakeFromQtn(dir, p_sfx_data->qtn);


    SFX_ADD_SCALED(p_sfx->pb.loc, p_sfx->pb.loc, dir, SFX_SEC * p_sfx_data->spd);


    MakeMatrixQtnT(*p_sfx->p_matrix, p_sfx_data->qtn, p_sfx->pb.loc);


    return 1;
}




static int __SFXMNG_DmyPolyHoming_End(struct SFX_DATA_ST_ *p_sfx)
{
    if (p_sfx->p_data)
    {


        DataFree(p_sfx->p_data, sizeof(struct SFX_DATA_DMYPOLYHOMING_ST_));
        p_sfx->p_data = NULL;
    }

    return 1;
}













struct SFX_FPARAM_BUGS_ST_ {
    float radius;        /* 0 */
    float speed;         /* 4 */
    float scale;         /* 8 */
    float rnd_range;     /* 12 */
    unsigned int tex_no; /* 16 */
    float rgb[3];        /* 20 */
    float life;          /* 32 */
    char dmy[12];        /* 36 */
};

static int __SFXMNG_Bugs_Init(struct SFX_DATA_ST_ *p_sfx)
{
    struct SFX_FPARAM_BUGS_ST_ *p_fix_param = (struct SFX_FPARAM_BUGS_ST_ *)p_sfx->p_fix_param;
    struct SFXBUGS_CREATEPRM_ST_ create;



    sceVu0CopyVector(create.pos, p_sfx->pb.loc);
    create.azim = p_sfx->pb.ang[1];
    create.form = 0;
    create.radius = p_fix_param->radius;
    create.speed = p_fix_param->speed;
    create.scale = p_fix_param->scale;
    create.rnd_range = p_fix_param->rnd_range;
    create.tex_no = p_fix_param->tex_no;
    create.rgba = ((unsigned int)(128.0f * p_fix_param->rgb[0]) << 24) +
                  ((unsigned int)(128.0f * p_fix_param->rgb[1]) << 16) +
                  ((unsigned int)(128.0f * p_fix_param->rgb[2]) << 8) + 128;

    create.life = p_fix_param->life;
    create.wall_r = 0.5f;
    create.wall_l = -0.5f;
    create.bWallR = 1;
    create.bWallL = 1;
    create.num_bugs = 256;
    SfxBugs_Create(&create);


    return 1;
}









int SfxMng_BurnModel(struct _mdlmng *pMdl_)
{ unsigned short nPartsNum; unsigned short model_no; int bExistData; int i; int j;
    int k;
    if (!pMdl_->bUse) return 0;




    nPartsNum = ((unsigned short *)pMdl_->lpMdlData->lpVmdHead)[8];
    model_no = *(unsigned short *)pMdl_->lpMdlData->lpPrm;



    bExistData = 0;
    if (pMdl_->TeamNoBase == 1)
    {

        for (i = 0; i < s_fire_attach.num_data; i++)
        {
            if (s_fire_attach.aData[i].char_id == model_no)
            {
                for (j = 0; j < 2; j++)
                {


                    if (s_fire_attach.aData[i].aAttach[j].sfx_idx == 0)
                        continue;
                    /* The base tests the lower half twice, and below picks the half by j. */
                    if (PARTS_LO(s_fire_attach.aData[i].aAttach[j].fParts) == -1UL &&
                        PARTS_LO(s_fire_attach.aData[i].aAttach[j].fParts) == -1UL)
                    {

                        short skip = s_fire_attach.aData[i].aAttach[j].skip != -1
                                         ? s_fire_attach.aData[i].aAttach[j].skip
                                         : s_fire_attach.default_skip; /* derived name */

                        skip++;
                        for (k = 0; k < nPartsNum; k += skip)
                        {
                            SFX_Create_OnAng_Attach(s_fire_attach.aData[i].aAttach[j].sfx_idx, NULL,
                                                    NULL, pMdl_, k, 0, 0);
                        }
                    }

                    else
                    {
                        for (k = 0; k < nPartsNum; k++)
                        {




                            if (j < 64 ? (int)(PARTS_LO(s_fire_attach.aData[i].aAttach[j].fParts) >> k) & 1 : (int)(PARTS_HI(s_fire_attach.aData[i].aAttach[j].fParts) >> (k - 64)) & 1)
                            {
                                SFX_Create_OnAng_Attach(s_fire_attach.aData[i].aAttach[j].sfx_idx,
                                                        NULL, NULL, pMdl_, k, 0, 0);
                            }
                        }
                    }
                }

                break;
            }
        }


        if (i < s_fire_attach.num_data)
        {
            bExistData = 1;
        }
    }


    if (!bExistData)
    {

        for (k = 0; k < nPartsNum; k += s_fire_attach.default_skip)
        {
            SFX_Create_OnAng_Attach(s_fire_attach.default_sfx, NULL, NULL, pMdl_, k, 0, 0);
        }
    }


    return 1;
}

static void _InitFireAttachData(void)
{
    int i;
























































































    s_fire_attach.num_data = 23;
    s_fire_attach.default_sfx = 404;
    s_fire_attach.default_skip = 10;


    for (i = 0; i < s_fire_attach.num_data; i++)
    {
        s_fire_attach.aData[i].char_id = 0;
        s_fire_attach.aData[i].aAttach[0].sfx_idx = 0;
        s_fire_attach.aData[i].aAttach[1].sfx_idx = 0;


        s_fire_attach.aData[i].aAttach[0].fParts = PARTS_ALL;
        s_fire_attach.aData[i].aAttach[1].fParts = PARTS_ALL;


        s_fire_attach.aData[i].aAttach[0].skip = -1;
        s_fire_attach.aData[i].aAttach[1].skip = -1;
    }


    s_fire_attach.aData[0].char_id = 2;
    s_fire_attach.aData[0].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[0].aAttach[0].skip = 10;


    s_fire_attach.aData[1].char_id = 3;
    s_fire_attach.aData[1].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[1].aAttach[0].skip = 11;


    s_fire_attach.aData[2].char_id = 11;
    s_fire_attach.aData[2].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[2].aAttach[0].skip = 9;


    s_fire_attach.aData[3].char_id = 14;
    s_fire_attach.aData[3].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[3].aAttach[0].skip = 8;


    s_fire_attach.aData[4].char_id = 15;
    s_fire_attach.aData[4].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[4].aAttach[0].skip = 10;


    s_fire_attach.aData[5].char_id = 21;
    s_fire_attach.aData[5].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[5].aAttach[0].skip = 8;


    s_fire_attach.aData[6].char_id = 22;
    s_fire_attach.aData[6].aAttach[0].sfx_idx = 405;
    s_fire_attach.aData[6].aAttach[0].skip = 8;


    s_fire_attach.aData[7].char_id = 23;
    s_fire_attach.aData[7].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[7].aAttach[0].skip = 16;


    s_fire_attach.aData[8].char_id = 25;
    s_fire_attach.aData[8].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[8].aAttach[0].skip = 3;


    s_fire_attach.aData[9].char_id = 26;
    s_fire_attach.aData[9].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[9].aAttach[0].skip = 6;


    s_fire_attach.aData[10].char_id = 28;
    s_fire_attach.aData[10].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[10].aAttach[0].skip = 13;


    s_fire_attach.aData[11].char_id = 31;
    s_fire_attach.aData[11].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[11].aAttach[0].skip = 10;


    s_fire_attach.aData[12].char_id = 32;
    s_fire_attach.aData[12].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[12].aAttach[0].skip = 12;


    s_fire_attach.aData[13].char_id = 33;
    s_fire_attach.aData[13].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[13].aAttach[0].skip = 14;


    s_fire_attach.aData[14].char_id = 34;
    s_fire_attach.aData[14].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[14].aAttach[0].skip = 18;


    s_fire_attach.aData[15].char_id = 35;
    s_fire_attach.aData[15].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[15].aAttach[0].skip = 18;


    s_fire_attach.aData[16].char_id = 36;
    s_fire_attach.aData[16].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[16].aAttach[0].skip = 12;


    s_fire_attach.aData[17].char_id = 37;
    s_fire_attach.aData[17].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[17].aAttach[0].skip = 12;


    s_fire_attach.aData[18].char_id = 41;
    s_fire_attach.aData[18].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[18].aAttach[0].skip = 10;


    s_fire_attach.aData[19].char_id = 42;
    s_fire_attach.aData[19].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[19].aAttach[0].skip = 8;


    s_fire_attach.aData[20].char_id = 43;
    s_fire_attach.aData[20].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[20].aAttach[0].skip = 8;


    s_fire_attach.aData[21].char_id = 44;
    s_fire_attach.aData[21].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[21].aAttach[0].skip = 8;


    s_fire_attach.aData[22].char_id = 45;
    s_fire_attach.aData[22].aAttach[0].sfx_idx = 404;
    s_fire_attach.aData[22].aAttach[0].skip = 20;


}
