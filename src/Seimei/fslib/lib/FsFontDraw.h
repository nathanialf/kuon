/*
 * FsFontDraw.h (header name derived: the image names only FsFontDraw.c)
 *
 * The font library's drawing side: the DMA packets and their buffer.
 */
#ifndef FSFONTDRAW_H
#define FSFONTDRAW_H

#include "FsFont.h"

/* what FsFont_SetMode sets (type name derived) */
typedef enum {
    FSFONT_MODE_TRANS,
    FSFONT_MODE_CONTEXT,
    FSFONT_MODE_DMAOVERDRAW,
    FSFONT_MODE_FFMD,
    FSFONT_MODE_MAX
} FSFONT_MODE;

extern float BugPath[300][64][2];

unsigned int FsFont_GetDmaBufferSize(unsigned int uiStrNum, int iUseItalicFlag);
void FsFont_SetDmaBuffer(void *pDmaBuffer, unsigned int uiDmaBufferSize);
void FsFont_SetMode(FSFONT_MODE Mode, int iNum);
void FontDrawRect(int texID, float *pos, unsigned int *color, float *uv, float offsetTop);
int FsFontBegin(void);
int FsFontEnd(void);
void FsFontReSetSendTexFlag(void);
int FsFontGetSendTexFlag(void);
void FontSetRefCurrentPtr(struct _FS_FONT_ST *pCurrent);
void FontSetRefStatePtr(struct _FS_FONT_DRAW_STATE_ST *pState);
void FsFontInitBugPath(void);

#endif
