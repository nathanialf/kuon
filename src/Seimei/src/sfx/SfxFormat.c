#include "SfxFormat.h"
#include "sce/string.h"

#define SEQCMD_VECTOR 256 /* derived name */

/* The scratchpad holds the two keys a value is made from. */
#define KEY0_BUFF ((void *)0x70000000) /* derived name */
#define KEY1_BUFF ((void *)0x70000020) /* derived name */

/* derived name */
#define REMAP(ptr, type, base)                                                                     \
    if (ptr) {                                                                                     \
        (ptr) = (type)((char *)(base) + (unsigned int)(ptr));                                      \
    }

float erp_linear(float itp);
float erp_none(float itp);
float erp_ei(float itp);
float erp_eo(float itp);
float erp_sei(float itp);
float erp_seo(float itp);

static float (*erp_tab[6])(float) = {erp_linear, erp_none, erp_ei, erp_eo, erp_sei, erp_seo};







































































































int SFX_DataRemap(char *pData, struct SfxObjHeaderSt **pObjHeaderTable, int num_sfx_)
{
    struct SfxFileHeaderSt *pFileHeader = (struct SfxFileHeaderSt *)pData;
    int i;
    int ret = -1;



    for (i = 0; i < num_sfx_; i++) {
        int j;


        pFileHeader->SfxName = (char *)pFileHeader + (unsigned int)pFileHeader->SfxName;
        pFileHeader->paObjects = (struct SfxObjHeaderSt **)((char *)pFileHeader + (unsigned int)pFileHeader->paObjects);
        for (j = 0; j < pFileHeader->ObjectNum; j++) {
            int k;
            struct SfxObjHeaderSt *pObjHeader;
            struct SfxSeqParamSt *pSeqParam;



            pFileHeader->paObjects[j] = (struct SfxObjHeaderSt *)((char *)pFileHeader + (unsigned int)pFileHeader->paObjects[j]);
            pObjHeader = pFileHeader->paObjects[j];


            REMAP(pObjHeader->pParent, struct SfxObjHeaderSt *, pFileHeader);
            REMAP(pObjHeader->pChild, struct SfxObjHeaderSt *, pFileHeader);
            REMAP(pObjHeader->pSibling, struct SfxObjHeaderSt *, pFileHeader);
            REMAP(pObjHeader->pFixParam, struct SfxFixParamSt *, pObjHeader);
            REMAP(pObjHeader->pSeqParam, struct SfxSeqParamSt *, pObjHeader);




            strncpy(pObjHeader->CommonParam.szName, pFileHeader->SfxName, sizeof(pObjHeader->CommonParam.szName));
            pObjHeader->CommonParam.sfx_idx = pFileHeader->FileID;


            pSeqParam = pObjHeader->pSeqParam;
            for (k = 0; k < pObjHeader->SeqParamNum; k++) {

                if (pSeqParam[k].pKeyTop == 0) {

                    pSeqParam[k].pKeyTop = 0;
                } else {


                    pSeqParam[k].pKeyTop = (struct SfxSeqCmdSt *)((char *)pObjHeader + (unsigned int)pSeqParam[k].pKeyTop);
                }
            }
        }
        pObjHeaderTable[pFileHeader->FileID] = pFileHeader->paObjects[0];
        if (ret < pFileHeader->FileID) { ret = pFileHeader->FileID; }
        pFileHeader = (struct SfxFileHeaderSt *)((char *)pFileHeader + pFileHeader->Size);
    }
    return ret;
}

/* derived name */
#define DEFINE_ZERO_VALUE(name, type)                                                              \
    inline void __SFX_ZeroValue_##name(void *param, int num)                                       \
    {                                                                                              \
        int iii = num;                                                                             \
        while (iii--) {                                                                            \
            *((type *)param)++ = 0;                                                                \
        }                                                                                          \
    }

/* derived name */
#define DEFINE_GET_ERP_VALUE(name, type)                                                           \
    inline void __SFX_GetErpValue_##name(void *param, void *param0, void *param1, int num,         \
                                         int erp_type, float key_value)                            \
    {                                                                                              \
        int iii = num;                                                                             \
        float erp_value = erp_tab[erp_type](key_value);                                            \
        type *ptr0 = (type *)param0;                                                               \
        type *ptr1 = (type *)param1;                                                               \
        while (iii--) {                                                                            \
            *((type *)param)++ = (float)*ptr0 + erp_value * ((float)*ptr1 - (float)*ptr0);         \
            ptr0++;                                                                                \
            ptr1++;                                                                                \
        }                                                                                          \
    }














DEFINE_GET_ERP_VALUE(char, char)
DEFINE_GET_ERP_VALUE(u_char, unsigned char)
DEFINE_GET_ERP_VALUE(short, short)
DEFINE_GET_ERP_VALUE(u_short, unsigned short)
DEFINE_GET_ERP_VALUE(int, int)
DEFINE_GET_ERP_VALUE(u_int, unsigned int)
DEFINE_GET_ERP_VALUE(float, float)

DEFINE_ZERO_VALUE(char, char)
DEFINE_ZERO_VALUE(u_char, unsigned char)
DEFINE_ZERO_VALUE(short, short)
DEFINE_ZERO_VALUE(u_short, unsigned short)
DEFINE_ZERO_VALUE(int, int)
DEFINE_ZERO_VALUE(u_int, unsigned int)
DEFINE_ZERO_VALUE(float, float)

static void (*erp_value_tab[7])(void *, void *, void *, int, int, float) = {
    __SFX_GetErpValue_char,    __SFX_GetErpValue_u_char, __SFX_GetErpValue_short,
    __SFX_GetErpValue_u_short, __SFX_GetErpValue_int,    __SFX_GetErpValue_u_int,
    __SFX_GetErpValue_float,
};

static void (*zero_value_tab[7])(void *, int) = {
    __SFX_ZeroValue_char, __SFX_ZeroValue_u_char, __SFX_ZeroValue_short, __SFX_ZeroValue_u_short,
    __SFX_ZeroValue_int,  __SFX_ZeroValue_u_int,  __SFX_ZeroValue_float,
};











static void (*get_value_tab[7])(void *, void *, int, unsigned char);
/* derived name */
static int _GetKeyValue(void *value, struct SeqQmdVecIPHeadSt *seq, int type, int num)
{
    if (seq->SeqCmd.CommandId == SEQCMD_VECTOR) {
        get_value_tab[type](value, seq + 1, num, seq->DiffFlag);
        return 1;
    }
    return 0;
}
int SFX_GetSeqParam(void *param, int type, int num, struct SeqQmdVecIPHeadSt *sequence, int frame)
{
    int next_size;

    int erp_type = 0;
    int cur_frame = frame;

    float key_value = 0.0f;
    struct SeqQmdVecIPHeadSt *now_seq;
    struct SeqQmdVecIPHeadSt *next_seq;
    int ret; /* derived name */



    if (sequence == 0) {
        zero_value_tab[type](param, num);
        return 0;
    }
    now_seq = sequence;
    next_size = now_seq->SeqCmd.CommandSize;
    next_seq = now_seq;

    while (1) {
        if (next_size == 0) {
            break; }
        next_seq = (struct SeqQmdVecIPHeadSt *)((char *)now_seq + next_size);

        if (next_seq->Frame > cur_frame) {
            break; }
        cur_frame -= next_seq->Frame;

        next_size = next_seq->SeqCmd.CommandSize;
        now_seq = next_seq; }
    _GetKeyValue(KEY0_BUFF, now_seq, type, num);
    ret = _GetKeyValue(KEY1_BUFF, next_seq, type, num);



    if (ret) {
        erp_type = next_seq->HokanType;

        if (next_seq->Frame == 0 || next_size == 0)
        { key_value = 0.0f; } else {

            key_value = (float)cur_frame / (float)next_seq->Frame;
        }
    }
    erp_value_tab[type](param, KEY0_BUFF, KEY1_BUFF, num, erp_type, key_value);

    return (cur_frame == 0) ? 1 : -1;
}

/* derived name */
#define DEFINE_GET_VALUE(name, type)                                                               \
    inline void __SFX_GetValue_##name(void *param, void *value, int num, unsigned char diff)       \
    {                                                                                              \
        int iii = num;                                                                             \
        while (iii--) {                                                                            \
            *((type *)param)++ = *((type *)value)++;                                               \
        }                                                                                          \
    }























































DEFINE_GET_VALUE(char, char)
DEFINE_GET_VALUE(u_char, unsigned char)
DEFINE_GET_VALUE(short, short)
DEFINE_GET_VALUE(u_short, unsigned short)
DEFINE_GET_VALUE(int, int)
DEFINE_GET_VALUE(u_int, unsigned int)
DEFINE_GET_VALUE(float, float)

static void (*get_value_tab[7])(void *, void *, int, unsigned char) = {
    __SFX_GetValue_char, __SFX_GetValue_u_char, __SFX_GetValue_short, __SFX_GetValue_u_short,
    __SFX_GetValue_int,  __SFX_GetValue_u_int,  __SFX_GetValue_float,
};
































inline float erp_linear(float itp)
{
    return itp;
}







inline float erp_none(float itp)
{
    return 0.0f;
}





inline float erp_ei(float itp)
{
    return itp * (2.0f - itp);
}





inline float erp_eo(float itp)
{
    return itp * itp;
}





inline float erp_sei(float itp)
{
    return itp * (3.0f + itp * (itp - 3.0f));
}





inline float erp_seo(float itp)
{
    return itp * (itp * itp);
}
