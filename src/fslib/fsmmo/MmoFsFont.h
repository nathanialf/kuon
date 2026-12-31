/*
 * MmoFsFont.h (header name derived)
 *
 * The font library: the font, the glyph file and the state of the text being drawn. Types and
 * members are the ones the debug record of FsFont.c, the game's copy, gives.
 */
#ifndef MMOFSFONT_H
#define MMOFSFONT_H

#include "MmoFsFontRect.h"

/* what the entry points return (derived names) */
#define FSFONT_OK 0
#define FSFONT_ERR_OPTION -3   /* an unknown [#x] option */
#define FSFONT_ERR_NO_GLYPH -4 /* the font has no such character */
#define FSFONT_ERR_HEX -6      /* a colour option without its digits */
#define FSFONT_ERR_RECT -8     /* the text leaves the rectangle */
#define FSFONT_ERR_FORMAT -9   /* vsprintf failed */

/* a run of consecutive character codes */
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

/* the glyph file */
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

/* a font; its pairs are indexed by "is this ruby" */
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
    unsigned char dummy : 3;
    unsigned char dummy2[3];
    unsigned char aGeneralBuffer[64];
};

struct _DRAW_STATE_FLAG_ST {
    unsigned char isColor : 1;
    unsigned char isAlpha : 1;
    unsigned char isBold : 1;
    unsigned char isItalic : 1;
    unsigned char ruby : 2;
    unsigned char isInit : 1;
    unsigned char dummy : 1;
};

/* the state of the text being drawn */
struct _FS_FONT_DRAW_STATE_ST {
    float x;
    float y;
    float scaledHeight[2];
    float nextHeight[2];
    float saveX;
    float saveY;
    unsigned char tb[256];
    float screenW;
    float screenH;
    unsigned int colorMask;
    struct _DRAW_STATE_FLAG_ST flag;
    unsigned char dummy[3];
    struct _FS_FONT_RECT_ST rect;
    unsigned short (*charNextFP)(unsigned char **);
    unsigned short (*charCheckFP)(unsigned char *);
    float lineHeight;
    int currentLine;
    int isBegin;
};

union _COLOR_UN {
    struct {
        unsigned char r;
        unsigned char g;
        unsigned char b;
        unsigned char a;
    };

    unsigned int color;
};

int MmoFsFontInit(struct _FS_FONT_ST *p);
struct _FS_FONT_ST *MmoFsFontSetCurrent(struct _FS_FONT_ST *p);
int MmoFsFontSetCCMBuf(void *pCCMFileBuf);
int MmoFsFontSetTexBuf(int id, void *pTexFileBuf);
struct _FS_CCM_GLYPH_ST *MmoFontFindGlyph(unsigned short code);
int MmoFsFontSetColor(unsigned int color);
int MmoFsFontSetBaseColor(unsigned int color);
int MmoFsFontSetScale(float x, float y);
int MmoFsFontGetLineHeight(float *pHeight);
int MmoFsFontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str, ...);
int MmoFsFontReplaceText(void *dstStr, void *srcStr, ...);
int MmoFsFontSetAlignment(int alignFlag);
int MmoFsFontSetMargin(float x, float y);
int MmoFsFontGetPos(float *pX, float *pY);
int MmoFsFontGetSize(float *pWidth, float *pHeight, unsigned short *str, unsigned short lastCode);
int MmoFontGetLineSize(float *pWidth, float *pHeight, float *pLine, unsigned short *str,
                       unsigned short lastCode, unsigned short nextCode,
                       struct _FS_FONT_RECT_ST *pRect);
int MmoFontOption(unsigned char **pStr, unsigned char isSizeCheck);
int MmoFsFontDrawText(float x, float y, unsigned short *str, ...);
int MmoFontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str, float *lineWidthAry);
int MmoFontDrawChar(unsigned short code, float *lineWidthAry);
unsigned short MmoFontCharNext_UTF16(unsigned char **pp);
unsigned short MmoFontCharNext_SJIS(unsigned char **pp);
unsigned short MmoFontCharCheck_UTF16(unsigned char *p);
unsigned short MmoFontCharCheck_SJIS(unsigned char *p);
void MmoFontInitTable(void);

#endif /* MMOFSFONT_H */
