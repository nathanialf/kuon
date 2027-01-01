#include "SfxDebug_TmrGraph.h"
#include "../Main.h"

#define TMR_NUM 10 /* derived name */

/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static unsigned int s_aCPUCountColor[TMR_NUM] = {0};

static unsigned int s_aCPUCount[TMR_NUM];
static unsigned int s_aCPUCountSum[TMR_NUM];












































int SfxDebug_TmrGraph_Start(unsigned short id_)
{
    s_aCPUCount[id_] = GetTime();

    return 1;
}






int SfxDebug_TmrGraph_End(unsigned short id_)
{
    s_aCPUCountSum[id_] += GetTime() - s_aCPUCount[id_];

    return 1;
}

void SfxDebug_TmrGraph_Clear(void)
{
    unsigned int i;




























    for (i = 0; i < TMR_NUM; i++) {

        s_aCPUCountSum[i] = 0;
        s_aCPUCount[i] = 0;
    }
}

/* The link removed this function.  The debug information's order of the file's variables has a use of
   s_aCPUCountSum behind SfxDebug_TmrGraph_Clear.  Name and the form of the statement are derived; the
   rest of its text is not known. */
unsigned int SfxDebug_TmrGraph_GetSum(unsigned short id_) /* derived name */
{
    return s_aCPUCountSum[id_];
}
