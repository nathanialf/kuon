/*
 * filestub_internal.h  (derived name: the file name is ours)
 *
 * What filestub.o's functions share. The member is one source file; it is in
 * two pieces here while scePowerOffHandler and _sceFs_Poff_Intr, which read
 * and set gp, are not matched, and its statics are global for as long.
 */
#ifndef SCE_LIBKERNL_FILESTUB_INTERNAL_H
#define SCE_LIBKERNL_FILESTUB_INTERNAL_H

#include <sifrpc.h>

/* a descriptor: the IOP's number for the open file and the open mode, 0 when
   the slot is free */
typedef struct { /* field names derived */
    int fd;
    int inuse;
    int pad8[2];
} SceIob; /* derived name */

/* The requests the FS calls send in _send_data.  Each starts with the
   semaphore the caller waits on (negated for a no-wait request), the word the
   reply's result goes to and the reply mode; the rest is the call's
   arguments, with the descriptor's index in the iob table where the call
   names a descriptor. */
typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    int fd;
    void *buf;
    int nbyte;
    int pad6;
    int iob;
} FsReadReq; /* derived name */

/* the write request carries the unaligned head of the caller's buffer, the
   rest goes by DMA from its 16-byte aligned address */
typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    int fd;
    void *buf;
    int nbyte;
    int headLen;
    char head[16];
    int iob;
} FsWriteReq; /* derived name */

typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    void *drv;
} FsAddDrvReq; /* derived name */

typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    void *stat;
    unsigned char name[0x400];
} FsGetstatReq; /* derived name */

typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    unsigned int len;
    void *buf;
    char name[0x400];
} FsReadlinkReq; /* derived name */

typedef union { /* field names derived */
    int w[0x310];
    FsReadReq rd;
    FsWriteReq wr;
    FsAddDrvReq drv;
    FsGetstatReq st;
    FsReadlinkReq rl;
} FsSendData; /* derived name */

/* a reply: the request's semaphore, its command, where its result goes and
   the result's size, the result, then the command's own data */
typedef struct { /* field names derived */
    int sema;
    int cmd;
    int buf;
    int size;
    char result[4];
    char data[1068];
} FsReply; /* derived name */

/* the power-off handler and its argument */
typedef struct { /* field names derived */
    int (*func)(void *);
    void *arg;
    int reserved[14];
} FsPoffData; /* derived name */

/* The four-byte filesystem version stamp the IOP hands back
   in the RPC receive buffer; _fs_version() memcmps it against the two
   built-in stamps. */
typedef struct { /* field names derived */
    char v[4];
} SceFsVersion; /* derived name */

/* volatile: the reply interrupt writes it */
extern volatile int _sceFs_q[32];
extern int ee_retbuf_sel;
extern int _fs_init;
extern int _fs_rcv_bufdbl;
extern int _fs_semid;
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
/* the member's .bss, defined here when the member is whole */
extern FsSendData _send_data;
extern int _rcv_data_rpc[16];
extern FsReply _rcv_data_cmd[2];
extern SceIob _iob[32];
extern sceSifRpcClientData _cd;
extern char _fsversion[4];
extern char _sif_FsRcv_Data[0x40];
extern FsPoffData _sif_FsPoff_Data;

void _sceFsIobSemaMK(void);
void *new_iob(void);
void *get_iob(unsigned int i);
void _sceFsSemInit(void);
int _sceFsWaitS();
void _sceFsSigSema(void);
void _sceFs_Rcv_Intr(void *pkt, void *arg);
void _sceFs_Poff_Intr(void *pkt, void *data);

#endif /* SCE_LIBKERNL_FILESTUB_INTERNAL_H */
