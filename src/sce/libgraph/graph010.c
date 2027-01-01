/* libgraph.a member graph010.o */
#include <eestruct.h>
#include <libgraph.h>

int sceGsSwapDBuff(void *db, int id)
{
    int ret;

    sceGsPutDispEnv(&((sceGsDBuff *)db)->disp[id & 1]);
    if (id & 1) {
        ret = sceGsPutDrawEnv(&((sceGsDBuff *)db)->giftag1);
    } else {
        ret = sceGsPutDrawEnv(&((sceGsDBuff *)db)->giftag0);
    }
    return ret;
}
