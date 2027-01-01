/*
 * Mi2.h (header name derived: the image names only Mi2.c)
 *
 * The Mi2 animation file: a table of objects, each with its key frames.
 */
#pragma once

typedef struct {
    unsigned int Size;
    unsigned int FileId;
    unsigned int ObjNum;
    unsigned int Frame;
} MI2_HEAD; /* derived name */

typedef struct {
    unsigned short Key;
    unsigned short FrameNum;
    int KeyNo;
    unsigned int unused[2];
    float Pos[4];
    float PosIntan[4];
    float PosOuttan[4];
    float Ang[4];
    float AngIntan[4];
    float AngOuttan[4];
    float Scl[4];
} MI2_TOD; /* derived name */

typedef struct {
    unsigned short Key;
    unsigned short FrameNum;
    unsigned short VerNum;
    unsigned short NrmNum;
    unsigned int *lpVerList;
    unsigned int *lpNrmList;
} MI2_MIME; /* derived name */

struct _anim_tbl {
    unsigned short TodKeyNum;
    unsigned short MimeKeyNum;
    unsigned short Tp2Id;
    unsigned short ObjId;
    unsigned int unused[2];
    float InitAng[4];
    float InitPos[4];
    MI2_TOD *lpTodData;
    MI2_MIME *lpMimeData;
    struct _anim_tbl *lpChild;
    struct _anim_tbl *lpSibling;
};

void RemapMi2(void *lpBuf);
