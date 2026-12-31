#include "SandEffect.h"
#include "Draw.h"
#include "Model.h"
#include "Tex.h"
#include "sce/eestruct.h"
#include "sce/stdio.h"

typedef struct {
    struct _mdlmng *lpMdlMng;
    unsigned char *lpSandTexBuf;
    short Counter;
} SANDEFFECT_MNG; /* derived name */

/* The link removed the file's variables: names and types are the debug information's
   (docs/FINISHING.md, F19). */
unsigned char SandClutBuf[64];
unsigned char RandomTableY[256];
unsigned char RandomTableX[256];
SANDEFFECT_MNG SandEffectMng[8];

void InitSandEffect(void) {}

void FreeSandEffect(void) {}

/*
 * Derived. The link removed this function: nothing refers to it. .debug names the file's variables
 * in the order SandEffectMng, RandomTableX, RandomTableY, SandClutBuf, with lpMdlPacketMem before
 * the last, which only uses give, and nothing left here uses any of them. The array of 16
 * characters is a type of the debug information that no variable has. What the function does with
 * them, a texture of sand worn away at random places, is a guess from their names and types.
 */
void UpdateSandEffect(void) /* derived name */
{
    char TexName[16];
    SANDEFFECT_MNG *lpSandMng;
    int x;
    int y;

    lpMdlPacketMem =
        LoadImage(0x2A00, 1, PSMCT32, 0, 0, 8, 2, SandClutBuf, sizeof(SandClutBuf), lpMdlPacketMem);

    for (lpSandMng = SandEffectMng; lpSandMng < &SandEffectMng[8]; lpSandMng++) {
        if (lpSandMng->lpMdlMng) {
            for (y = 0; y < 256; y++) {
                for (x = 0; x < 256; x++) {
                    if (RandomTableX[x] + RandomTableY[y] < lpSandMng->Counter)
                        lpSandMng->lpSandTexBuf[y * 256 + x] = 0;
                }
            }
            lpSandMng->Counter++;

            sprintf(TexName, "%d", lpSandMng - SandEffectMng);
            SetMdlShiftTexPacket(lpSandMng->lpMdlMng, 0, TexName);
        }
    }
}
