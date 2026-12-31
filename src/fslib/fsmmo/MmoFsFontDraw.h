/*
 * MmoFsFontDraw.h (header name derived)
 *
 * The font library's drawing side: the DMA packets and their buffer.
 */
#ifndef MMOFSFONTDRAW_H
#define MMOFSFONTDRAW_H

#include "MmoFsFont.h"

/* what MmoFsFont_SetMode sets (type name derived) */
typedef enum {
    FSFONT_MODE_TRANS,
    FSFONT_MODE_CONTEXT,
    FSFONT_MODE_DMAOVERDRAW,
    FSFONT_MODE_FFMD,
    FSFONT_MODE_TRANSTEX, /* derived name */
    FSFONT_MODE_MAX
} FSFONT_MODE;

unsigned int MmoFsFont_GetDmaBufferSize(unsigned int uiStrNum, int iUseItalicFlag);
void MmoFsFont_SetDmaBuffer(void *pDmaBuffer, unsigned int uiDmaBufferSize);
void MmoFsFont_SetMode(FSFONT_MODE Mode, int iNum);
void MmoFontDrawRect(int texID, float *pos, unsigned int *color, float *uv, float offsetTop);
int MmoFsFontBegin(void);
int MmoFsFontEnd(void);
void MmoFontSetRefCurrentPtr(struct _FS_FONT_ST *pCurrent);
void MmoFontSetRefStatePtr(struct _FS_FONT_DRAW_STATE_ST *pState);

#endif
