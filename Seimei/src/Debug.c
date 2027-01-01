#include "Debug.h"
#include "File.h"
#include "Memory.h"
#include "sce/string.h"

typedef struct {
    char timeStr[32];
    unsigned char ViewerMasterMove;
    unsigned char NoneAnim;
    unsigned char unused[2];
    unsigned short TexID;
    unsigned short CapFontTimer;
    int BMPNum;
    unsigned int MaxMdlPacket;
    unsigned int UseMdlPacket;
    unsigned int unused2[3];
} DEBUG_SYSTEM; /* derived name */

/* The texture scroll and the whole file before version 0x400. */
typedef struct {
    unsigned char Type[2];
    unsigned char unused[2];
    float Speed[2];
    float Amplitude[2];
} OLD_TEX_SCROLL; /* derived name */

typedef struct {
    unsigned int FileVersion;
    unsigned int FileSize;
    DIZZY_EFFECT DizzyEffect;
    OLD_TEX_SCROLL TexScroll[32];
    sceVu0FVECTOR AmbientColor[32];
} OLD_DEBUG_PARAM; /* derived name */

static DEBUG_SYSTEM DebugSystem;
/* The link removed lpDebugSystem: its name, its type and that it had an initialiser are .debug's; the value
   is inferred, DebugSystem being the only record of that type (docs/FINISHING.md, F19). */
DEBUG_SYSTEM *lpDebugSystem = &DebugSystem;
DEBUG_PARAM *lpDebugParam;





























































































































































void ResetDebug(void)
{
    DebugSystem.TexID = 3;
}






void LoadDebugParam(void)
{
    int FileSize;
    void *lpReadFile;

    lpDebugParam = MemAlloc(sizeof(DEBUG_PARAM));

    FileSize = FileRead("debug/DbgPrm.dpr", -1, (unsigned char **)&lpReadFile, 1, -1,
                        FILETYPE_DEBUG_PARAM, 0);

    if (FileSize > 0) {
        if (FileSize > sizeof(DEBUG_PARAM)) {

            FileSize = sizeof(DEBUG_PARAM);
        }

        if (((DEBUG_PARAM *)lpReadFile)->FileVersion >= 0x400) {
            memcpy(lpDebugParam, lpReadFile, FileSize);
        } else {
            OLD_DEBUG_PARAM *lpOldParam = lpReadFile;


            lpDebugParam->FileVersion = lpOldParam->FileVersion;
            lpDebugParam->FileSize = lpOldParam->FileSize;

            if (lpDebugParam->FileVersion >= 0x100) {
                memcpy(&lpDebugParam->DizzyEffect, &lpOldParam->DizzyEffect, sizeof(DIZZY_EFFECT));
            }

            if (lpDebugParam->FileVersion >= 0x200) {
                OLD_TEX_SCROLL *lpOldScroll = lpOldParam->TexScroll;
                TEX_SCROLL *lpNewScroll = lpDebugParam->TexScroll;
                int i, j;
                for (i = 0; i < 32; i++, lpOldScroll++, lpNewScroll++) {
                    for (j = 0; j < 2; j++) {
                        lpNewScroll->Type[j] = lpOldScroll->Type[j];
                        lpNewScroll->Speed[j] = lpOldScroll->Speed[j];
                        lpNewScroll->Amplitude[j] = lpOldScroll->Amplitude[j];
                    }
                }
            }

            if (lpDebugParam->FileVersion >= 0x300) {
                memcpy(lpDebugParam->AmbientColor, lpOldParam->AmbientColor, sizeof(lpDebugParam->AmbientColor));
            }
        }
        MemFree(lpReadFile);
    } else {

        lpDebugParam->FileVersion = 0;
    }

    /* What the file is too old to hold. */
    if (lpDebugParam->FileVersion < 0x100) {

        lpDebugParam->DizzyEffect.Num = 30;
        lpDebugParam->DizzyEffect.Length = 30;
        lpDebugParam->DizzyEffect.Speed = 1.0f;
        lpDebugParam->DizzyEffect.RangeDiff = 2.0f;
        lpDebugParam->DizzyEffect.RangeMin = 150.0f;
        lpDebugParam->DizzyEffect.RangeMax = 300.0f;
        lpDebugParam->DizzyEffect.SizeDiff = 2.0f;
        lpDebugParam->DizzyEffect.SizeMin = 5.0f;
        lpDebugParam->DizzyEffect.SizeMax = 50.0f;
        lpDebugParam->DizzyEffect.ColorRMax = 128;
        lpDebugParam->DizzyEffect.ColorRMin = 64;
        lpDebugParam->DizzyEffect.ColorGMax = 32;
        lpDebugParam->DizzyEffect.ColorGMin = 16;
        lpDebugParam->DizzyEffect.ColorBMax = 96;
        lpDebugParam->DizzyEffect.ColorBMin = 48;
        lpDebugParam->DizzyEffect.ColorAMax = 10;
        lpDebugParam->DizzyEffect.ColorAMin = 5;

        lpDebugParam->DizzyEffect.unused[0] = 0;
        lpDebugParam->DizzyEffect.unused[1] = 0;
    }

    if (lpDebugParam->FileVersion < 0x200) {
        TEX_SCROLL *lpTexScroll;
        for (lpTexScroll = lpDebugParam->TexScroll; lpTexScroll < &lpDebugParam->TexScroll[32]; lpTexScroll++) {
            lpTexScroll->Type[0] = 0;
            lpTexScroll->Type[1] = 0;
            lpTexScroll->Speed[0] = 0.0f;
            lpTexScroll->Speed[1] = 0.0f;
            lpTexScroll->Amplitude[0] = 1.0f;
            lpTexScroll->Amplitude[1] = 1.0f;


        }
    }

    if (lpDebugParam->FileVersion < 0x300) {
        sceVu0FVECTOR *lpAmbient;
        for (lpAmbient = lpDebugParam->AmbientColor; lpAmbient < &lpDebugParam->AmbientColor[32]; lpAmbient++) {
            (*lpAmbient)[0] = 0.5f;
            (*lpAmbient)[1] = 0.5f;
            (*lpAmbient)[2] = 0.5f;
            (*lpAmbient)[3] = 1.0f;
        }
    }

    if (lpDebugParam->FileVersion < 0x400) {
        TEX_SCROLL *lpTexScroll;
        for (lpTexScroll = lpDebugParam->TexScroll; lpTexScroll < &lpDebugParam->TexScroll[32]; lpTexScroll++) {
            lpTexScroll->Wave[0] = 0;
            lpTexScroll->Wave[1] = 0;
            lpTexScroll->SinSpeed[0] = 0.01f;
            lpTexScroll->SinSpeed[1] = 0.01f;
            lpTexScroll->SinAmplitude[0] = 0.1f;
            lpTexScroll->SinAmplitude[1] = 0.1f;
            lpTexScroll->SinWavelength[0] = 1.0f;
            lpTexScroll->SinWavelength[1] = 1.0f;
        }
    }

    if (lpDebugParam->FileVersion < 0x500) {
        GLARE_INFO *lpGlareInfo;
        for (lpGlareInfo = lpDebugParam->GlareInfo; lpGlareInfo < &lpDebugParam->GlareInfo[32]; lpGlareInfo++) {
            lpGlareInfo->Threshold[0] = 128;
            lpGlareInfo->Threshold[1] = 128;
            lpGlareInfo->Threshold[2] = 128;
            lpGlareInfo->Rate = 64;
        }
    }
}
