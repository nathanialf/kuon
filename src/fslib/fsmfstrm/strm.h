/*
 * strm.h: declarations of strm.c (name, types, members and macros derived).
 */
#pragma once

/* the file attribute given with a sector range */
#define STRM_ATTR_DEFAULT 0x4000

/* what a stream is doing */
enum {
    STRM_STAT_NONE,
    STRM_STAT_READY,
    STRM_STAT_REQUEST,
    STRM_STAT_READING,
    STRM_STAT_WAIT,
    STRM_STAT_END,
    STRM_STAT_CLOSE,
    STRM_STAT_BUSY
};

typedef struct {
    int iIopIndex;
    int iFileSize;
    int iReadPos;
    int iReadSize;
    unsigned short usAttr;
    int iStat;

    union {
        unsigned int uiFlag;

        struct {
            unsigned int bEnd : 1;
            unsigned int bOpen : 1;
        } bit;
    } u;

    void *pBuffer;
    char cName[256];
} STRMINFO;

void strm_InitInfo(STRMINFO *pStrm);
int strm_OpenSector(STRMINFO *pStrm, int iSector, int iSize, unsigned short usAttr);
int strm_Close(STRMINFO *pStrm);
int strm_AttachStreamBuffer(STRMINFO *pStrm, void *pBuffer);
void strm_DetachStreamBuffer(STRMINFO *pStrm);
int strm_Read(STRMINFO *pStrm, int iSize);
void strm_EndReading(STRMINFO *pStrm);
int strm_ReadSync(STRMINFO *pStrm, int iIsWait);
int strm_RequiredReading(STRMINFO *pStrm);
int strm_SetReloadSize(STRMINFO *pStrm, int iSize);
int strm_SetReadStart(STRMINFO *pStrm, int iIsStart);
