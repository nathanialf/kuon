/*
 * libmpeg_internal.h  (derived name: the file name is ours)
 *
 * libmpeg's declarations that are not public SDK API: the decoder's record
 * and the helpers its members call across files.  In this release every
 * decoder variable lives in that record, which the helpers take as their
 * first argument; the fields that hold what release 2.2 kept in named
 * globals carry those globals' names.  Only what this tree uses is declared.
 */
#ifndef SCE_LIBMPEG_INTERNAL_H
#define SCE_LIBMPEG_INTERNAL_H

#include <libipu.h>

/* one entry of the callback table, by callback type */
typedef struct { /* field names derived */
    sceMpegCallback func;
    void *data;
    int gp; /* the registering module's gp, restored around the call */
} MpegCb;   /* derived name */

/* the arena the frame buffers and the stream-callback table are allocated
 * out of: the work area after the decoder record.  Allocations past the
 * dynamic mark are released by _alalcFree on each new sequence size. */
typedef struct {          /* field names derived */
    unsigned int base;    /* 0x00 */
    unsigned int size;    /* 0x04 */
    unsigned int cur;     /* 0x08 the next free byte */
    unsigned int dynamic; /* 0x0C where the per-sequence allocations start */
} MpegHeap;               /* derived name */

/* one reference's copy descriptor, the argument a _rix or _ri0
 * routine takes: where the prediction goes, the horizontal fraction, the rows
 * read from the first and the second source block, the source row step and
 * the two source blocks (the second is the next block down) */
typedef struct { /* field names derived */
    void *dst;   /* 0x00 */
    int xoff;    /* 0x04 */
    int rows0;   /* 0x08 */
    int rows1;   /* 0x0C */
    int stride;  /* 0x10 */
    void *src0;  /* 0x14 */
    void *src1;  /* 0x18 */
} MCRefDesc;     /* derived name */

/* one macroblock's motion-compensation record, 0x140 bytes: the motion compensation sets
 * the flags and the destination, _getRef0 appends one reference per call
 * (the two source addresses DMA'd into refBuf, the copy routines and their
 * descriptors), _decMB0 has the IPU write its output (the intra block or the
 * residual) into ipuBuf and _doMC finishes it.  Every field name is ours. */
typedef struct {                         /* field names derived */
    int refBuf;                          /* 0x000 scratchpad area the references land in */
    int ipuBuf;                          /* 0x004 scratchpad area the IPU writes into */
    void *srcAddr[2][4];                 /* 0x008 */
    void (*lumaFn[4])(MCRefDesc *ref);   /* 0x028 */
    void (*chromaFn[4])(MCRefDesc *ref); /* 0x038 */
    MCRefDesc luma[4];                   /* 0x048 */
    MCRefDesc chroma[4];                 /* 0x0B8 */
    void *dst;                           /* 0x128 */
    int count;                           /* 0x12C */
    int intra;                           /* 0x130 */
    int coded;                           /* 0x134 */
    int busy;                            /* 0x138 the reference DMA is under way */
    int skip;                            /* 0x13C no residual: the prediction is the block */
} MCRecord;                              /* derived name */

/* two records, double-buffered (one is filled while the other is finished),
 * and the index of the current one */
typedef struct {     /* field names derived */
    MCRecord rec[2]; /* 0x000 */
    int cur;         /* 0x280 */
    int aux;         /* 0x284 */
} MCState;           /* derived name */

/* a reference image: its uncached buffer address and its size in pixels and
 * in macroblocks */
typedef struct {              /* field names derived */
    int buf;                  /* 0x00 */
    int width;                /* 0x04 */
    int height;               /* 0x08 */
    int widthMB;              /* 0x0C */
    int heightMB;             /* 0x10 */
    int pad14;                /* 0x14 */
    long long pts;            /* 0x18 */
    long long dts;            /* 0x20 */
    int decoded;              /* 0x28 */
    int picture_coding_type;  /* 0x2C */
    int picture_structure;    /* 0x30 */
    int progressive_sequence; /* 0x34 */
    int progressive_frame;    /* 0x38 */
    int top_field_first;      /* 0x3C */
    int repeat_first_field;   /* 0x40 */
    int centerOffX[3];        /* 0x44 */
    int centerOffY[3];        /* 0x50 */
    int dispWidth;            /* 0x5C */
    int dispHeight;           /* 0x60 */
} RefImage;                   /* derived name */

/* the decoder's own record, 0x10C0 bytes at the head of the work area
 * sceMpegCreate is given; the handle's sys field points at it */
typedef struct MpegSys {                   /* field names derived */
    int isEnd;                             /* 0x000 the stream's end was reached */
    int refCount;                          /* 0x004 pictures decoded since the last flush */
    int outState;                          /* 0x008 0 none yet, 1 decoding, 2 output started */
    MpegCb cb[7];                          /* 0x00C by callback type */
    struct StrCb *strCb;                   /* 0x060 sceMpegAddStrCallback's table, 64 entries */
    int nStrCb;                            /* 0x064 */
    sceIpuDmaEnv dmaEnv;                   /* 0x068 what sceIpuStopDMA saves */
    int usePtsGap;                         /* 0x08C sceMpegSetDefaultPtsGap */
    long long ptsGap;                      /* 0x090 */
    int lastPts;                           /* 0x098 the stamp of the picture last output */
    long long lastShow;                    /* 0x0A0 and its display count */
    int halfCount;                         /* 0x0A8 odd half-gaps carried */
    int ni, np, nb;                        /* 0x0AC sceMpegSetDecodeMode */
    int iCount;                            /* 0x0B8 I, P and B pictures seen in the GOP */
    int pCount;                            /* 0x0BC */
    int bCount;                            /* 0x0C0 */
    int frameBase;                         /* 0x0C4 totalFrames at the first output */
    int csc;                               /* 0x0C8 sceMpegGetPicture: convert to RGB */
    int centerOffX[3];                     /* 0x0CC frame_centre_horizontal_offset */
    int centerOffY[3];                     /* 0x0D8 frame_centre_vertical_offset */
    int dispWidth;                         /* 0x0E4 display_horizontal_size */
    int dispHeight;                        /* 0x0E8 display_vertical_size */
    int picStructure;                      /* 0x0EC the first picture's structure */
    int imageBuff;                         /* 0x0F0 the output buffer, uncached */
    int buffWidth;                         /* 0x0F4 in pixels, 0 for a packed buffer */
    int buffHeight;                        /* 0x0F8 */
    int buffSize;                          /* 0x0FC in macroblocks */
    int brokenLink;                        /* 0x100 sceSetBrokenLink */
    long long ptm;                         /* 0x108 sceSetPtm */
    int ptmState;                          /* 0x110 1 set, 2 armed, 0 used */
    int frameBuff[3];                      /* 0x114 the three reference frames */
    MpegHeap heap;                         /* 0x120 */
    int totalFrames;                       /* 0x130 */
    int isError;                           /* 0x134 */
    int isSecondField;                     /* 0x138 */
    int horizontal_size;                   /* 0x13C */
    int vertical_size;                     /* 0x140 */
    int widthMB;                           /* 0x144 */
    int heightMB;                          /* 0x148 */
    int bit_rate_value;                    /* 0x14C */
    int vbv_buffer_size_value;             /* 0x150 */
    int progressive_sequence;              /* 0x154 */
    int chroma_format;                     /* 0x158 */
    int matrix_coefficients;               /* 0x15C */
    int display_horizontal_size;           /* 0x160 */
    int display_vertical_size;             /* 0x164 */
    int picture_coding_type;               /* 0x168 */
    int full_pel_forward_vector;           /* 0x16C */
    int forward_f_code;                    /* 0x170 */
    int full_pel_backward_vector;          /* 0x174 */
    int backward_f_code;                   /* 0x178 */
    int f_code[2][2];                      /* 0x17C */
    int picture_structure;                 /* 0x18C */
    int top_field_first;                   /* 0x190 */
    int frame_pred_frame_dct;              /* 0x194 */
    int concealment_motion_vectors;        /* 0x198 */
    int repeat_first_field;                /* 0x19C */
    int progressive_frame;                 /* 0x1A0 */
    int frame_center_horizontal_offset[3]; /* 0x1A4 */
    int frame_center_vertical_offset[3];   /* 0x1B0 */
    int closed_gop;                        /* 0x1BC */
    int broken_link;                       /* 0x1C0 */
    int trFrameNumber;                     /* 0x1C4 */
    int sp_dcr;                            /* 0x1C8 */
    int qscqsc;                            /* 0x1CC */
    RefImage *forwFrame;                   /* 0x1D0 */
    RefImage *backFrame;                   /* 0x1D4 */
    RefImage *curFrame;                    /* 0x1D8 */
    RefImage *zFrame;                      /* 0x1DC */
    RefImage *forwTop;                     /* 0x1E0 */
    RefImage *backTop;                     /* 0x1E4 */
    RefImage *curTop;                      /* 0x1E8 */
    RefImage *zTop;                        /* 0x1EC */
    RefImage *forwBot;                     /* 0x1F0 */
    RefImage *backBot;                     /* 0x1F4 */
    RefImage *curBot;                      /* 0x1F8 */
    RefImage *zBot;                        /* 0x1FC */
    RefImage refFrame0;                    /* 0x200 */
    RefImage refFrame1;                    /* 0x268 */
    RefImage refFrame2;                    /* 0x2D0 */
    RefImage refTop0;                      /* 0x338 */
    RefImage refTop1;                      /* 0x3A0 */
    RefImage refTop2;                      /* 0x408 */
    RefImage refBot0;                      /* 0x470 */
    RefImage refBot1;                      /* 0x4D8 */
    RefImage refBot2;                      /* 0x540 */
    MCState mbcont;                        /* 0x5A8 */
    int isTop32dirty;                      /* 0x830 */
    int refBlockp;                         /* 0x834 */
    int isOutputPicture;                   /* 0x838 */
    long long headerPts;                   /* 0x840 */
    long long headerDts;                   /* 0x848 */
    int top32;                             /* 0x850 */
    int top32len;                          /* 0x854 */
    int load_intra_quantizer_matrix;       /* 0x858 */
    int load_non_intra_quantizer_matrix;   /* 0x85C */
    int isMpeg2;                           /* 0x860 */
    int tmpRefBase;                        /* 0x864 the 1024-frame window's base */
    int trFrameNumberA;                    /* 0x868 the highest frame number seen */
    int tmpRefGOPreset;                    /* 0x86C */
    sceMpeg *mp;                           /* 0x870 the handle */
    int pad874[3];                         /* 0x874 */
    long long ipuTags[260];                /* 0x880 _sendDataToIPU's DMA chain, plus alignment */
    int isAborted;                         /* 0x10A0 sceMpegGetPicture is to give up */
    int pad10A4[7];                        /* 0x10A4 */
} MpegSys;                                 /* derived name */

/* the bitstream reader state: the 64 bit accumulator _sysbitFlush shifts
 * bits out of, the ring of bytes the IPU feeds it from, and the bit position */
typedef struct {         /* field names derived */
    long long buf;       /* 0x00 */
    unsigned char *base; /* 0x08 */
    unsigned char *p;    /* 0x0C */
    unsigned int cnt;    /* 0x10 */
    long long pos;       /* 0x18 */
    unsigned char *wrap; /* 0x20 */
    unsigned char *end;  /* 0x24 */
    int size;            /* 0x28 */
} SysBit;                /* derived name */

void _ErrMessage(char *msg);
void _Error(MpegSys *p, char *msg);
void _Error1(MpegSys *p, char *fmt, int val);
int _alalcAlloc(MpegSys *p, MpegHeap *heap, int size, unsigned int align);
void _alalcFree(MpegHeap *heap);
void _alalcInit(MpegHeap *heap, int base, int size);
void _alalcSetDynamic(MpegHeap *heap);
void _clearEach(MpegSys *p);
void _clearOnce(MpegSys *p);
int _decPicture(MpegSys *p);
int _decodeOrSkip(sceMpeg *mp, int count, int limit);
int _decodeOrSkipField(sceMpeg *mp, int count, int limit);
int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
int _defRestartDMA(sceMpeg *mp, void *cbdata, void *data);
int _defStopDMA(sceMpeg *mp, void *cbdata, void *data);
void _dispRefImage(MpegSys *p, RefImage *img, int frame);
void _dispRefImageField(MpegSys *p, RefImage *top, RefImage *bot, int frame);
int _dispatchMpegCallback(sceMpeg *mp, int *cbdata);
int _dispatchMpegCbNodata(sceMpeg *mp);
void _extensionAndUserData(MpegSys *p);
int _getpic(sceMpeg *mp);

void _initSeq(sceMpeg *mp);
void _initSeqAgain(MpegSys *p);
void _ipuSetMPEG1(int on);
void _lastFrame(MpegSys *p);
unsigned int _nextBit(MpegSys *p, int bits);
int _nextHeader(MpegSys *p);
void _nextStartCode(MpegSys *p);
int _peepBit(MpegSys *p, int bits);
void _flushBuf(MpegSys *p, int bits);
int _ipuVdec(MpegSys *p, int tbl);
long long _waitIpuIdle64(MpegSys *p);
void _extrainfo(MpegSys *p);
int _pictureData0(MpegSys *p);
void _csc_storeRefImage(MpegSys *p, RefImage *img);
void _sequenceHeader(MpegSys *p);
void _sequenceExtension(MpegSys *p);
void _sequenceDisplayExtension(MpegSys *p);
void _sequenceScalableExtension(MpegSys *p);
void _unknown_extension(MpegSys *p);
void _pictureSpatialScalableExtension(MpegSys *p);
void _pictureTemporalScalableExtension(MpegSys *p);
void _outputFrame(MpegSys *p, int frame, int refCount);
int _sceMpegFlush(sceMpeg *mp);
void _sendDataToIPU(MpegSys *p, int data, int size);
void _sendIpuCommand(MpegSys *p, unsigned int cmd);
int _sysbitGet(int *self, int n);
void _sysbitInit(int *bs, int base, int wrap, int size);
void _sysbitJump(int *bs, int bytes);
int _sysbitMarker(int *self);
int _sysbitNext(void *bs, int n);
int _sysbitPtr(int *bs, int bits);
long long _type2id(int type, int ch);
int _updateRefImage(MpegSys *p, int second);
void _waitIpuIdle(MpegSys *p);

void _pictureHeader(MpegSys *p);
void _groupOfPicturesHeader(MpegSys *p);
void _pictureCodingExtension(MpegSys *p);
void _quantMatrixExtension(MpegSys *p);
void _pictureDisplayExtension(MpegSys *p);
void _copyrightExtension(MpegSys *p);

int _waitBdecOut(MpegSys *p);
int _dmVector(MpegSys *p);
int _sliceB(MpegSys *p);
int _mbAddressIncrement(MpegSys *p);
void _doMC(MpegSys *p, int idx);
void receiveDataFromIPU(int addr, int size);
void _dualPrimeVector(MpegSys *p, int *DMV, int *dmvector, int mvx, int mvy);

void _motionVectors(MpegSys *p, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
                    int mv_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);

void _motionVector(MpegSys *p, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv,
                   int mvscale, int full_pel);

int _motionComp0(MpegSys *p, int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int *dmvector);

void _getAllRefs(MpegSys *p, int x, int y, int mbflags, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int *dmvector);

void _getRef0(MpegSys *p, RefImage *img, int lineOff, int predIdx, int yoff, int h, int x, int y,
              int mvx, int mvy, int fld, int avg);

void dmaRefImage(MpegSys *p);
void _rix_000(MCRefDesc *ref);
void _rix_001(MCRefDesc *ref);
void _rix_010(MCRefDesc *ref);
void _rix_011(MCRefDesc *ref);
void _rix_100(MCRefDesc *ref);
void _rix_101(MCRefDesc *ref);
void _rix_110(MCRefDesc *ref);
void _rix_111(MCRefDesc *ref);
void _ri0_000(MCRefDesc *ref);
void _ri0_001(MCRefDesc *ref);
void _ri0_010(MCRefDesc *ref);
void _ri0_011(MCRefDesc *ref);
void _ri0_100(MCRefDesc *ref);
void _ri0_101(MCRefDesc *ref);
void _ri0_110(MCRefDesc *ref);
void _ri0_111(MCRefDesc *ref);
void _copyAddRefImage(void *dst, void *ref, void *diff);
void _copyRefImage(void *dst, void *src);

extern unsigned char _defIQM[64];
extern unsigned char _defNIQM[64];

#endif /* SCE_LIBMPEG_INTERNAL_H */
