/*
 * SfxFormat.h
 *
 * The effect data file and its key sequences. The image does not name its headers: this one's
 * name is derived from the source it declares for (SfxFormat.c).
 */
#ifndef SEIMEI_SFXFORMAT_H
#define SEIMEI_SFXFORMAT_H

/* the types of a sequence's values (derived names) */
#define SEQ_U_CHAR 1
#define SEQ_FLOAT 6

/* derived name: the keys of a sequence of an effect or an emitter */
#define SEQ_KEY(p_sfx, no) ((struct SeqQmdVecIPHeadSt *)(p_sfx)->p_seq_param[no].pKeyTop)

struct SfxSeqCmdSt {
    unsigned short CommandId;   /* 0 */
    unsigned short CommandSize; /* 2 */
};

struct SfxFixParamSt {
    char cdummy; /* 0 */
};

struct SfxSeqParamSt {
    unsigned int ParamSize;      /* 0 */
    struct SfxSeqCmdSt *pKeyTop; /* 4 */
};

struct SeqQmdVecIPHeadSt {
    struct SfxSeqCmdSt SeqCmd; /* 0 */
    unsigned short Frame;      /* 4 */
    unsigned char DiffFlag;    /* 6 */
    unsigned char HokanType;   /* 7 */
    unsigned int Reserved;     /* 8 */
};

struct SfxObjHeaderSt {
    int ProgramId;                   /* 0 */
    struct SfxObjHeaderSt *pParent;  /* 4 */
    struct SfxObjHeaderSt *pChild;   /* 8 */
    struct SfxObjHeaderSt *pSibling; /* 12 */
    int FixParamNum;                 /* 16 */
    struct SfxFixParamSt *pFixParam; /* 20 */
    int SeqParamNum;                 /* 24 */
    struct SfxSeqParamSt *pSeqParam; /* 28 */

    struct {
        unsigned int Frame;     /* 0 */
        char szName[26];        /* 4 */
        unsigned short sfx_idx; /* 30 */
    } CommonParam;              /* 32 */
};

struct SfxFileHeaderSt {
    unsigned short FileID;             /* 0 */
    unsigned short ObjectNum;          /* 2 */
    char *SfxName;                     /* 4 */
    struct SfxObjHeaderSt **paObjects; /* 8 */
    unsigned int Size;                 /* 12 */
};

int SFX_DataRemap(char *pData, struct SfxObjHeaderSt **pObjHeaderTable, int num_sfx_);
int SFX_GetSeqParam(void *param, int type, int num, struct SeqQmdVecIPHeadSt *sequence, int frame);

#endif /* SEIMEI_SFXFORMAT_H */
