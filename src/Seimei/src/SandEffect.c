#include "SandEffect.h"
#include "Model.h"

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
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists SandEffectMng, RandomTableX, RandomTableY, lpMdlPacketMem and SandClutBuf as
 * used, in this order, and nothing left here uses them. The array of 16 characters is a type it
 * has that no variable has. Each of these has the one use that lists it; the form of the uses and
 * the name are derived, and what the function did is not known.
 */
void UpdateSandEffect(void) /* derived name */
{
    char TexName[16] = {0};

    SandClutBuf[0] = 0;
    lpMdlPacketMem = 0;
    RandomTableY[0] = 0;
    RandomTableX[0] = 0;
    SandEffectMng[0].Counter = 0;
}
