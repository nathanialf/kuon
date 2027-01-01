/*
 * sce/sifrpc.h
 *
 * The library's declarations, under the public name of the header for them
 * (sifrpc.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBKERNL_SIFRPC_H
#define SCE_LIBKERNL_SIFRPC_H

/* one SIF DMA transfer: the source and the destination as bus addresses, the
   byte count and the DMAC's attribute bits */
typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

/* the function a client hands sceSifCallRpc, run when the reply lands */
typedef void (*sceSifEndFunc)(void *param); /* derived name */

/* a server function: handed the request number, the receive buffer and its
   length, it returns the reply buffer */
typedef void *(*sceSifRpcFunc)(unsigned int fno, void *buff, int size); /* derived name */

/* the request in flight, which the SIF command callback (sifrpc's _request_end) finishes */
typedef struct _sif_rpc_data {
    void *paddr;       /* 0x00, the packet in flight, cleared by the reply */
    unsigned int pid;  /* 0x04, that packet's id */
    int tid;           /* 0x08, the semaphore a blocking request waits on, or -1 */
    unsigned int mode; /* 0x0C */
} sceSifRpcData;

/* an EE client of an IOP RPC server.  buff and serve are the IOP's addresses the bind answer carries. */
typedef struct _sif_client_data {
    struct _sif_rpc_data rpcd;     /* 0x00 */
    unsigned int command;          /* 0x10 */
    void *buff;                    /* 0x14, the server's receive buffer */
    void *gp;                      /* 0x18, the caller's gp, which func runs under */
    sceSifEndFunc func;            /* 0x1C */
    void *para;                    /* 0x20 */
    struct _sif_serve_data *serve; /* 0x24, the server record, zero until the bind is answered */
} sceSifRpcClientData;

/* the request sceSifGetOtherData makes: the IOP copies size bytes from its
   src to the EE's dest */
typedef struct {               /* field names derived */
    struct _sif_rpc_data rpcd; /* 0x00 */
    void *src;                 /* 0x10 */
    void *dest;                /* 0x14 */
    int size;                  /* 0x18 */
} sceSifReceiveData;

/* an EE RPC server, registered on a queue; the fields from client on are the
   request the IOP's call packet fills in */
typedef struct _sif_serve_data {
    unsigned int command;            /* 0x00, the service id */
    sceSifRpcFunc func;              /* 0x04 */
    void *buff;                      /* 0x08 */
    int size;                        /* 0x0C */
    sceSifRpcFunc cfunc;             /* 0x10 */
    void *cbuff;                     /* 0x14 */
    int csize;                       /* 0x18 */
    struct _sif_client_data *client; /* 0x1C, the IOP client's record */
    void *paddr;                     /* 0x20, the IOP client's packet */
    unsigned int fno;                /* 0x24 */
    void *receive;                   /* 0x28, the IOP buffer the reply goes to */
    int rsize;                       /* 0x2C */
    int rmode;                       /* 0x30, nonzero when the client has an end function */
    unsigned int rid;                /* 0x34, the client's packet slot << 16 | flags */
    struct _sif_serve_data *link;    /* 0x38, the next server on the queue */
    struct _sif_serve_data *next;    /* 0x3C, the next pending request */
    struct _sif_queue_data *base;    /* 0x40 */
} sceSifServeData;

/* a queue of servers one thread serves */
typedef struct _sif_queue_data {
    int key;                       /* 0x00, the serving thread */
    int active;                    /* 0x04, set while a request runs */
    struct _sif_serve_data *link;  /* 0x08, the registered servers */
    struct _sif_serve_data *start; /* 0x0C, the pending requests */
    struct _sif_serve_data *end;   /* 0x10 */
    struct _sif_queue_data *next;  /* 0x14 */
} sceSifQueueData;

extern char __ps2_klibinfo__[]; /* klib.s's library stamp; bytes 12..15 are the version */
int sceSifAllocIopHeap(int size);
int sceSifAllocSysMemory(int type, int size, int addr);
int sceSifBindRpc(sceSifRpcClientData *cd, unsigned int sid, int mode);

int sceSifCallRpc(sceSifRpcClientData *cd, unsigned int rpc_number, unsigned int mode,
                  void *sendbuf, int ssize, void *recvbuf, int rsize, void (*end_func)(void *),
                  void *end_param);

int sceSifCheckStatRpc(sceSifRpcClientData *cd);
int sceSifDmaStat(unsigned int h);
void sceSifExecRequest(struct _sif_serve_data *sd);
void sceSifExitCmd(void);
int sceSifFreeIopHeap(int addr);

unsigned int sceSifGetReg(unsigned int reg);

int sceSifInitIopHeap(void);
void sceSifInitRpc(int mode);
int sceSifLoadFileReset(void);
int sceSifLoadModule(const char *name, int arglen, const char *args);
int sceSifLoadStartModuleBuffer(void *addr, int arglen, const char *args, int *result);
int sceSifRebootIop(const char *img);
int sceSifSetDma(sceSifDmaData *sdd, int len);
unsigned int sceSifSetReg(int reg, int val);
int sceSifSyncIop(void);
void sceSifWriteBackDCache(void *addr, int len);
void sceSifExitRpc(void);
void sceSifStopDma(void);
void sceSifSetRpcQueue(sceSifQueueData *qd, int key);
void sceSifRegisterRpc(sceSifServeData *sd, unsigned int sid, sceSifRpcFunc func, void *buff,
                       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd);
sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd);
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd);
void sceSifRpcLoop(sceSifQueueData *qd);
int sceSifResetIop(char *arg, int mode);

#endif /* SCE_LIBKERNL_SIFRPC_H */
