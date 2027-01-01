/*
 * MmoFont.c (file name derived): the movie message's font: one font, its DMA buffer and its glyph file.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */

#include "MmoFont.h"
#include "MmoFsFontDraw.h"
#include "sce/stddef.h"
#include "sce/string.h"

#define DMA_BUFFER_SIZE 0x8000
#define DMA_CHAR_NUM 64

typedef struct {
    int isInit;
    int isBegin;
    int reserve[3];
    struct _FS_FONT_ST font;
    unsigned int bufferSize;
    void *pBuffer;
} FONT_SYSTEM;

static unsigned char s_aWorkBuffer[DMA_BUFFER_SIZE];
static FONT_SYSTEM s_System;

static void Terminate(void) /* derived name */
{
    if (s_System.isInit)
        memset(&s_System, 0, sizeof(s_System));
}

void Font_Initialize(void)
{
    if (MmoFsFontInit(&s_System.font)) {
        Terminate();
        return;
    }
    MmoFsFont_SetMode(FSFONT_MODE_TRANS, 1);
    MmoFsFont_SetMode(FSFONT_MODE_DMAOVERDRAW, 1);
    MmoFsFont_SetMode(FSFONT_MODE_CONTEXT, 0);
    MmoFsFont_SetMode(FSFONT_MODE_FFMD, 0);
    MmoFsFont_SetMode(FSFONT_MODE_TRANSTEX, 1);
    s_System.bufferSize = MmoFsFont_GetDmaBufferSize(DMA_CHAR_NUM, 0);
    s_System.pBuffer = s_aWorkBuffer;
    if (s_System.bufferSize > DMA_BUFFER_SIZE) {
        Terminate();
        return;
    }
    MmoFsFont_SetDmaBuffer(s_System.pBuffer, s_System.bufferSize);
    MmoFsFontSetBaseColor(0x7F7F7F7F);
    s_System.isInit = 1;
}

void Font_SetTexture(struct _FS_CCM_HEADER_ST *pCCM, void *pTex)
{
    struct _FS_CCM_HEADER_ST *pOld;

    if (pCCM) {
        pOld = s_System.font.pCCM;
        if (pOld) {
            pOld->pBlock =
                (struct _FS_CCM_BLOCK_ST *)((unsigned int)pOld->pBlock - (unsigned int)pOld);
            pOld->pGlyph =
                (struct _FS_CCM_GLYPH_ST *)((unsigned int)pOld->pGlyph - (unsigned int)pOld);
            s_System.font.pCCM = NULL;
        }
        MmoFsFontSetCCMBuf(pCCM);
        MmoFsFontSetTexBuf(0, pTex);
    }
}

void Font_Begin(void)
{
    if (s_System.isInit) {
        MmoFsFontSetCurrent(&s_System.font);
        MmoFsFontBegin();
        s_System.isBegin = 1;
    }
}

void Font_End(void)
{
    if (s_System.isInit) {
        MmoFsFontEnd();
        s_System.isBegin = 0;
    }
}

void Font_Print2Xy(int x, int y, unsigned short *str)
{
    if (s_System.isInit && str)
        MmoFsFontDrawText(x, y, str);
}

int Font_SetAlignment(int alignment)
{
    return MmoFsFontSetAlignment(alignment);
}

int Font_SetMargin(float x, float y)
{
    return MmoFsFontSetMargin(x, y);
}

int Font_GetSize(float *pWidth, float *pHeight, unsigned short *str)
{
    return MmoFsFontGetSize(pWidth, pHeight, str, 0);
}

int Font_GetPos(float *pX, float *pY)
{
    return MmoFsFontGetPos(pX, pY);
}
