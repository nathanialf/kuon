/*
 * FsFont.c
 *
 * The font library: the current font and its options, the text's measure and
 * layout, and the character sets.
 */
#include "FsFont.h"
#include "FsFontDraw.h"
#include "FsFontRect.h"
#include "FsFontReplace.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "sce/string.h"
#include "stdarg.h"

/* the character set of a glyph file (derived names) */
#define CHARCODE_SJIS 0
#define CHARCODE_UTF16 1

/* sState.flag.ruby (derived names) */
#define RUBY_OFF 0
#define RUBY_BASE 1 /* the text under the ruby */
#define RUBY_TEXT 2 /* the ruby itself */

/* sState.tb: a digit's value and what a byte is (derived names) */
#define TB_VALUE 0x0f
#define TB_NOT_HEX 0x10
#define TB_LEAD 0x20

/* the circled numbers drawn from their own picture (derived names) */
#ifdef VERSION_JPN
#define OPT_GLYPH_TOP 0x8740
#else
#define OPT_GLYPH_TOP 0x2460
#endif
#define OPT_GLYPH_NUM 15

struct _FS_CCM_GLYPH_ST OptFontGlyph[OPT_GLYPH_NUM] = {
#include "FsFont/OptFontGlyph.inc"
};

static struct _FS_FONT_DRAW_STATE_ST sState;
static struct _FS_FONT_ST *sCurrentP;

/* copies the colours of the four corners (derived name) */
#define COPY_COLOR(dst, src)                                                                       \
    {                                                                                              \
        (dst)[0] = (src)[0];                                                                       \
        (dst)[1] = (src)[1];                                                                       \
        (dst)[2] = (src)[2];                                                                       \
        (dst)[3] = (src)[3];                                                                       \
    }

/* takes the bits that a mask names from the base colour (derived name) */
#define RESET_MASKED_COLOR(mask)                                                                   \
    {                                                                                              \
        sCurrentP->color[0] =                                                                      \
            (sCurrentP->baseColor[0] & (mask)) + (sCurrentP->color[0] & ~(mask));                  \
        sCurrentP->color[1] =                                                                      \
            (sCurrentP->baseColor[1] & (mask)) + (sCurrentP->color[1] & ~(mask));                  \
        sCurrentP->color[2] =                                                                      \
            (sCurrentP->baseColor[2] & (mask)) + (sCurrentP->color[2] & ~(mask));                  \
        sCurrentP->color[3] =                                                                      \
            (sCurrentP->baseColor[3] & (mask)) + (sCurrentP->color[3] & ~(mask));                  \
    }

/* the helpers below are named by context: the image keeps no name for them */

/* writes a text with its arguments (derived name) */
static int ReplaceText(void *dstStr, void *srcStr, char *args)
{
    int ret;

    if (sCurrentP->pCCM->charCode != CHARCODE_SJIS)
    {
        ret = FontReplaceUnicode(dstStr, srcStr, args);
    }
    else
    {
        ret = vsprintf(dstStr, srcStr, args);
        if (ret < 0)
            ret = FSFONT_ERR_FORMAT;
    }
    return ret;
}

/* prepares the state for a text (derived name) */
static void BeginText(void)
{
    if (sCurrentP->pCCM->charCode == CHARCODE_UTF16)
    {
        sState.charNextFP = FontCharNext_UTF16;
        sState.charCheckFP = FontCharCheck_UTF16;
    }
    else
    {
        sState.charNextFP = FontCharNext_SJIS;
        sState.charCheckFP = FontCharCheck_SJIS;
    }
    sState.scaledHeight[0] = sCurrentP->pCCM->fontHeight * sCurrentP->scaleY[0];
    sState.nextHeight[0] = sState.scaledHeight[0] + sCurrentP->spaceY[0];
    sState.scaledHeight[1] = sCurrentP->pCCM->fontHeight * sCurrentP->scaleY[1];
    sState.nextHeight[1] = sState.scaledHeight[1] + sCurrentP->spaceY[1];
    sState.currentLine = 0;
    sState.lineHeight = sState.nextHeight[0] + sState.nextHeight[1];
}

/* skips an option to its closing bracket (derived name) */
static void SkipOption(unsigned char **pStr)
{
    unsigned char *p = *pStr;
    unsigned short code;

    do
    {
        code = sState.charNextFP(&p);
    } while (code && code != ']');
    *pStr = p;
}

/* whether a character is a hexadecimal digit (derived name) */
static int IsHex(unsigned short code)
{
    return !(sState.tb[code] & TB_NOT_HEX);
}

/* reads a hexadecimal number (derived name) */
static int GetHex(unsigned char *p, int n, unsigned int *pValue)
{
    int i;
    unsigned int value = 0;
    unsigned short code;

    for (i = 0; i < n; i++)
    {
        code = sState.charNextFP(&p);
        if (!IsHex(code))
            return FSFONT_ERR_HEX;
        value <<= 4;
        value += sState.tb[code] & TB_VALUE;
    }
    *pValue = value;
    return FSFONT_OK;
}

/* replaces the bits of the colour that a mask names (derived name) */
static void SetMaskedColor(unsigned int color, unsigned int mask)
{
    sCurrentP->color[0] = (sCurrentP->color[0] & ~mask) + (color & mask);
    sCurrentP->color[1] = (sCurrentP->color[1] & ~mask) + (color & mask);
    sCurrentP->color[2] = (sCurrentP->color[2] & ~mask) + (color & mask);
    sCurrentP->color[3] = (sCurrentP->color[3] & ~mask) + (color & mask);
}

static int SetRubyScale(float x, float y);






























































































int FsFontInit(struct _FS_FONT_ST *p)
{





    memset(p, 0, sizeof(struct _FS_FONT_ST));
    FontSetRefCurrentPtr(sCurrentP = p);
    FsFontSetBaseColor(0x7f7f7f7f);
    FsFontSetColor(0x7f7f7f7f);
    FsFontSetScale(1.0f, 1.0f);
    SetRubyScale(0.0f, 0.0f);
    sCurrentP->italicParam = 3.0f;
    FsFontSetAlignment(0x100);
    FsFontSetBrightness(0);


    if (!sState.flag.isInit) {
        union _COLOR_UN mask;
        FontInitTable();
        sState.flag.isInit = 1;
        sState.screenW = 640.0f;
        sState.screenH = 448.0f;


        mask.r = 255;
        mask.g = 255;
        mask.b = 255;
        mask.a = 0;
        sState.colorMask = mask.color;

#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
        sState.maxChar = 100000.0f;
        sState.lastAlpha = 127;
#endif



        FontSetRefStatePtr(&sState);
    }
    return FSFONT_OK;
}













struct _FS_FONT_ST *FsFontSetCurrent(struct _FS_FONT_ST *p)
{




    struct _FS_FONT_ST *pOld = sCurrentP;


    sCurrentP = p;
    FontSetRefCurrentPtr(p);

    return pOld;
}

















int FsFontSetCCMBuf(void *pCCMFileBuf)
{
    sCurrentP->pCCM = pCCMFileBuf;





    sCurrentP->pCCM->pBlock = (struct _FS_CCM_BLOCK_ST *)((int)sCurrentP->pCCM + (int)sCurrentP->pCCM->pBlock);
    sCurrentP->pCCM->pGlyph =
        (struct _FS_CCM_GLYPH_ST *)((int)sCurrentP->pCCM + (int)sCurrentP->pCCM->pGlyph);

    sState.nextHeight[0] = sCurrentP->pCCM->fontHeight;
    sState.scaledHeight[0] = sCurrentP->pCCM->fontHeight;

    return FSFONT_OK;
}


















int FsFontSetTexBuf(int id, void *pTexFileBuf)
{
    sCurrentP->pTex[id] = pTexFileBuf;


    return FSFONT_OK;
}









struct _FS_CCM_GLYPH_ST *FontFindGlyph(unsigned short code)
{
    struct _FS_CCM_GLYPH_ST *pGlyph = sCurrentP->pCCM->pGlyph;
    struct _FS_CCM_BLOCK_ST *pBlock = sCurrentP->pCCM->pBlock;
    int low = 0;
    int high = 0;
    int cur = 0;
    high = sCurrentP->pCCM->nBlock - 1;



    while (low <= high)
    {
        cur = (low + high) / 2;
        if (code > pBlock[cur].high)
            low = cur + 1;
        else if (code < pBlock[cur].low)
            high = cur - 1;
        else
            return &pGlyph[pBlock[cur].iGlyph + (code - pBlock[cur].low)];
    }
    return NULL;
}

















#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
int FsFontSetMaxChar(float n)
{
    sState.maxChar = n;
    sState.lastAlpha = (unsigned int)(127.0f * (n - (int)n));
    return FSFONT_OK;
}
#endif






























int FsFontSetColor(unsigned int color)
{
    sCurrentP->color[0] = color;
    sCurrentP->color[1] = color;
    sCurrentP->color[2] = color;
    sCurrentP->color[3] = color;
    return FSFONT_OK;
}












































int FsFontSetBaseColor(unsigned int color)
{
    sCurrentP->baseColor[0] = color;
    sCurrentP->baseColor[1] = color;
    sCurrentP->baseColor[2] = color;
    sCurrentP->baseColor[3] = color;
    return FSFONT_OK;
}





























int FsFontSetDisableColor(void)
{
    sCurrentP->isDisableColor = 1;

    return FSFONT_OK;
}








int FsFontSetEnableColor(void)
{
    sCurrentP->isDisableColor = 0;

    return FSFONT_OK;
}

































int FsFontSetScale(float x, float y)
{
    sCurrentP->scaleX[0] = x;
    sCurrentP->scaleY[0] = y;


    sCurrentP->scaleX[1] = x * sCurrentP->scaleX[2];
    sCurrentP->scaleY[1] = y * sCurrentP->scaleY[2];




    return FSFONT_OK;
}

/* the ruby's size against the text's (derived name) */
static int SetRubyScale(float x, float y)
{
    sCurrentP->scaleX[2] = x;
    sCurrentP->scaleY[2] = y;
    sCurrentP->scaleX[1] = sCurrentP->scaleX[0] * x;
    sCurrentP->scaleY[1] = sCurrentP->scaleY[0] * y;
    return FSFONT_OK;
}



































































int FsFontSetAlignment(int alignFlag)
{
    sCurrentP->alignX = (alignFlag & 0x30) >> 4;
    sCurrentP->alignY = (alignFlag & 0xc0) >> 6;
    sCurrentP->isRubyCenter = (alignFlag & 0x100) >> 8;

    return FSFONT_OK;
}













int FsFontSetPiecesParam(unsigned char piecePixel, unsigned short moveRange)
{
    sCurrentP->piecePixel = piecePixel;
    sCurrentP->moveRange = moveRange;

    return FSFONT_OK;
}












int FsFontSetBrightness(char brightness)
{
    sCurrentP->brightness = brightness;

    return FSFONT_OK;
}



























int FsFontGetLineHeight(float *pHeight)
{


    *pHeight = sCurrentP->pCCM->fontHeight * sCurrentP->scaleY[1] + sCurrentP->spaceY[1] +
               sCurrentP->pCCM->fontHeight * sCurrentP->scaleY[0] + sCurrentP->spaceY[0];


    return FSFONT_OK;
}
































int FsFontGetSize(float *pWidth, float *pHeight, unsigned short *str, unsigned short lastCode)
{
    return FontGetLineSize(pWidth, pHeight, NULL, str, lastCode, 0, NULL);
}

















int FontGetLineSize(float *pWidth, float *pHeight, float *pLine, unsigned short *str,
                    unsigned short lastCode, unsigned short nextCode,
                    struct _FS_FONT_RECT_ST *pRect)
{ unsigned char *p;
    unsigned short code;
    unsigned short next;
    float x = 0.0f;
    struct _FS_CCM_GLYPH_ST *pGlyph;
    float italic;
    int isRuby;
    float saveLastMargin;
    int ret;
    float charWidth;


    italic = sCurrentP->scaleX[0] * (sCurrentP->italicParam * sState.flag.isItalic);

    p = (unsigned char *)str;


    BeginText();


    *pWidth = 0.0f;
    *pHeight = sState.lineHeight;


    while (1)
    {

        code = sState.charNextFP(&p);
        next = sState.charCheckFP(p);


        if (code == lastCode && (!nextCode || next == nextCode))
        {

            x -= saveLastMargin;


            if (x > *pWidth)
                *pWidth = x;
            *pWidth += italic;
            if (pLine)
                *pLine = x;

            return p - (unsigned char *)str;
        }


        switch (code)
        {

        case '\n':

            x -= saveLastMargin;


            if (x > *pWidth)
                *pWidth = x;
            if (pLine)
                *pLine++ = x;
            x = 0.0f;
            *pHeight += sState.lineHeight;
            continue;


        case '#':

            if (next != '#')
            {
                ret = FontOption(&p, 0);
                if (ret < 0)
                    return ret;
                continue;
            }
            sState.charNextFP(&p);
            break;
        }



        pGlyph = FontFindGlyph(code);
        if (!pGlyph)
#if defined(VERSION_JPN) || defined(VERSION_KOR)
            return FSFONT_ERR_NO_GLYPH;
#else
            continue;
#endif









        isRuby = sState.flag.ruby == RUBY_TEXT;






        charWidth =
            (pGlyph->offset + pGlyph->advance) * sCurrentP->scaleX[isRuby] + sState.flag.isBold;

        if (pRect && x + charWidth > pRect->right)
        {

            if (sCurrentP->alignX)
                return FSFONT_ERR_RECT;



            x -= saveLastMargin;


            if (x > *pWidth)
                *pWidth = x;
            if (pLine)
                *pLine++ = x;

            x = pRect->left;
            *pHeight += sState.lineHeight;
            if (sState.y + sState.lineHeight > sState.rect.bottom)
                return FSFONT_ERR_RECT;
        }

        x += charWidth + sCurrentP->spaceX[isRuby];


        saveLastMargin = sCurrentP->spaceX[isRuby];
    }

}
















int FontOption(unsigned char **pStr, unsigned char isSizeCheck)
{
    int k = sCurrentP->pCCM->charCode + 1; /* the bytes of a character */ int ret; unsigned int value;
    unsigned short code;
    union _COLOR_UN clr;
    float dummy;
    float rubyW;
    float textW;
    struct _DRAW_STATE_FLAG_ST saveFlag;
    code = sState.charNextFP(pStr);

    switch (code)
    {
    case 'c':

        if (sState.flag.isColor)
        {

            if (!sCurrentP->isDisableColor)
            {

                RESET_MASKED_COLOR(sState.colorMask);
            }
        }

        else
        {
            if (!sCurrentP->isDisableColor)
            {






                *pStr += k;




                ret = GetHex(*pStr, 2, &value);
                if (ret < 0) return ret;
                clr.r = value;
                *pStr += k * 2;


                ret = GetHex(*pStr, 2, &value);
                if (ret < 0) return ret;
                clr.g = value;
                *pStr += k * 2;


                ret = GetHex(*pStr, 2, &value);
                if (ret < 0) return ret;
                clr.b = value;
                *pStr += k * 2;


                clr.a = 0;


                SetMaskedColor(clr.color, sState.colorMask);
            }
            SkipOption(pStr);
        }
        sState.flag.isColor = !sState.flag.isColor;
        break;


    case 'a':
        if (sState.flag.isAlpha)
        {

            RESET_MASKED_COLOR(~sState.colorMask);
        }





        else
        {
            *pStr += k;


            clr.color = 0;
            ret = GetHex(*pStr, 2, &value);
            if (ret < 0) return ret;
            clr.a = value;

            SetMaskedColor(clr.color, ~sState.colorMask);
            SkipOption(pStr);
        }
        sState.flag.isAlpha = !sState.flag.isAlpha;
        break;


    case 'b':
        sState.flag.isBold = !sState.flag.isBold;
        break;


    case 'i':
        sState.flag.isItalic = !sState.flag.isItalic;
        break;


    case 'r':
        if (sState.flag.ruby == RUBY_OFF)
        {
            sState.flag.ruby = RUBY_TEXT;





            *pStr += k;

            if (isSizeCheck)
            {
                unsigned int saveColor[4]; /* derived name */





                sState.saveX = sState.x;
                ret = FontGetLineSize(&rubyW, &dummy, NULL, (unsigned short *)*pStr, ']', 0, NULL);
                if (ret < 0) return ret;


                saveFlag = sState.flag;
                COPY_COLOR(saveColor, sCurrentP->color);
                sState.flag.ruby = RUBY_OFF;


                ret = FontGetLineSize(&textW, &dummy, NULL, (unsigned short *)(*pStr + ret), '#', 'r', NULL);
                if (ret < 0) return ret;

                COPY_COLOR(sCurrentP->color, saveColor);
                sState.flag = saveFlag;


                if (sCurrentP->isRubyCenter)
                    sState.x += (textW - rubyW) / 2.0f;
            }
            else
            {
                SkipOption(pStr);
                sState.flag.ruby = RUBY_BASE;
            }
        }
        else {
            sState.flag.ruby = RUBY_OFF; }
        break;


    default:
        return FSFONT_ERR_OPTION;
    }
    return FSFONT_OK;
}













int FsFontDrawText(float x, float y, unsigned short *str, ...)
{
    struct _FS_FONT_RECT_ST rect;
    unsigned short tmp[512];
    float lineWidth[32];
    float width;
    float height;
    char *args;
    int ret;








#ifndef VERSION_JPN
    memset(tmp, 0, 512);
#endif


    va_start(args, str);
    ret = ReplaceText(tmp, str, args);
    if (ret < 0) return ret;



    BeginText();


    if (sCurrentP->alignX)
    {
        ret = FontGetLineSize(&width, &height, lineWidth, tmp, 0, 0, NULL);
        if (ret < 0) return ret;
    }
    else
    {
        width = sState.screenW;
        height = sState.screenH;
    }


    sState.y = y;


    FsFontSetRect(&rect, x, y, x + width, y + height);
    return FontDrawTextInRect(&rect, tmp, lineWidth);

}













int FsFontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str, ...)
{
    unsigned short tmp[512];
    float lineWidth[32];
    float dummy;
    float height;
    char *args;
    int ret;




    va_start(args, str);
    ret = ReplaceText(tmp, str, args);
    if (ret < 0) return ret;



    BeginText();


    if (sCurrentP->alignX || sCurrentP->alignY)
    {
        ret = FontGetLineSize(&dummy, &height, lineWidth, tmp, 0, 0, pRect);
        if (ret < 0) return ret;
    }


    sState.y = sCurrentP->alignY
                   ? pRect->top + (pRect->bottom - pRect->top - height) / sCurrentP->alignY
                   : pRect->top;
    return FontDrawTextInRect(pRect, tmp, lineWidth);

}












int FontDrawTextInRect(struct _FS_FONT_RECT_ST *pRect, unsigned short *str, float *lineWidthAry)
{
    unsigned char *p;
    unsigned short code;
    int ret;
    int saveRet;
    float width;

#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    float charCount = 0.0f;
#endif


    p = (unsigned char *)str;
    width = pRect->right - pRect->left;


    sState.rect = *pRect;
    sState.x = sCurrentP->alignX ? pRect->left + (width - lineWidthAry[sState.currentLine]) / sCurrentP->alignX
               : pRect->left;
    sState.flag.isColor = 0;
    sState.flag.isBold = 0;
    sState.flag.isItalic = 0;
    COPY_COLOR(sCurrentP->color, sCurrentP->baseColor);


    saveRet = FSFONT_OK;
    while (1)
    {


#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
        if (charCount >= sState.maxChar)
            return FSFONT_OK;
#endif



        code = sState.charNextFP(&p);


        if (!code)
            break;

        if (code == ']' && sState.flag.ruby == RUBY_TEXT)
        {
            sState.flag.ruby = RUBY_BASE;
            sState.x = sState.saveX;
            continue;
        }

        switch (code)
        {
        case '\r':
            continue;

        case '\n':
            sState.currentLine++;
            sState.x = sCurrentP->alignX ? pRect->left + (width - lineWidthAry[sState.currentLine]) / sCurrentP->alignX
                       : pRect->left;
            sState.y += sState.lineHeight;
            if (sState.y + sState.lineHeight > sState.rect.bottom)
                return FSFONT_ERR_RECT;
            continue;

        case '#':
            if (sState.charCheckFP(p) != '#')
            {
                ret = FontOption(&p, 1);
                if (ret < 0) return ret;
                continue;
            }
            sState.charNextFP(&p);
            break;
        }

#if defined(VERSION_JPN) || defined(VERSION_KOR)
        ret = FontDrawChar(code, lineWidthAry);
#else
        ret = FontDrawChar(code, sState.maxChar - charCount < 1.0f);
        charCount += 1.0f;
#endif



        if (ret == FSFONT_ERR_NO_GLYPH)
            saveRet = FSFONT_ERR_NO_GLYPH;

        else if (ret < 0) return ret;
    }


    return saveRet;
}













int FsFontReplaceText(void *dstStr, void *srcStr, ...)
{
    char *args;



    va_start(args, srcStr);
    return ReplaceText(dstStr, srcStr, args);

}































#if defined(VERSION_JPN) || defined(VERSION_KOR)
int FontDrawChar(unsigned short code, float *lineWidthAry)
#else
int FontDrawChar(unsigned short code, unsigned int isLast)
#endif
{
    struct _FS_CCM_GLYPH_ST *pGlyph;
    float pos[4];
    float uv[4];
    float italic;
    int isRuby;
    unsigned int color[4];
    unsigned char *pColorElement;
    int i;
#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    union _COLOR_UN tmp;
#endif
    int wk;















    if (code >= OPT_GLYPH_TOP && code < OPT_GLYPH_TOP + OPT_GLYPH_NUM)
        pGlyph = &OptFontGlyph[code - OPT_GLYPH_TOP];
    else
        pGlyph = FontFindGlyph(code);






















    if (!pGlyph)
        return FSFONT_ERR_NO_GLYPH;


    uv[0] = pGlyph->left;
    uv[1] = pGlyph->top;
    uv[2] = pGlyph->right;
    uv[3] = pGlyph->bottom;


    isRuby = sState.flag.ruby == RUBY_TEXT;
    italic = sCurrentP->scaleX[isRuby] * (sCurrentP->italicParam * sState.flag.isItalic);





    if (sState.x + ((pGlyph->offset + pGlyph->advance) * sCurrentP->scaleX[isRuby] + sState.flag.isBold) >
        sState.rect.right)
    {
        if (sCurrentP->alignX)
            return FSFONT_ERR_RECT;


        sState.x = sState.rect.left;
        sState.y += sState.lineHeight;
        if (sState.y + sState.lineHeight > sState.rect.bottom)
            return FSFONT_ERR_RECT;
    }


    sState.x += pGlyph->offset * sCurrentP->scaleX[isRuby];


    if (sState.flag.ruby == RUBY_TEXT)
    {
        pos[0] = sState.x - 0.5f;
        pos[1] = sState.y - 0.5f;
        pos[2] = sState.x - 0.5f + pGlyph->width * sCurrentP->scaleX[isRuby];
        pos[3] = sState.y - 0.5f + sState.nextHeight[1];
    }
    else
    {
        pos[0] = sState.x - 0.5f;
        pos[1] = sState.y - 0.5f + sState.nextHeight[1];
        pos[2] = sState.x - 0.5f + pGlyph->width * sCurrentP->scaleX[isRuby];
        pos[3] = sState.y - 0.5f + sState.scaledHeight[0] + sState.nextHeight[1];
    }


    sState.x += sCurrentP->spaceX[isRuby] + pGlyph->advance * sCurrentP->scaleX[isRuby] +
                sState.flag.isBold;


#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    tmp.color = 0;
    tmp.a = sState.lastAlpha;
    for (i = 0; i < 4; i++)
    {
        color[i] = sCurrentP->color[i];
        if (isLast)


            color[i] = (color[i] & sState.colorMask) | (tmp.color & ~sState.colorMask);

    }
#endif



    COPY_COLOR(color, sCurrentP->color);

    pColorElement = (unsigned char *)color;
    for (i = 0; i < 3; i++, pColorElement++)
    {
        wk = *pColorElement + *pColorElement * sCurrentP->brightness / 128;
        if (wk > 255) *pColorElement = 255;
        else if (wk < 0) *pColorElement = 0;
        else *pColorElement = wk;
    }




    FontDrawRect(pGlyph->texID, pos, color, uv, italic);





    if (sState.flag.isBold)
    {
        pos[0] += 1.0f;
        pos[2] += 1.0f;

        FontDrawRect(pGlyph->texID, pos, color, uv, italic);
    }



    return FSFONT_OK;
}














unsigned short FontCharNext_UTF16(unsigned char **pp)
{
    unsigned short code = *(unsigned short *)*pp;
    *pp += 2;
    return code;
}

unsigned short FontCharNext_SJIS(unsigned char **pp)
{
    unsigned short code;


    if (sState.tb[**pp] & TB_LEAD)
    {

        code = *(*pp)++ << 8;
        code |= *(*pp)++;
    }

    else
    {
        code = *(*pp)++;
    }
    return code;
}


unsigned short FontCharCheck_UTF16(unsigned char *p)
{
    return *(unsigned short *)p;
}


unsigned short FontCharCheck_SJIS(unsigned char *p)
{
    unsigned short code;

    if (sState.tb[*p] & TB_LEAD)
    {
        code = *p;
        code <<= 8;
        code |= p[1];
    }

    else
    {
        code = *p;
    }
    return code;
}












































































































void FontInitTable(void)
{
    int i;


    memset(sState.tb, TB_NOT_HEX, sizeof(sState.tb));
    for (i = '0'; i <= '9'; i++)
        sState.tb[i] = i - '0';
    for (i = 'a'; i <= 'f'; i++)
        sState.tb[i] = i - 'a' + 10;
    for (i = 'A'; i <= 'F'; i++)
        sState.tb[i] = i - 'A' + 10;


    for (i = 0; i < 256; i++) {
        if (!((0 <= i && i <= 127) || (160 <= i && i <= 223)))
            sState.tb[i] |= TB_LEAD; }
}
