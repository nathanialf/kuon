/* libsdr.a: the member of the callback thread.  Its name is derived.  The link
   kept its data, which sceSdRemote writes, and removed its functions: no call
   reaches them and nothing of them is in the image. */
#include <libsdr.h>

/* the handlers sceSdRemote is given with commands 0x8160 and 0x8170 */
int _sce_sdr_transIntr0Hdr = 0;
int _sce_sdr_transIntr1Hdr = 0;
int _sce_sdr_spu2IntrHdr = 0;
int _sce_sdr_transIntr0Arg = 0;
int _sce_sdr_transIntr1Arg = 0;
int _sce_sdr_spu2IntrArg = 0;
unsigned int _sce_sdr_transIntr0Gp = 0;
unsigned int _sce_sdr_transIntr1Gp = 0;
unsigned int _sce_sdr_spu2IntrGp = 0;

/* the callback thread; -1 before there is one */
static int _sce_sdr_cb_thid = -1;
