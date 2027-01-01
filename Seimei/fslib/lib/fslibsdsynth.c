/*
 * fslibsdsynth.c
 *
 * The sound driver's EE side: banks, sequences, reverbs and sound effects of the IOP's synthesiser,
 * driven through the RPC calls of fslibsd.c.
 */
#include "fslibsdsynth.h"
#include "fslibsd.h"
#include "fsspummng.h"
#include "sce/eekernel.h"
#include "sce/sifrpc.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* (type names derived down to the variables) */
typedef struct {
    int core;
    int mode;
    short ldepth;
    short rdepth;
    int delay;
    int feedback;
    short lvol;
    short rvol;
} REVERB_TBL;

typedef struct {
    void *hd_iopp;
    void *hd_m_iopp;
    void *bd_iopp;
    void *bd_spup;
    int hd_size;
    int bd_size;
    short hsyn_port;
    char ch;
    char bank;
    unsigned int stereo;
    int iNum;
} BANK_TBL; /* derived name */

typedef struct {
    char bt_idx;
    char ch;
    char key;
    char use;
} SE_TBL; /* derived name */

typedef struct {
    unsigned int size;
    unsigned char data[4];
} SE_STREAM; /* derived name */

typedef enum {
    _TRANSBANK_EXECUTE_TRANSHD,
    _TRANSBANK_EXECUTE_SYNCTRANSHD,
    _TRANSBANK_EXECUTE_MAKEMONOHD,
    _TRANSBANK_EXECUTE_DIVTRANSBD,
    _TRANSBANK_EXECUTE_DIVTRANSBD_VOICETRANSSTATUS,
    _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSEETOIOP,
    _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSEETOIOPSTAT,
    _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSIOPTOSPU2,
    _TRANSBANK_EXECUTE_VOICETRANSSTATUS,
    _TRANSBANK_EXECUTE_FREEDIVMEMORY,
    _TRANSBANK_EXECUTE_SETHSYN
} TRANSBANK_EXECUTE; /* derived name */

typedef struct {
    FSSD_SYNTH_TRANSBANK Status;
    TRANSBANK_EXECUTE Execute;
    BANK_TBL *pBankMng;
    char *pHdBuff;
    char *pBdBuff;
    unsigned char *ucSpu2AddrPtr;
    unsigned int uiDivSize;
    unsigned char *ucDivPacketIopPtr;
    unsigned int uiRemainSize;
    int iDma;
} TRANSBANK; /* derived name */

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} SIF_DMA_PACKET; /* derived name */

typedef struct {
    void *iopp;
    int size;
    int bt_idx;
    int midi_port;
} SQ_TBL; /* derived name */

typedef struct {
    int pend;
    int work;
    unsigned char voi_stat[48];
    unsigned short voi_env[48];
    int dummy[2];
} VOICE_INFO; /* derived name */

typedef struct {
    short Lvol;
    short Rvol;
    void *pHD;
    short prog_no;
    unsigned short se_idx;
    unsigned short port;
    unsigned short update;
} SE_SURROUND; /* derived name */

typedef struct {
    char *d_buff;
    char *s_buff;
    int remain_size;
    int trans_size;
    int real_size;
    int did;
    int stat;
    int dummy;
} SIF_DMA_INFO; /* derived name */

/* how many sounds and ports the library keeps (derived names) */
#define SE_VOICE_MAX 64
#define PORT_MAX 16

typedef struct {
    BANK_TBL bank_tbl[FSSD_SYNTH_BANK_MAX];
    SQ_TBL sq_tbl[FSSD_SYNTH_SQ_MAX];
    SE_TBL se_tbl[SE_VOICE_MAX];
    REVERB_TBL rev_tbl[FSSD_SYNTH_REVERB_MAX];
    REVERB_TBL cur_reverb;
    void *top_iopp;
    void *iop_se_strp;
    void *iop_pktp;
    SE_STREAM *se_strp;
    unsigned int mvol;
    unsigned short stereo;
    unsigned short running;
} ESM_DATA; /* derived name */

/* the driver module of the synthesiser (derived names) */
#define SD_MODULE_SYNTH 4
#define SD_BLOCK 1

#define SE_SURROUND_MAX 32                           /* derived name */
#define SIF_TRANS_SIZE 16384                         /* derived name */
#define SE_STREAM_SIZE 1024                          /* derived name */
#define SE_NOTE_SIZE 16                              /* derived name */
#define IOP_MEMORY_MAX 0x1FFFFF                      /* derived name */
#define UNCACHED(p) ((unsigned int)(p) | 0x20000000) /* derived name */
#define ALIGN16(n) (((n) + 15) & ~15)                /* derived name */

static void SetSurroundVolume2(int *Vol_l, int *Vol_r, int n_velo, int n_pan, int max_pan);

static unsigned char s_ucSeBuf[SE_STREAM_SIZE] __attribute__((aligned(64)));
static SIF_DMA_PACKET s_sddPacket;
static SIF_DMA_INFO s_sdiData;
static ESM_DATA s_esmData;
static SIF_DMA_PACKET s_sddSeTrans;
static SE_SURROUND s_svpBuf[SE_SURROUND_MAX] __attribute__((aligned(64)));
static int s_iPortSpuMap[PORT_MAX];
VOICE_INFO g_voice __attribute__((aligned(64)));
unsigned char g_ucSeVoiceState[8];

/* a quarter of a sine wave */
static short s_SinTable[128] = {
#include "fslibsdsynth/s_SinTable.inc"
};

static TRANSBANK s_TransBank = {FSSD_SYNTH_TRANSBANK_FINISH};

signed short _Sinf511(int theta)
{
    int idx;
    int step;

















































































































































































































    idx = (theta & 511) >> 2;
    step = 4 - (theta & 511) % 4;
    switch (theta / 512)
    {
    case 0:

        if (idx < 127) {
            return s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4;
        }
        else { return s_SinTable[127]; }


    case 1:

        if (idx > 0) {
            return s_SinTable[127 - idx] + step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4;
        }
        else { return s_SinTable[127]; }


    case 2:

        if (idx < 127)
            return -(s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4);
        else
            return -s_SinTable[127];



    case 3:
        if (idx > 0)
            return -(s_SinTable[127 - idx] + step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4);
        else
            return -s_SinTable[127];
    }


    return 0;

}

signed short _Cosf511(int theta)
{
    int idx;
    int step;







    theta += 512;
    if (theta > 2047) theta -= 2048;


    idx = (theta & 511) >> 2;
    step = 4 - (theta & 511) % 4;
    switch (theta / 512)
    {
    case 0:

        if (idx < 127) {
            return s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4;
        }
        else { return s_SinTable[127]; }


    case 1:

        if (idx > 0) {
            return s_SinTable[127 - idx] + step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4;
        }
        else { return s_SinTable[127]; }


    case 2:

        if (idx < 127)
            return -(s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4);
        else
            return -s_SinTable[127];



    case 3:
        if (idx > 0)
            return -(s_SinTable[127 - idx] + step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4);
        else
            return -s_SinTable[127];
    }


    return 0;

}










int fssdsynthInit(void)
{
    int i;
    BANK_TBL *bmp;
    SQ_TBL *sqp;
    SE_TBL *sep;
    REVERB_TBL *rvp;


    fssdCallRpcVoid(SD_MODULE_SYNTH, SD_BLOCK, 0x100);


    s_esmData.iop_se_strp = (void *)fssdCallRpcVoid(SD_MODULE_SYNTH, SD_BLOCK, 0x11D00);


    s_esmData.mvol = 0x3FFF;
    fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x300, s_esmData.mvol, s_esmData.mvol);

    s_esmData.top_iopp = NULL;
    s_esmData.iop_pktp = (void *)fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0xA00);


    s_esmData.se_strp = (SE_STREAM *)s_ucSeBuf;
    s_esmData.se_strp->size = 0;



    s_esmData.stereo = 1;
    s_esmData.running = 0;



    i = FSSD_SYNTH_BANK_MAX;
    bmp = s_esmData.bank_tbl;
    while (i--)
    {
        bmp->hd_iopp = NULL;
        bmp->hd_m_iopp = NULL;
        bmp->bd_iopp = NULL;
        bmp->bd_spup = NULL;
        bmp->bd_size = 0;
        bmp->ch = 0;
        bmp->hsyn_port = 0;
        bmp->bank = 0;
        bmp->stereo = 1;

        bmp->iNum = FSSD_SYNTH_BANK_MAX - (i + 1);

        bmp++;
    }


    i = FSSD_SYNTH_SQ_MAX;
    sqp = s_esmData.sq_tbl;
    while (i--)
    {
        sqp->iopp = NULL;
        sqp->midi_port = 0; sqp->size = 0;

        sqp++;
    }


    i = SE_VOICE_MAX;
    sep = s_esmData.se_tbl;
    while (i--)
    {
        sep->bt_idx = sep->ch = sep->key = sep->use = -1;



        sep++;
    }


    i = FSSD_SYNTH_REVERB_MAX;
    rvp = s_esmData.rev_tbl;
    while (i--)
    {
        rvp->core = -1;
        rvp->mode = 0;
        rvp->ldepth = 0;
        rvp->rdepth = 0;
        rvp->delay = 0;
        rvp->feedback = 0;
        rvp->lvol = 0;
        rvp->rvol = 0;
        rvp++;
    }


    i = PORT_MAX;
    while (i--)
    {
        s_iPortSpuMap[i] = -1;
    }


    FsSpuMmng_Init();


    s_sdiData.stat = 0;


    FlushCache(0);

    return 0;
}














































int fssdsynthSifTransBuffer(char *iop_buff, char *ee_buff, unsigned int size)
{

    s_sdiData.s_buff = ee_buff;
    s_sdiData.d_buff = iop_buff;
    s_sdiData.remain_size = size;
    s_sdiData.stat = 1;

    if (size > SIF_TRANS_SIZE)
    {
        s_sdiData.real_size = s_sdiData.trans_size = SIF_TRANS_SIZE;
    }
    else
    {
        s_sdiData.real_size = s_sdiData.trans_size = size;

        s_sdiData.trans_size = ALIGN16(s_sdiData.trans_size);




    }


    s_sddPacket.data = (unsigned int)s_sdiData.s_buff;
    s_sddPacket.addr = (unsigned int)s_esmData.iop_pktp;
    s_sddPacket.size = s_sdiData.trans_size;
    s_sddPacket.mode = 0;


    FlushCache(0);


    s_sdiData.did = sceSifSetDma((sceSifDmaData *)&s_sddPacket, 1);
    if (!s_sdiData.did)
    {

        return -1;
    }

    return 0;
}





int fssdsynthSifTransSync(void)
{

    if (s_sdiData.stat == 0)
    {
        return 1;
    }

    if (sceSifDmaStat(s_sdiData.did) >= 0)
    {
        return 0;
    }



    fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0xB00, s_sdiData.d_buff, s_sdiData.real_size);


    s_sdiData.remain_size -= s_sdiData.real_size;

    if (s_sdiData.remain_size <= 0)
    {
        s_sdiData.stat = 0;


        return 1;
    }

    s_sdiData.s_buff += SIF_TRANS_SIZE;
    s_sdiData.d_buff += SIF_TRANS_SIZE;

    if (s_sdiData.remain_size > SIF_TRANS_SIZE)
    {
        s_sdiData.real_size = s_sdiData.trans_size = SIF_TRANS_SIZE;
    }
    else
    {
        s_sdiData.real_size = s_sdiData.trans_size = s_sdiData.remain_size;

        s_sdiData.trans_size = ALIGN16(s_sdiData.trans_size);




    }


    s_sddPacket.data = (unsigned int)s_sdiData.s_buff;
    s_sddPacket.addr = (unsigned int)s_esmData.iop_pktp;
    s_sddPacket.size = s_sdiData.trans_size;
    s_sddPacket.mode = 0;


    FlushCache(0);


    s_sdiData.did = sceSifSetDma((sceSifDmaData *)&s_sddPacket, 1);






    return 0;
}





void fssdsynthSystemStart(void)
{
    if (s_esmData.running != 1)
    {
        fssdCallRpcVoid(SD_MODULE_SYNTH, SD_BLOCK, 0x400);
        s_esmData.running = 1;
    }
}


























































































void fssdsynthSetStereo(void)
{
    SQ_TBL *sqp;
    BANK_TBL *bmp;
    int i;


    if (s_esmData.running)
    {
        fssdCallRpcVoid(SD_MODULE_SYNTH, SD_BLOCK, 0x500);
    }

    for (i = 0; i < PORT_MAX; i++)
        fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x11100, i);

    s_esmData.stereo = 1;
    fssdCallRpcInt(SD_MODULE_SYNTH, SD_BLOCK, 0xC00, 1);



    bmp = s_esmData.bank_tbl;

    for (i = 0; i < FSSD_SYNTH_BANK_MAX; i++)
    {
        bmp->stereo = 1;
        if (bmp->hd_iopp && bmp->bd_spup && bmp->hd_m_iopp)
        {




            fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x10100, bmp->hsyn_port, bmp->bd_spup,
                        bmp->hd_iopp, bmp->bank);




            bmp++; }
    }


    sqp = s_esmData.sq_tbl;
    for (i = 0; i < FSSD_SYNTH_SQ_MAX; i++)
    {
        if (sqp->iopp && sqp->bt_idx != -1)
        {



            bmp = &s_esmData.bank_tbl[sqp->bt_idx];


            fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x20700, sqp->midi_port, bmp->bd_spup,
                        bmp->hd_iopp, bmp->bank, 1);




            sqp++; }
    }


    if (s_esmData.running)
    {
        fssdCallRpcVoid(SD_MODULE_SYNTH, SD_BLOCK, 0x400);
    }
}



































































































































































































































































































































































































































/* the first free entry of the bank table; derived name */
static BANK_TBL *GetFreeBank(void)
{
    BANK_TBL *bmp = s_esmData.bank_tbl;
    int i;

    for (i = 0; i < FSSD_SYNTH_BANK_MAX; i++, bmp++)
    {
        if (!bmp->hd_iopp)
            break;
    }
    if (i >= FSSD_SYNTH_BANK_MAX)
        bmp = NULL;
    return bmp;
}

FSSD_SYNTH_TRANSBANK fssdsynthTransBankStatus(void)
{
    unsigned int pkt_size = 0x100000;
    int temp1;
    int temp3;
    if (s_TransBank.Status != FSSD_SYNTH_TRANSBANK_EXECUTE) {
        return FSSD_SYNTH_TRANSBANK_FINISH;
    }

    switch (s_TransBank.Execute)
    {
    case _TRANSBANK_EXECUTE_TRANSHD:

        fssdsynthSifTransBuffer(s_TransBank.pBankMng->hd_iopp, s_TransBank.pHdBuff,
                                s_TransBank.pBankMng->hd_size);



        s_TransBank.Execute = _TRANSBANK_EXECUTE_SYNCTRANSHD;
        break;


    case _TRANSBANK_EXECUTE_SYNCTRANSHD:
        if (fssdsynthSifTransSync())
        {
            s_TransBank.Execute = _TRANSBANK_EXECUTE_MAKEMONOHD; }
        break;



    case _TRANSBANK_EXECUTE_MAKEMONOHD:
        fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x10700, s_TransBank.pBankMng->hd_m_iopp,
                    s_TransBank.pBankMng->hd_iopp, s_TransBank.pBankMng->hd_size);







        do
        {
            pkt_size /= 2;
            if (pkt_size == 0)
            {
                fssdsynthRemoveBank(s_TransBank.pBankMng->iNum);

                s_TransBank.Status = FSSD_SYNTH_TRANSBANK_ERROR;
                return s_TransBank.Status;
            }
            s_TransBank.ucDivPacketIopPtr = (unsigned char *)sceSifAllocIopHeap(pkt_size);
        } while (!s_TransBank.ucDivPacketIopPtr);
        s_TransBank.uiDivSize = pkt_size;

        s_TransBank.Execute = _TRANSBANK_EXECUTE_DIVTRANSBD;
        break;


    case _TRANSBANK_EXECUTE_DIVTRANSBD:

        if (s_TransBank.uiRemainSize == 0) {
            s_TransBank.Execute = _TRANSBANK_EXECUTE_VOICETRANSSTATUS;
            break;

        }


        if (s_TransBank.uiRemainSize > s_TransBank.uiDivSize)
        {
            s_sddPacket.size = s_TransBank.uiDivSize; }
        else { s_sddPacket.size = s_TransBank.uiRemainSize; }


        s_sddPacket.data = (unsigned int)s_TransBank.pBdBuff;
        s_sddPacket.addr = (unsigned int)s_TransBank.ucDivPacketIopPtr;
        s_sddPacket.mode = 0;

        s_TransBank.Execute = _TRANSBANK_EXECUTE_DIVTRANSBD_VOICETRANSSTATUS;
        break;




    case _TRANSBANK_EXECUTE_DIVTRANSBD_VOICETRANSSTATUS:
        if (fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x800, s_TransBank.pBankMng->ch, 0))
        {








            s_TransBank.Execute = _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSEETOIOP; }
        break;



    case _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSEETOIOP:
        s_TransBank.iDma = sceSifSetDma((sceSifDmaData *)&s_sddPacket, 1);
        if (s_TransBank.iDma == 0)
        {
            sceSifFreeIopHeap((int)s_TransBank.ucDivPacketIopPtr);
            fssdsynthRemoveBank(s_TransBank.pBankMng->iNum);


            s_TransBank.Status = FSSD_SYNTH_TRANSBANK_ERROR;
            break;
        }

        s_TransBank.Execute = _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSEETOIOPSTAT;
        break;



    case _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSEETOIOPSTAT:
        if (sceSifDmaStat(s_TransBank.iDma) < 0)
        {
            s_TransBank.Execute = _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSIOPTOSPU2; }
        break;


    case _TRANSBANK_EXECUTE_DIVTRANSBD_TRANSIOPTOSPU2:
    {
        int res;

        temp1 = (int)s_sddPacket.size >> 6;

        temp3 = s_sddPacket.size;
        if ((int)s_sddPacket.size % 64) {
            temp3 = (temp1 + 1) << 6;
        }



        res =
            fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x900, s_TransBank.pBankMng->ch, 0,
                        s_TransBank.ucDivPacketIopPtr, s_TransBank.ucSpu2AddrPtr, s_sddPacket.size);






        if (res != temp3)
        {
            sceSifFreeIopHeap((int)s_TransBank.ucDivPacketIopPtr);
            fssdsynthRemoveBank(s_TransBank.pBankMng->iNum);


            s_TransBank.Status = FSSD_SYNTH_TRANSBANK_ERROR;
            break;
        }




        s_TransBank.pBdBuff += s_sddPacket.size;
        s_TransBank.ucSpu2AddrPtr += s_sddPacket.size;
        s_TransBank.uiRemainSize -= s_sddPacket.size;

        s_TransBank.Execute = _TRANSBANK_EXECUTE_DIVTRANSBD;
        break;
    }

    case _TRANSBANK_EXECUTE_VOICETRANSSTATUS:

        if (fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x800, s_TransBank.pBankMng->ch, 0))
        {








            s_TransBank.Execute = _TRANSBANK_EXECUTE_FREEDIVMEMORY; }
        break;



    case _TRANSBANK_EXECUTE_FREEDIVMEMORY:
        sceSifFreeIopHeap((int)s_TransBank.ucDivPacketIopPtr);

        s_TransBank.Execute = _TRANSBANK_EXECUTE_SETHSYN;
        break;


    case _TRANSBANK_EXECUTE_SETHSYN:
    {
        int res;









        res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x10100, s_TransBank.pBankMng->hsyn_port, s_TransBank.pBankMng->bd_spup, s_TransBank.pBankMng->stereo ? s_TransBank.pBankMng->hd_iopp : s_TransBank.pBankMng->hd_m_iopp, s_TransBank.pBankMng->bank);
        if (res)
        {

            fssdsynthRemoveBank(s_TransBank.pBankMng->iNum);


            s_TransBank.Status = FSSD_SYNTH_TRANSBANK_ERROR;
            break;
        }



        FlushCache(0);


        s_TransBank.Status = FSSD_SYNTH_TRANSBANK_FINISH;
        break;
    }


    default:
        s_TransBank.Status = FSSD_SYNTH_TRANSBANK_ERROR;
        break;
    }

    return s_TransBank.Status;
}






int fssdsynthAddBankFromEE2(int port, char *hd_buff, unsigned int hd_size, char *bd_buff,
                            unsigned int bd_size, int bank)
{
    BANK_TBL *bmp;



    if (s_TransBank.Status == FSSD_SYNTH_TRANSBANK_EXECUTE)
    {
        while (fssdsynthTransBankStatus() == FSSD_SYNTH_TRANSBANK_EXECUTE)

            ;
    }





    bmp = GetFreeBank();
    if (!bmp)
    {
        return -2;
    }


    if (port == -1)
    {
        port = bmp->iNum; }
    else { if (port < 0 || port > PORT_MAX)
        {
            return -1;
        }
    }

    bmp->hsyn_port = port;
    bmp->bank = bank;





    hd_size = ALIGN16(hd_size);


    bmp->hd_size = hd_size;


    bmp->hd_iopp = (void *)sceSifAllocIopHeap(bmp->hd_size);
    bmp->hd_m_iopp = (void *)sceSifAllocIopHeap(bmp->hd_size);
    if (!bmp->hd_iopp || !bmp->hd_m_iopp ||
        (unsigned int)bmp->hd_iopp + bmp->hd_size > IOP_MEMORY_MAX ||
        (unsigned int)bmp->hd_m_iopp + bmp->hd_size > IOP_MEMORY_MAX)
    {
        goto error;
    }











    bd_size = ALIGN16(bd_size);


    bmp->bd_size = bd_size;


    if (!bmp->bd_spup)
    {
        bmp->bd_spup = (void *)FsSpuMmng_Alloc(s_iPortSpuMap[port], bd_size);
    }
    if (!bmp->bd_spup)
    {
        goto error;
    }







    s_TransBank.Status = FSSD_SYNTH_TRANSBANK_EXECUTE;
    s_TransBank.Execute = _TRANSBANK_EXECUTE_TRANSHD;

    s_TransBank.pBankMng = bmp;
    s_TransBank.ucSpu2AddrPtr = bmp->bd_spup;

    s_TransBank.uiRemainSize = bd_size;

    s_TransBank.pHdBuff = hd_buff;
    s_TransBank.pBdBuff = bd_buff;








    return bmp->iNum;

error:
    fssdsynthRemoveBank(bmp->iNum);
    return -1;
}





















































































































































































































int fssdsynthRemoveBank(int bt_idx)
{
    BANK_TBL *bmp;
    int i;
    SE_TBL *sep;


    if (!(bt_idx >= 0 && bt_idx < FSSD_SYNTH_BANK_MAX))
    {

        return -1;
    }


    i = SE_VOICE_MAX;
    sep = s_esmData.se_tbl;
    while (i--)
    {
        if (sep->bt_idx == bt_idx)
        {
            sep->bt_idx = sep->ch = sep->key = sep->use = -1;



        }
        sep++;
    }

    bmp = &s_esmData.bank_tbl[bt_idx];


    FsSpuMmng_Free(s_iPortSpuMap[bmp->hsyn_port], (int)bmp->bd_spup);
    bmp->bd_spup = NULL;

    if (bmp->bd_iopp)
    {

        if (sceSifFreeIopHeap((int)bmp->bd_iopp))
        {

            return -1;
        }


        bmp->bd_iopp = NULL;

    }

    if (bmp->hd_iopp)
    {

        if (sceSifFreeIopHeap((int)bmp->hd_iopp))
        {

            return -1;
        }


        bmp->hd_iopp = NULL;





    }
    if (bmp->hd_m_iopp)
    {

        if (sceSifFreeIopHeap((int)bmp->hd_m_iopp))
        {

            return -1;
        }


        bmp->hd_m_iopp = NULL;





    }


    FlushCache(0);

    return 0;
}

































































































































































































































































































































int fssdsynthAddSqFromEE(int port, int bt_idx, char *sq_buff, unsigned int sq_size)
{ int i;
    int idx;
    int res;
    SQ_TBL *sqp;
    BANK_TBL *bmp;
    void *hd_iopp; /* derived name */
    sqp = s_esmData.sq_tbl;
    for (i = 0; i < FSSD_SYNTH_SQ_MAX; i++)
    {
        if (!sqp->iopp)
        {
            idx = i;
            break;
        }
        sqp++;
    }
    if (i >= FSSD_SYNTH_SQ_MAX)
    {

        return -2;
    }

    if (port == -1)
    {
        port = idx;
    }
    else { if (!(port >= 0 && port < FSSD_SYNTH_SQ_MAX))
        {

            return -1;
        }
    }

    sqp->midi_port = port;
    sqp->bt_idx = bt_idx;
    bmp = &s_esmData.bank_tbl[sqp->bt_idx];


    sq_size = ALIGN16(sq_size);




    sqp->size = sq_size;


    sqp->iopp = (void *)sceSifAllocIopHeap(sqp->size);

    if (!sqp->iopp || (unsigned int)sqp->iopp + sqp->size > IOP_MEMORY_MAX)
    {


        fssdsynthRemoveSq(idx);
        return -1;
    }



    fssdsynthSifTransBuffer(sqp->iopp, sq_buff, sqp->size);
    while (!fssdsynthSifTransSync())
        ;

    if (bmp->stereo)
        hd_iopp = bmp->hd_iopp;
    else
        hd_iopp = bmp->hd_m_iopp;






    res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x10100, sqp->midi_port, bmp->bd_spup, hd_iopp, bmp->bank);
    if (res)
    {


        fssdsynthRemoveSq(idx);
        return -1;
    }


    res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x20000, sqp->midi_port, sqp->iopp);
    if (res)
    {

        fssdsynthRemoveSq(idx);
        return -1;
    }


    FlushCache(0);

    return idx;
}





int fssdsynthAddSqFromIOP(int port, int bt_idx, char *sq_buff, unsigned int sq_size)
{ int i;
    int idx;
    int res;
    SQ_TBL *sqp;
    BANK_TBL *bmp;
    void *hd_iopp; /* derived name */
    sqp = s_esmData.sq_tbl;
    for (i = 0; i < FSSD_SYNTH_SQ_MAX; i++)
    {
        if (!sqp->iopp)
        {
            idx = i;
            break;
        }
        sqp++;
    }
    if (i >= FSSD_SYNTH_SQ_MAX)
    {

        return -2;
    }

    if (port == -1)
    {
        port = idx;
    }
    else { if (!(port >= 0 && port < FSSD_SYNTH_SQ_MAX))
        {

            return -1;
        }
    }

    sqp->midi_port = port;
    sqp->bt_idx = bt_idx;
    bmp = &s_esmData.bank_tbl[sqp->bt_idx];
    sqp->size = sq_size;
    sqp->iopp = sq_buff;

    if (!sqp->iopp)
    {


        return -1;
    }






    if (bmp->stereo)
        hd_iopp = bmp->hd_iopp;
    else
        hd_iopp = bmp->hd_m_iopp;

    res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x10100, sqp->midi_port, bmp->bd_spup, hd_iopp, bmp->bank);
    if (res)
    {


        return -1;
    }


    res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x20000, sqp->midi_port, sqp->iopp);
    if (res)
    {

        return -1;
    }


    FlushCache(0);

    return idx;
}






int fssdsynthRemoveSq(int st_idx)
{
    SQ_TBL *sqp;

    sqp = &s_esmData.sq_tbl[st_idx];

    if (sqp->iopp)
    {

        if (sceSifFreeIopHeap((int)sqp->iopp))
        {

            return -1;
        }


        sqp->iopp = NULL;

        sqp->size = 0;
    }

    else
    {
        return -1;
    }


    FlushCache(0);

    return 0;
}







int fssdsynthRemoveSqNoRelease(int st_idx)
{ SQ_TBL *sqp;
    sqp = &s_esmData.sq_tbl[st_idx];

    if (sqp->iopp) {
        sqp->iopp = NULL;
        sqp->size = 0;
    }
    else {
        return -1;
    }


    FlushCache(0);

    return 0;
}











int fssdsynthPlaySq(int st_idx, int iBlockNum, int count)
{
    int res;
    SQ_TBL *sqp;

    if (!s_esmData.running)
    {
        return -1;
    }

    if (st_idx < 0 || st_idx > FSSD_SYNTH_SQ_MAX)
    {

        return -1;
    }

    sqp = &s_esmData.sq_tbl[st_idx];

    if (!sqp->iopp)
    {

        return -1;
    }


    res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x20300, sqp->midi_port, iBlockNum, count);



    return res ? -1 : 0;



}

























int fssdsynthStopSq(int st_idx)
{
    int res;
    SQ_TBL *sqp;

    if (st_idx < 0 || st_idx > FSSD_SYNTH_SQ_MAX)
    {

        return -1;
    }

    sqp = &s_esmData.sq_tbl[st_idx];

    if (!sqp->iopp)
    {

        return -1;
    }


    res = fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x20400, sqp->midi_port);



    return res ? -1 : 0;



}













































































int fssdsynthSqVolume(int st_idx, signed short vol)
{
    return fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x10600, s_esmData.sq_tbl[st_idx].midi_port, vol);
}

/* The bits of an SPU2 envelope (derived names, but those of the members). */
typedef struct {
    unsigned int RR : 5;
    unsigned int Z : 1;
    unsigned int SR : 7;
    unsigned int Y : 3;
    unsigned int SL : 4;
    unsigned int DR : 4;
    unsigned int AR : 7;
    unsigned int X : 1;
} SND_ADSR;

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps the
 * record of an SPU2 envelope's bits, which no function left uses. The place is one of 253 free
 * lines; the names and the use of the record are derived.
 */
int fssdsynthGetAttackRate(SND_ADSR *pAdsr) /* derived name */
{
    return pAdsr->AR;
}





































































































































































































































int fssdsynthSeFlush(void)
{
    unsigned int did;
    unsigned int size;
    SE_STREAM *stream;

    if (!s_esmData.running)
    {
        return -1;
    }


    stream = (SE_STREAM *)UNCACHED(s_esmData.se_strp);

    size = stream->size + 4;


    size = ALIGN16(size);





    s_sddSeTrans.data = (unsigned int)s_esmData.se_strp;
    s_sddSeTrans.addr = (unsigned int)s_esmData.iop_se_strp;
    s_sddSeTrans.size = size;
    s_sddSeTrans.mode = 0;

    FlushCache(0);

    did = sceSifSetDma((sceSifDmaData *)&s_sddSeTrans, 1);

    if (!did)
    {
        return -1;
    }


    while (sceSifDmaStat(did) >= 0)
        ;


    stream->size = 0;
    fssdCallRpcVoid(SD_MODULE_SYNTH, SD_BLOCK, 0x10800);

    return 0;

}

int fssdsynthAddReverb(int mode, signed short ldepth, signed short rdepth, signed short delay,
                       signed short feedback, signed short lvol, signed short rvol, int core)
{
    REVERB_TBL *rvp;
    int idx;
    int i;




    rvp = s_esmData.rev_tbl;

    for (i = 0; i < FSSD_SYNTH_REVERB_MAX; i++)
    {
        if (rvp->core == -1)
        {
            idx = i;
            break;
        }
        rvp++;
    }
    if (i >= FSSD_SYNTH_REVERB_MAX)
    {

        return -2;
    }

    rvp->core = core;
    rvp->mode = mode | 0x100;
    rvp->ldepth = ldepth;
    rvp->rdepth = rdepth;
    rvp->delay = delay;
    rvp->feedback = feedback;
    rvp->lvol = lvol;
    rvp->rvol = rvol;



    return idx;
}

int fssdsynthRemoveReverb(int rt_idx)
{
    REVERB_TBL *rvp;





    if (rt_idx < 0 || rt_idx > FSSD_SYNTH_REVERB_MAX)
    {

        return -1;
    }

    rvp = &s_esmData.rev_tbl[rt_idx];

    if (rvp->core == -1)
    {

        return -1;
    }

    rvp->core = -1;



    return 0;
}





void fssdsynthSetReverb(int rt_idx)
{
    if (rt_idx < 0 || rt_idx > FSSD_SYNTH_REVERB_MAX)
    {

        return;
    }


    s_esmData.cur_reverb = s_esmData.rev_tbl[rt_idx];

    FlushCache(0);


    fssdCallRpcStruct(SD_MODULE_SYNTH, SD_BLOCK, sizeof(REVERB_TBL), 4, 0x400700, &s_esmData.cur_reverb);
}



































































































/* a note-on message with its id and pitch (derived name) */
#define SET_SE_NOTE_ON(dp, id, bank, prog, note, velo, pan, pitch)                                 \
    do                                                                                             \
    {                                                                                              \
        *(dp) = 0xFE;                                                                              \
        (dp)++;                                                                                    \
        *(dp) = 1;                                                                                 \
        (dp)++;                                                                                    \
        *(dp) = (id);                                                                              \
        (dp)++;                                                                                    \
        *(dp) = (id) >> 8;                                                                         \
        (dp)++;                                                                                    \
        *(dp) = (id) >> 16;                                                                        \
        (dp)++;                                                                                    \
        *(dp) = (id) >> 24;                                                                        \
        (dp)++;                                                                                    \
        *(dp) = 0xA0 | ((bank) & 0xF);                                                             \
        (dp)++;                                                                                    \
        *(dp) = (prog);                                                                            \
        (dp)++;                                                                                    \
        *(dp) = (note);                                                                            \
        (dp)++;                                                                                    \
        *(dp) = (velo);                                                                            \
        (dp)++;                                                                                    \
        *(dp) = (pan);                                                                             \
        (dp)++;                                                                                    \
        *(dp) = (pitch) & 0x7F;                                                                    \
        (dp)++;                                                                                    \
        *(dp) = ((pitch) >> 7) & 0x7F;                                                             \
        (dp)++;                                                                                    \
    } while (0)

void fssdsynthDefineSeStream(int port, int f_bank)
{
    fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x11600, port, f_bank);
}

/* the header of a stream entry (derived name) */
#define SET_SE_HEADER(dp, port)                                                                    \
    do                                                                                             \
    {                                                                                              \
        *(dp) = 0xFF;                                                                              \
        (dp)++;                                                                                    \
        *(dp) = (port);                                                                            \
        (dp)++;                                                                                    \
        *(dp) = 13;                                                                                \
        (dp)++;                                                                                    \
    } while (0)









static void sub_SeStreamNoteOn(unsigned char *dPtr, unsigned int id, unsigned char bank,
                               unsigned char prog, unsigned char note, unsigned char velo,
                               unsigned char pan, unsigned short usPitch)
{
    SET_SE_NOTE_ON(dPtr, (id + 0x10000000), bank, prog, note, velo, pan, usPitch);
}














int fssdsynthSeStreamOn(int se_idx, int bt_idx, char bank, char prog, char key, char vol, char pan,
                        unsigned short usPitch)
{
    BANK_TBL *bmp;
    SE_TBL *sep;
    SE_STREAM *stream;
    unsigned char *dp;


    if (!s_esmData.running) return -1;





    stream = (SE_STREAM *)UNCACHED(s_esmData.se_strp);


    if (stream->size + SE_NOTE_SIZE >= SE_STREAM_SIZE - 4)
    {

        return -2;
    }


    dp = (unsigned char *)UNCACHED(&stream->data[stream->size]);


    if (0 <= se_idx && se_idx < SE_VOICE_MAX)
    {
        sep = &s_esmData.se_tbl[se_idx & 0x7F];
        sep->bt_idx = bt_idx;
        sep->ch = prog;
        sep->key = key;
        sep->use = bank;
    }

    else
    {
        return -1;
    }


    bmp = &s_esmData.bank_tbl[bt_idx];


    SET_SE_HEADER(dp, bmp->hsyn_port);


    if (!s_esmData.stereo || !bmp->stereo) pan = 63;


    sub_SeStreamNoteOn(dp, se_idx, bank, prog, key, vol, pan, usPitch);


    stream->size += SE_NOTE_SIZE;

    return se_idx;
}











int fssdsynthSeStreamOn_forSurround(int se_idx, int bt_idx, char bank, char prog, char key,
                                    unsigned short usPitch)
{
    return fssdsynthSeStreamOn(se_idx, bt_idx, bank, prog, key, 1, 63, usPitch);
}










int fssdsynthSeStreamOff(int se_idx)
{
    SE_TBL *sep;
    SE_STREAM *stream;
    unsigned char *dp;


    if (!s_esmData.running) return -1;


    if (!(se_idx >= 0 && se_idx < SE_VOICE_MAX))
    {

        return -1;
    }

    stream = (SE_STREAM *)UNCACHED(s_esmData.se_strp);

    if (stream->size + SE_NOTE_SIZE >= SE_STREAM_SIZE - 4)
    {
        return -2;
    }


    sep = &s_esmData.se_tbl[se_idx];


    dp = (unsigned char *)UNCACHED(&stream->data[stream->size]);


    if (sep->use != -1)
    {

        SET_SE_HEADER(dp, s_esmData.bank_tbl[sep->bt_idx].hsyn_port);


        sub_SeStreamNoteOn(dp, se_idx, sep->use, sep->ch, sep->key, 0, 64, 0);


        stream->size += SE_NOTE_SIZE;


        sep->use = -1;
    }

    return 0;
}



































































































































































































































void fssdsynthPackSeStreamSurroundOn(int port, int SurNum, struct SE_STR_SUR_PACK *packP)
{
    struct SE_STR_SUR_PACK *surP;
    int numloop;
    int loop;
    int se_idx;
    int bt_idx;
    SE_TBL *sep;
    static int Vol_l;
    static int Vol_r;


    numloop = SurNum;

    surP = packP;


    while (numloop > 0)
    {
        loop = 0;


        memset(s_svpBuf, 0, sizeof(SE_SURROUND));

        while (loop < SE_SURROUND_MAX && numloop > 0)
        {

            se_idx = surP->id;
            sep = &s_esmData.se_tbl[se_idx & 0x7F];
            bt_idx = sep->bt_idx;
            if (0 <= bt_idx && bt_idx < FSSD_SYNTH_BANK_MAX) {
                if (sep->use != -1)
                {
                    BANK_TBL *bmp = &s_esmData.bank_tbl[bt_idx];

                    if (surP->update)
                    {


                        SetSurroundVolume2(&Vol_l, &Vol_r, surP->vol, -surP->pan, 2047);


                        s_svpBuf[loop].Lvol = Vol_l;
                        s_svpBuf[loop].Rvol = Vol_r;
                    }

                    s_svpBuf[loop].pHD = bmp->hd_iopp;
                    s_svpBuf[loop].prog_no = sep->ch;
                    s_svpBuf[loop].se_idx = se_idx;
                    s_svpBuf[loop].port = s_esmData.bank_tbl[bt_idx].hsyn_port;
                    s_svpBuf[loop].update = surP->update;

                    loop++; }
            }

            surP++;

            numloop--;
        }

        if (loop > 0)
        {

            fssdCallRpcStruct(SD_MODULE_SYNTH, SD_BLOCK, loop * sizeof(SE_SURROUND), 0, 0x411C00, s_svpBuf);
        }
    }
}














int fssdsynthUpdateVoiceInfo(void)
{
    int iResult = fssdCallRpcStruct(SD_MODULE_SYNTH, SD_BLOCK, 0, sizeof(VOICE_INFO), 0x810200, NULL);
    unsigned int *puiResult = fssdGetCalledRpcResult();
    int i;


    for (i = 0; i < sizeof(VOICE_INFO); i++)
    {
        ((unsigned char *)&g_voice)[i] = ((unsigned char *)puiResult)[i];
    }

    return iResult;
}

int fssdsynthPortSoundOff(unsigned int port)
{
    return fssdCallRpcInt(SD_MODULE_SYNTH, SD_BLOCK, 0x10300, port);
}

int fssdsynthSetMVolume(unsigned short vol)
{
    return fssdCallRpcInt(SD_MODULE_SYNTH, SD_BLOCK, 0x300, vol);
}



int fssdsynthGetTransStatus(int ch)
{
    return fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x800, ch, 0);
}

int fssdsynthSetParam(unsigned short reg, unsigned short value)
{
    return fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0xD00, reg, value);
}











int fssdsynthSetCoreAttr(unsigned short entry, unsigned short value)
{
    return fssdCallRpc(SD_MODULE_SYNTH, SD_BLOCK, 0x1000, entry, value);
}




























int fssdsynthUpdateSeState(void)
{
    int iResult = fssdCallRpcStruct(SD_MODULE_SYNTH, SD_BLOCK, 0, sizeof(g_ucSeVoiceState), 0x11F00, NULL);
    unsigned char *pucResult = (unsigned char *)fssdGetCalledRpcResult();
    int i;


    for (i = 0; i < 8; i++)
    {
        g_ucSeVoiceState[i] = pucResult[i];
    }

    return iResult;
}








int fssdsynthGetSeState(int se_idx)
{
    if (!(se_idx >= 0 && se_idx < SE_VOICE_MAX))
    {
        return 0;
    }

    return g_ucSeVoiceState[(unsigned int)se_idx / 8] & (1 << (se_idx % 8));
}






int fssdsynthGetSqAddrOnIopMemory(int sq_idx)
{
    return (int)s_esmData.sq_tbl[sq_idx].iopp;
}






static void SetSurroundVolume2(int *Vol_l, int *Vol_r, int n_velo, int n_pan, int max_pan)
{
    signed short (*SinFunc)(int);
    signed short (*CosFunc)(int);

    if (n_velo > 127) n_velo = 127;
    if (n_velo < 0) n_velo = 0;

    if (n_pan > max_pan) n_pan = max_pan;
    if (n_pan < -max_pan) n_pan = -max_pan;

    SinFunc = _Sinf511;
    CosFunc = _Cosf511;


    if (n_pan >= 0)
    {


        *Vol_l = n_velo * CosFunc(n_pan) / 127;
        *Vol_r = n_velo * SinFunc(n_pan) / 127;
    } else { n_pan = -n_pan;




        *Vol_l = n_velo * CosFunc(n_pan) / 127;
        *Vol_r = -n_velo * SinFunc(n_pan) / 127;
    }
}

/* The link removed this function.  The debug information has two more types signed short (int) than
   the functions left have uses of: the two pointers of the function above, whose name ends in 2.  The
   name and the form of the statements are derived; the rest of its text is not known. */
static void SetSurroundVolume(int *Vol_l, int *Vol_r, int n_velo, int n_pan) /* derived name */
{
    signed short (*SinFunc)(int);
    signed short (*CosFunc)(int);

    SinFunc = _Sinf511;
    CosFunc = _Cosf511;

    if (n_pan >= 0)
    {
        *Vol_l = n_velo * CosFunc(n_pan) / 127;
        *Vol_r = n_velo * SinFunc(n_pan) / 127;
    }
}










int fssdsynthCheckSqEosAll(void)
{
    int aiSqEos[4] = {-1, -1, -1, -1};
    SQ_TBL *sqp = s_esmData.sq_tbl;
    int i;

    for (i = 0; i < FSSD_SYNTH_SQ_MAX; i++, sqp++) {
        if (sqp->iopp && sqp->bt_idx != -1)
            aiSqEos[i] = sqp->midi_port;
    }

    return fssdCallRpcStruct(SD_MODULE_SYNTH, SD_BLOCK, sizeof(aiSqEos), 4, 0x20200, aiSqEos);
}






































void fssdsynthAddSpu2MemoryBlock(int id, int iSpuAddr, int iSize)
{
    FsSpuMmng_AddMemBlock(id, iSpuAddr, iSize);
}

void fssdsynthAssociateSpu2MemBlockIdWithPort(int id, unsigned int port_bits)
{
    int i;








    for (i = 0; i < PORT_MAX; i++)
    {
        if (port_bits & (1 << i))
        {
            s_iPortSpuMap[i] = id;
        }
    }
}
