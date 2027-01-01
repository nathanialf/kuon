/*
 * Miz.h (header name derived: the image names only Miz.c)
 *
 * The Miz animation file: the Mi2 layout with morph channels and link targets.
 */
#pragma once

typedef struct {
    unsigned int Size;
    unsigned int FileId;
    unsigned int ObjNum;
    unsigned int Frame;
} MIZ_HEAD; /* derived name */

typedef struct {
    unsigned short Key;
    unsigned short FrameNum;
    unsigned int unused[3];
    float Pos[4];
    float PosIntan[4];
    float PosOuttan[4];
    float Ang[4];
    float AngIntan[4];
    float AngOuttan[4];
    float Scl[4];
} MIZ_TOD; /* derived name */

typedef struct {
    unsigned short Key;
    unsigned short FrameNum;
    unsigned short VerNum;
    unsigned short NrmNum;
    unsigned int *lpVerList;
    unsigned int *lpNrmList;
} MIZ_MIME; /* derived name */

typedef struct {
    unsigned short Key;
    unsigned short FrameNum;
    float MorphValue;
    float MorphIntan;
    float MorphOuttan;
} MIZ_MORPH; /* derived name */

typedef struct {
    unsigned int KeyNum;
    unsigned int ObjId;
    unsigned int *lpMorphList;
    unsigned int dummy;
} MIZ_MORPH_CHAN; /* derived name */

typedef struct {
    unsigned short Frame;
    unsigned short LinkObjId;
    unsigned int unused[3];
    float LinkPos[4];
    float LinkAng[4];
    float LinkScl[4];
} MIZ_LINK; /* derived name */

struct _anim_tbl {
    unsigned short TodKeyNum;
    unsigned short MimeKeyNum;
    unsigned short Tp2Id;
    unsigned short ObjId;
    short AnimType;
    unsigned short MorphChanNum;
    unsigned short LinkTargetNum;
    unsigned short unused;
    float InitAng[4];
    float InitPos[4];
    MIZ_TOD *lpTodData;
    MIZ_MIME *lpMimeData;
    MIZ_MORPH_CHAN *lpMorphChanData;
    MIZ_LINK *lpLinkData;
    struct _anim_tbl *lpChild;
    struct _anim_tbl *lpSibling;
};

typedef struct {
    unsigned char *lpMiz;
    float Frame;
    unsigned char bPlay;
    unsigned char unused[7];
} MORPH_MNG; /* derived name */

void RemapMiz(void *lpBuf);
