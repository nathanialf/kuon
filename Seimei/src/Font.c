#include "Font.h"
#include "File.h"
#include "FsFont.h"
#include "FsFontDraw.h"
#include "Game.h"
#include "Main.h"
#include "Memory.h"
#include "Tex.h"
#include "Vram.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "sce/string.h"
#include "stdarg.h"

static unsigned char *lpFontTm2[1][2];
static unsigned char *lpFontCcm[1];
static struct _FS_FONT_ST FsFont[1];
static unsigned int FontTexPacket[1][256] __attribute__((aligned(16)));
static void *lpFontDmaBuf[1][2];
static unsigned int FontDmaBufSize[1];
static unsigned int FontDmaID[1];
static unsigned int FontDrawFlag[1];
static float AutoPosX;
static float AutoPosY;
static int CurrentFont = 0;
static unsigned int FontColor = 0x7f7f7f7f;
static unsigned int FontColorLast = 0x7f7f7f7f;
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static int bUseFontColor = 0;

static unsigned int *MakeFontTexPacket(unsigned int *lpCurDMA);




















































void FontInit(int Type)
{
    TM2_PICTURE *lpTm2;
    unsigned int *lpTexPacket;
    int i;
    char fontstr[128];
    char ccmstr[128];
    char tm2str[128];


    CurrentFont = 0;
    lpTexPacket = FontTexPacket[CurrentFont];



#ifdef VERSION_PAL
    strcpy(ccmstr, "font/Europe/Font.ccm");
    strcpy(tm2str, "font/Europe/Font%.2d.tm2");
#elif defined(VERSION_JPN)
    strcpy(ccmstr, "font/Font.ccm");
    strcpy(tm2str, "font/Font%.2d.tm2");
#elif defined(VERSION_KOR)
    strcpy(ccmstr, "font/Hangle/Font.ccm");
    strcpy(tm2str, "font/Hangle/Font%.2d.tm2");
#else
    strcpy(ccmstr, "font/English/Font.ccm");
    strcpy(tm2str, "font/English/Font%.2d.tm2");
#endif







    FileRead(ccmstr, -1, &lpFontCcm[CurrentFont], 1, -1, FILETYPE_FONT_CCM, 0);

    for (i = 0; i < 2; i++) {
        memset(fontstr, 0, sizeof(fontstr));
        sprintf(fontstr, tm2str, i);
        FileRead(fontstr, -1, &lpFontTm2[CurrentFont][i], 1, -1, FILETYPE_FONT_TM2, 0);


        lpTm2 = (TM2_PICTURE *)lpFontTm2[CurrentFont][i];





        if (i == 0) lpTm2->tex0.PSM = 44;
        else lpTm2->tex0.PSM = 36;

        lpTm2->tex0.CLD = 1;
        SetTm2Data(NULL, lpTm2, fontstr);
        lpTm2->tex0.TBP0 = 0;





        if (i == 0) lpTm2->tex0.CBP = 16380;
        else lpTm2->tex0.CBP = 16381;





    }


    ResetVramAddr();


    MakeFontTexPacket(lpTexPacket);












    TransFontTex();



    FsFontInit(&FsFont[CurrentFont]);


    FsFont_SetMode(FSFONT_MODE_TRANS, 0);
    FsFont_SetMode(FSFONT_MODE_DMAOVERDRAW, 1);
    FsFont_SetMode(FSFONT_MODE_CONTEXT, 0);
    FsFont_SetMode(FSFONT_MODE_FFMD, 0);


    FontDmaBufSize[CurrentFont] = FsFont_GetDmaBufferSize(2048, 0);
    FontDmaID[CurrentFont] = 0;

    lpFontDmaBuf[CurrentFont][0] = MemAlloc(FontDmaBufSize[CurrentFont]);
    lpFontDmaBuf[CurrentFont][1] = MemAlloc(FontDmaBufSize[CurrentFont]);


    FsFontSetCCMBuf(lpFontCcm[CurrentFont]);


    for (i = 0; i < 2; i++) {
        FsFontSetTexBuf(i, lpFontTm2[CurrentFont][i]);
    }


    FontDrawFlag[CurrentFont] = 1;


    FsFontInitBugPath();
}






static unsigned int *MakeFontTexPacket(unsigned int *lpCurDMA)
{
    TEX_MNG *lpTexMng;
    int i;
    char fontstr[128];
    char tm2str[128];


    if (CurrentFont == 0) {
#ifdef VERSION_PAL
        strcpy(tm2str, "font/Europe/Font%.2d.tm2");
#elif defined(VERSION_JPN)
        strcpy(tm2str, "font/Font%.2d.tm2");
#elif defined(VERSION_KOR)
        strcpy(tm2str, "font/Hangle/Font%.2d.tm2");
#else
        strcpy(tm2str, "font/English/Font%.2d.tm2");
#endif
    }
    else {
        strcpy(tm2str, "font/DbFont%.2d.tm2");
    }

    for (i = 0; i < 2; i++) {
        memset(fontstr, 0, sizeof(fontstr));
        sprintf(fontstr, tm2str, i);
        lpTexMng = GetTexMngByName(NULL, fontstr);
        lpCurDMA = MakeTexPacket(lpCurDMA, lpTexMng);
    }


    *lpCurDMA++ = 0x60000000;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    return lpCurDMA;
}





































void FontDrawBegin(int bPacket)
{
    CurrentFont = 0;

    if (FontDrawFlag[CurrentFont] == 1)
    {

        FsFontSetCurrent(&FsFont[CurrentFont]);


        FontDmaID[CurrentFont] ^= 1;
        FsFont_SetDmaBuffer(lpFontDmaBuf[CurrentFont][FontDmaID[CurrentFont]],
                            FontDmaBufSize[CurrentFont]);

        FsFontBegin();



        FsFontSetScale(2.0f / 3.0f, 2.0f / 3.0f);

        AutoPosX = 70.0f; AutoPosY = 16.0f;
        FsFontSetBrightness(GameSt.Brightness);
        FontDrawFlag[CurrentFont] = 0; }
}






void FontDrawEnd(void)
{
    unsigned int *lpCurDMA;
    static unsigned int DMABuf[212] __attribute__((aligned(16)));

    if (FontDrawFlag[CurrentFont] == 0)
    {
        FsFontEnd();
        FlushCache(0);
        FontDrawFlag[CurrentFont] = 1;

        lpCurDMA = DMABuf;


        if (FsFontGetSendTexFlag()) {
            lpCurDMA = MakeTexPacket(lpCurDMA, GetTexMngByName(GetGameTexList(), "iconfont.tm2"));
            FsFontReSetSendTexFlag();
        }






        *lpCurDMA++ = 0x50000000;
        *lpCurDMA++ = (unsigned int)lpFontDmaBuf[CurrentFont][FontDmaID[CurrentFont]];
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;


        *lpCurDMA++ = 0x70000000;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;

        FlushCache(0);
        while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
            ;


        *D1_QWC = 0;
        *D1_MADR = 0;
        *D1_TADR = (int)DMABuf;
        *D1_CHCR = 325;
        while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
            ;
    } }

















void SetFontColor(FONT_COLOR col)
{

    FontColorLast = FontColor;

    FontColor = col.a << 24;
    FontColor += col.b << 16;
    FontColor += col.g << 8;
    FontColor += col.r;

    FsFontSetColor(FontColor);
    FsFontSetBaseColor(FontColor);
}






void SetFontColorRGBA(unsigned int rgba)
{
    FONT_COLOR col = {rgba >> 24, rgba >> 16, rgba >> 8, rgba};
    SetFontColor(col);
}






void SetLastFontColor(void)
{
    FontColor = FontColorLast;
    FsFontSetColor(FontColor);
    FsFontSetBaseColor(FontColor);
}



















void GetFontColor(FONT_COLOR *col)
{
    col->a = FontColor >> 24;
    col->r = FontColor >> 16;
    col->g = FontColor >> 8;
    col->b = FontColor;
}

/*
 * The link removed this function. The debug information's order of the file's variables has a use of
 * AutoPosX and AutoPosY here, and it has an array char[768] without an owner, the type of
 * FontPrintXY's buffer. Name and the form of the statement are derived; the rest of its text is not
 * known.
 */
void FontPrint(void) /* derived name */
{
    char tmp[768];

    FsFontDrawText(AutoPosX, AutoPosY, (unsigned short *)tmp);
}
























void FontPrintXY(float x, float y, char *lpFormat, ...)
{
    va_list vlist;
#if defined(VERSION_JPN) || defined(VERSION_KOR)
    char tmp[512];
#else
    char tmp[768];
#endif

    if (FontDrawFlag[CurrentFont] == 0)
    {
        va_start(vlist, lpFormat);
        if (lpFormat != NULL)
        {
#ifdef VERSION_JPN
            vsnprintf(tmp, 512, lpFormat, vlist);
            tmp[511] = 0;
#elif defined(VERSION_KOR)
            FsFontReplaceText(tmp, lpFormat, vlist);
            tmp[511] = 0;



            tmp[510] = 0;
#else
            FsFontReplaceText(tmp, lpFormat, vlist);
            tmp[767] = 0;



            tmp[766] = 0;
#endif
        }
        else tmp[0] = 0;


        FsFontDrawText(70.0f + x, y, (unsigned short *)tmp);
    }
}






void FontPrintInRect(float left, float top, float right, float bottom, char *lpFormat, ...)
{
    va_list vlist;
#ifdef VERSION_KOR
    char tmp[512];
#else
    char tmp[768];
#endif
    struct _FS_FONT_RECT_ST rect = {left, top, right, bottom};

    if (FontDrawFlag[CurrentFont] == 0)
    {
        va_start(vlist, lpFormat);
        if (lpFormat != NULL)
        {
            FsFontReplaceText(tmp, lpFormat, vlist);
#ifdef VERSION_KOR
            tmp[511] = 0;
#else
            tmp[767] = 0;
#endif



#ifdef VERSION_KOR
            tmp[510] = 0;
#else
            tmp[766] = 0;
#endif
        }
        else tmp[0] = 0;


        FsFontDrawTextInRect(&rect, (unsigned short *)tmp);

    } }

/* The link removed this function.  The debug information has a second array char[768] without an owner,
   and 32 lines are free here.  Name and the form of the statement are derived; the rest of its text is
   not known. */
void FontGetSize(void) /* derived name */
{
    char tmp[768];

    memset(tmp, 0, sizeof(tmp));
}





















void TransFontTex(void)
{
    static unsigned int DMABuf[8] __attribute__((aligned(16)));
    unsigned int *lpCurDMA = DMABuf;

    *lpCurDMA++ = 0x50000000; *lpCurDMA++ = (unsigned int)FontTexPacket[CurrentFont]; *lpCurDMA++ = 0; *lpCurDMA++ = 0;


    *lpCurDMA++ = 0x70000000;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    FlushCache(0);
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
        ;


    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (int)DMABuf;
    *D1_CHCR = 325;
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100))
        ;
}
