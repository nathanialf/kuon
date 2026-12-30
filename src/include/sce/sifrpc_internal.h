/*
 * sifrpc_internal.h  (derived name: the file name is ours)
 *
 * What sifrpc.o's functions share. The member is one source file; it is in
 * pieces here while _request_end and sceSifCallRpc, which read and set gp,
 * are not matched, and its statics are global for as long.
 */
#ifndef SCE_LIBKERNL_SIFRPC_INTERNAL_H
#define SCE_LIBKERNL_SIFRPC_INTERNAL_H

#include <sifcmd.h>
#include <sifrpc.h>

/* The words every RPC packet carries after the command header. */
typedef struct {         /* field names derived */
    SifCmdHeader header; /* 0x00 */
    int recId;           /* 0x10, the slot index << 16 | 5; bit 0 marks the slot taken */
    void *pktAddr;       /* 0x14, the packet's own address on the sending side */
    int rpcId;           /* 0x18 */
} SifRpcPktHeader;       /* derived name */

/* a 64-byte packet slot: the header, then the command's own words (the
   records below) */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    char body[36];
} SifRpcPkt; /* derived name */

/* the bind request */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    void *client;     /* 0x1C */
    unsigned int sid; /* 0x20 */
} SifRpcBindPkt;      /* derived name */

/* the request for data from the other side */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    void *receive;    /* 0x1C, the requester's receive record */
    void *src;        /* 0x20 */
    void *dest;       /* 0x24 */
    int size;         /* 0x28 */
} SifRpcOtherDataPkt; /* derived name */

/* the answer that finishes a request: cid is the request's command, and a
   bind answer carries the server's record and buffers */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    void *client;        /* 0x1C */
    unsigned int cid;    /* 0x20 */
    unsigned int server; /* 0x24 */
    unsigned int buff;   /* 0x28 */
    unsigned int cbuff;  /* 0x2C */
} SifRpcRendPkt;         /* derived name */

/* sifrpc.o's RPC state record.  Field names follow the public SDK naming of
   this record; the packet table is a void *, the two byte tables unsigned
   char *. */
typedef struct { /* field names derived */
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    unsigned char *rdata_table;
    int rdata_table_len;
    unsigned char *client_table;
    int client_table_len;
    int rdata_table_idx;
    sceSifQueueData *active_queue;
} SifRpcData; /* derived name */

extern SifRpcData _data_table;

void *_sceRpcGetPacket(SifRpcData *rd);
void _sceRpcFreePacket(void *pkt);
void *_sceRpcGetFPacket(SifRpcData *rd);
void *_sceRpcGetFPacket2(SifRpcData *rd, int rid);
void _request_end(void *pkt, void *data);
void _request_rdata(void *pkt, void *data);
void _request_bind(void *pkt, void *data);
void _request_call(void *pkt, void *data);

#endif /* SCE_LIBKERNL_SIFRPC_INTERNAL_H */
