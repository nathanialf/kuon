/*
 * FsFont.h (header name derived: the image names only FsFont.c)
 *
 * The font library: the glyph file, the current font and its text options.
 */
#ifndef FSFONT_H
#define FSFONT_H

#include "FsFontRect.h"

/* what the entry points return (derived names) */
#define FSFONT_OK 0
#define FSFONT_ERR_OPTION -3   /* an unknown [#x] option */
#define FSFONT_ERR_NO_GLYPH -4 /* the font has no such character */
#define FSFONT_ERR_HEX -6      /* a colour option without its digits */
#define FSFONT_ERR_RECT -8     /* the text leaves the rectangle */
#define FSFONT_ERR_FORMAT -9   /* vsprintf failed */
#define FSFONT_ERR_WIDE -10    /* the format has an l before a character or a string */
#define FSFONT_ERR_CONV -11    /* a text does not convert between UTF-16 and UTF-8 */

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
    const unsigned char *pTex[16];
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
    unsigned long colorMask;
    struct _DRAW_STATE_FLAG_ST flag;
    unsigned char dummy[3];
    struct _FS_FONT_RECT_ST rect;
    unsigned short (*charNextFP)(unsigned char **);
    unsigned short (*charCheckFP)(unsigned char *);
    float lineHeight;
    int currentLine;
    int isBegin;
#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
    float maxChar;
    unsigned char lastAlpha;
    char dummyCode;
    unsigned char dummy2[2];
#endif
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

int FsFontInit(struct _FS_FONT_ST *p);
struct _FS_FONT_ST *FsFontSetCurrent(struct _FS_FONT_ST *p);
int FsFontSetCCMBuf(void *pCCMFileBuf);
int FsFontSetTexBuf(int id, void *pTexFileBuf);
struct _FS_CCM_GLYPH_ST *FontFindGlyph(unsigned short code);
#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
int FsFontSetMaxChar(float n);
#endif
int FsFontSetColor(unsigned int color);
int FsFontSetBaseColor(unsigned int color);
int FsFontSetDisableColor(void);
int FsFontSetEnableColor(void);
int FsFontSetScale(float x, float y);
int FsFontSetAlignment(int alignFlag);
int FsFontSetPiecesParam(unsigned char piecePixel, unsigned short moveRange);
int FsFontSetBrightness(char brightness);
int FsFontGetLineHeight(float *pHeight);
int FsFontGetSize(float *pWidth, float *pHeight, unsigned short *str, unsigned short lastCode);
int FontGetLineSize(float *pWidth, float *pHeight, float *pLine, unsigned short *str,
                    unsigned short lastCode, unsigned short nextCode,
                    struct _FS_FONT_RECT_ST *pRect);
int FontOption(unsigned char **pStr, unsigned char isSizeCheck);
int FsFontDrawText(float x, float y, unsigned short *str, ...);
int FsFontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str, ...);
int FontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str, float *lineWidthAry);
int FsFontReplaceText(void *dstStr, void *srcStr, ...);
#if defined(VERSION_KOR) || defined(VERSION_JPN)
int FontDrawChar(unsigned short code, float *lineWidthAry);
#else
int FontDrawChar(unsigned short code, unsigned int isLast);
#endif
unsigned short FontCharNext_UTF16(unsigned char **pp);
unsigned short FontCharNext_SJIS(unsigned char **pp);
unsigned short FontCharCheck_UTF16(unsigned char *p);
unsigned short FontCharCheck_SJIS(unsigned char *p);
void FontInitTable(void);

#endif /* FSFONT_H */
