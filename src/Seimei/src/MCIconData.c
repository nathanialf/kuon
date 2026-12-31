#include "MCIconData.h"

/* The memory card icon file. */
static unsigned int KuonIconData[26390] = {
#include "MCIconData/KuonIconData.inc"
};

unsigned char *GetIconDataPtr(void)
{
    return (unsigned char *)KuonIconData;
}

unsigned int GetIconDataSize(void)
{
    return sizeof(KuonIconData);
}
