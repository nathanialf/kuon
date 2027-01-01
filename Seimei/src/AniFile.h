/*
 * AniFile.h (header name derived: the image names only AniFile.c)
 *
 * The character's animation file: a table of chunks, each with its own data.
 */
#ifndef SEIMEI_ANIFILE_H
#define SEIMEI_ANIFILE_H

typedef struct {
    unsigned int AniChunkId;
    void *lpDataTop;
    int DataNum;
    unsigned int ChunkSize;
} ANI_CHUNK_HEAD; /* derived name */

typedef struct {
    unsigned int Signature;
    unsigned int Flag;
    unsigned int Version;
    int ChunkNum;
    ANI_CHUNK_HEAD *lpChunkTable;
} ANI_HEAD; /* derived name */

typedef struct {
    short CtrlObjID;
    short YAxisObjID;
    unsigned int ProgramID;
    int Reserved;
    void *lpOwnData;
} JCON_DATA; /* derived name */

typedef struct {
    int ObjectNum;
    JCON_DATA *lpJconData;
} JCON_HEAD; /* derived name */

typedef struct {
    int Version;
    unsigned int Remapped;
    int DataNum;
    JCON_HEAD **lpJconHead;
} JCN_FILE_HEAD; /* derived name */

void SetAniData(int Index, void *lpMdlLink);

#endif /* SEIMEI_ANIFILE_H */
