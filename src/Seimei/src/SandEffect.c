#include "SandEffect.h"
#include "Model.h"

typedef struct {
    struct _mdlmng *lpMdlMng;
    unsigned char *lpSandTexBuf;
    short Counter;
} SANDEFFECT_MNG; /* derived name */

/* The link removed the file's variables and the functions that used them: names and types are the debug
   information's (docs/FINISHING.md, F19). */
unsigned char SandClutBuf[64];
unsigned char RandomTableY[256];
unsigned char RandomTableX[256];
SANDEFFECT_MNG SandEffectMng[8];

void InitSandEffect(void) {}

void FreeSandEffect(void) {}
