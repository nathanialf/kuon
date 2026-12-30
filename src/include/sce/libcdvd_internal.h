/*
 * sce/libcdvd/libcdvd_internal.h  (derived name: the file name is ours)
 *
 * libcdvd's declarations that are not public SDK API: cdvd000.o's command
 * state (the semaphores, the RPC buffers and client records' companions, the
 * callback words), the command pre-checks and the callback and delay helpers
 * the other members call.  Each declaration is the definition's in
 * sce/libcdvd, which includes this header.
 */
#ifndef SCE_LIBCDVD_LIBCDVD_INTERNAL_H
#define SCE_LIBCDVD_LIBCDVD_INTERNAL_H

#include <sifrpc.h>

extern int SCE_CD_debug;
/* volatile: the semaphore handles, which whichever thread gives the first
   command creates and sceCdInit's exit resets, and which the other threads
   and the SIF interrupt read */
extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid; /* volatile: as above */
/* volatile: sceCdSetEEReadMode sets the EE read-mode word from any thread */
extern volatile int _sceCd_ee_read_mode;
/* volatile: the pending-callback id the callback thread polls and clears */
extern volatile int sceCdCbfunc_num;
extern int _sceCd_ncmdrdata[];
extern int _sceCd_ncmdsdata[];
extern int _sceCd_rd_intr_data[];
extern int _sceCd_Read_cur_pos[];
extern sceSifRpcClientData _sceCd_cd_ncmd;
extern int _sceCd_scmdrdata[];
extern int _sceCd_scmdsdata[];
extern sceSifRpcClientData _sceCd_cd_scmd;
int _sceCd_ncmd_prechk(int cmd);
int _sceCd_scmd_prechk(int cmd);
void _sceCd_cd_callback(void *data);
void _sceCd_cd_read_intr(void *pkt);
int sceCdNcmdDiskReady(void);

/* volatile: the SIF interrupt and the callback thread write these two */
extern volatile int _sceCd_c_cb_sem;
extern volatile int sceCdCbfunc_number; /* volatile: as above */
extern int D_00226454;                  /* the callback thread, or 0 */
extern volatile int D_00226460; /* volatile, as the other handles: the semaphore it waits on */
extern volatile int D_00226470; /* volatile, as the other handles: FUN_0011b868's semaphore */
extern int D_00260780;          /* the user's callback, or 0 */
extern int D_00260798;          /* the thread that started the callback thread */
extern struct ThreadParam D_002607a0; /* its status */
extern struct ThreadParam D_002607d0; /* the callback thread's parameters */
void FUN_0011a620(void *arg);
void FUN_0011a878(void);
void FUN_0011a930(void);
void FUN_0011aa50(void);
int FUN_0011aaa8(void);
int FUN_0011b060(int mode);
int FUN_0011b100(int mode);

#endif /* SCE_LIBCDVD_LIBCDVD_INTERNAL_H */
