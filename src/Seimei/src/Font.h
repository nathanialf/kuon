/*
 * Font.h (header name derived: the image names only Font.c)
 *
 * The font the debug and system text is drawn with.
 */
#pragma once

#include "../fslib/lib/FsFontRect.h"

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} FONT_COLOR; /* derived name */

void FontInit(int Type);         /* the parameter is unused: its name is derived */
void FontDrawBegin(int bPacket); /* the parameter is unused: its name is derived */
void FontDrawEnd(void);
void SetFontColor(FONT_COLOR col);
void SetFontColorRGBA(unsigned int rgba);
void SetLastFontColor(void);
void GetFontColor(FONT_COLOR *col);
void FontPrintXY(float x, float y, char *lpFormat, ...);
void FontPrintInRect(float left, float top, float right, float bottom, char *lpFormat, ...);
void TransFontTex(void);

/* The font library's records and entry points, whose headers are not in the tree yet. */
struct _FS_CCM_BLOCK_ST {
    unsigned int low;
    unsigned int high;
    unsigned int iGlyph;
};

struct _FS_CCM_GLYPH_ST {
    float left;
    float top;
    float right;
    float bottom;
    short offset;
    short width;
    short advance;
    short texID;
};

struct _FS_CCM_HEADER_ST {
    unsigned int version;
    unsigned int size;
    short fontHeight;
    short texWidth;
    short texHeight;
    short bpp;
    short nBlock;
    short nGlyph;
    struct _FS_CCM_BLOCK_ST *pBlock;
    struct _FS_CCM_GLYPH_ST *pGlyph;
    unsigned char charCode;
    unsigned char isBigEndian;
    unsigned char nTex;
    unsigned char reserved;
};

struct _FS_FONT_ST {
    unsigned char *pTex[16];
    struct _FS_CCM_HEADER_ST *pCCM;
    unsigned int baseColor[4];
    unsigned int color[4];
    float italicParam;
    float spaceX[2];
    float spaceY[2];
    float scaleX[3];
    float scaleY[3];
    unsigned int reserved;
    unsigned char alignX : 2;
    unsigned char alignY : 2;
    unsigned char isRubyCenter : 1;
    unsigned char isDisableColor : 1;
    unsigned char dummy : 2;
    unsigned char dummy2[3];
    char brightness;
    unsigned char piecePixel;
    unsigned short moveRange;
    unsigned char aGeneralBuffer[64];
};

typedef enum {
    FSFONT_MODE_TRANS = 0,
    FSFONT_MODE_CONTEXT = 1,
    FSFONT_MODE_DMAOVERDRAW = 2,
    FSFONT_MODE_FFMD = 3,
    FSFONT_MODE_MAX = 4,
} FSFONT_MODE; /* derived name */

int FsFontInit(struct _FS_FONT_ST *p);
struct _FS_FONT_ST *FsFontSetCurrent(struct _FS_FONT_ST *p);
int FsFontSetCCMBuf(void *pCCMFileBuf);
int FsFontSetTexBuf(int id, void *pTexFileBuf);
int FsFontSetColor(unsigned int color);
int FsFontSetBaseColor(unsigned int color);
int FsFontSetScale(float x, float y);
int FsFontSetAlignment(int alignFlag);
int FsFontSetMaxChar(float n);
int FsFontGetLineHeight(float *pHeight);
int FsFontSetBrightness(char brightness);
int FsFontDrawText(float x, float y, unsigned short *str);
int FsFontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str);
int FsFontReplaceText(void *dstStr, void *srcStr, char *vlist);
unsigned int FsFont_GetDmaBufferSize(unsigned int uiStrNum, int iUseItalicFlag);
void FsFont_SetDmaBuffer(void *pDmaBuffer, unsigned int uiDmaBufferSize);
void FsFont_SetMode(FSFONT_MODE Mode, int iNum);
int FsFontBegin(void);
int FsFontEnd(void);
void FsFontReSetSendTexFlag(void);
int FsFontGetSendTexFlag(void);
void FsFontInitBugPath(void);
