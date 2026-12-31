/*
 * fslibsdsynth.h: declarations of fslibsdsynth.c. The image does not name the header; its name is
 * derived from the source file's.
 */
#ifndef FSLIBSDSYNTH_H
#define FSLIBSDSYNTH_H

typedef enum {
    FSSD_SYNTH_TRANSBANK_EXECUTE,
    FSSD_SYNTH_TRANSBANK_FINISH,
    FSSD_SYNTH_TRANSBANK_ERROR
} FSSD_SYNTH_TRANSBANK; /* derived name */

struct SE_STR_SUR_PACK {
    int vol;
    int pan;
    int id;
    int update;
};

#define FSSD_SYNTH_BANK_MAX 16                                          /* derived name */
#define FSSD_SYNTH_SQ_MAX 4                                             /* derived name */
#define FSSD_SYNTH_IS_SQ(sid) (0 <= (sid) && (sid) < FSSD_SYNTH_SQ_MAX) /* derived name */
#define FSSD_SYNTH_REVERB_MAX 4                                         /* derived name */

signed short _Sinf511(int theta);
signed short _Cosf511(int theta);
int fssdsynthInit(void);
int fssdsynthSifTransBuffer(char *iop_buff, char *ee_buff, unsigned int size);
int fssdsynthSifTransSync(void);
void fssdsynthSystemStart(void);
void fssdsynthSetStereo(void);
FSSD_SYNTH_TRANSBANK fssdsynthTransBankStatus(void);
int fssdsynthAddBankFromEE2(int port, char *hd_buff, unsigned int hd_size, char *bd_buff,
                            unsigned int bd_size, int bank);
int fssdsynthRemoveBank(int bt_idx);
int fssdsynthAddSqFromEE(int port, int bt_idx, char *sq_buff, unsigned int sq_size);
int fssdsynthAddSqFromIOP(int port, int bt_idx, char *sq_buff, unsigned int sq_size);
int fssdsynthRemoveSq(int st_idx);
int fssdsynthRemoveSqNoRelease(int st_idx);
int fssdsynthPlaySq(int st_idx, int iBlockNum, int count);
int fssdsynthStopSq(int st_idx);
int fssdsynthSqVolume(int st_idx, signed short vol);
int fssdsynthSeFlush(void);
int fssdsynthAddReverb(int mode, signed short ldepth, signed short rdepth, signed short delay,
                       signed short feedback, signed short lvol, signed short rvol, int core);
int fssdsynthRemoveReverb(int rt_idx);
void fssdsynthSetReverb(int rt_idx);
void fssdsynthDefineSeStream(int port, int f_bank);
int fssdsynthSeStreamOn(int se_idx, int bt_idx, char bank, char prog, char key, char vol, char pan,
                        unsigned short usPitch);
int fssdsynthSeStreamOn_forSurround(int se_idx, int bt_idx, char bank, char prog, char key,
                                    unsigned short usPitch);
int fssdsynthSeStreamOff(int se_idx);
void fssdsynthPackSeStreamSurroundOn(int port, int SurNum, struct SE_STR_SUR_PACK *packP);
int fssdsynthUpdateVoiceInfo(void);
int fssdsynthPortSoundOff(unsigned int port);
int fssdsynthSetMVolume(unsigned short vol);
int fssdsynthGetTransStatus(int ch);
int fssdsynthSetParam(unsigned short reg, unsigned short value);
int fssdsynthSetCoreAttr(unsigned short entry, unsigned short value);
int fssdsynthUpdateSeState(void);
int fssdsynthGetSeState(int se_idx);
int fssdsynthGetSqAddrOnIopMemory(int sq_idx);
int fssdsynthCheckSqEosAll(void);
void fssdsynthAddSpu2MemoryBlock(int id, int iSpuAddr, int iSize);
void fssdsynthAssociateSpu2MemBlockIdWithPort(int id, unsigned int port_bits);

#endif /* FSLIBSDSYNTH_H */
