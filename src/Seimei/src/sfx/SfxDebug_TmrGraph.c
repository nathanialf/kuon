#include "SfxDebug_TmrGraph.h"
#include "../Main.h"

#define TMR_NUM 10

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
