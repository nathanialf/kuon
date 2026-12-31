/*
 * sifcmd_internal.h  (derived name: the file name is ours)
 *
 * What sifcmd.o's functions share. The member is one source file; it is in
 * two pieces here while sceSifAddCmdHandler and _sceSifCmdIntrHdlr, which
 * read and set gp, are not matched, and its statics are global for as long.
 */
#ifndef SCE_LIBKERNL_SIFCMD_INTERNAL_H
#define SCE_LIBKERNL_SIFCMD_INTERNAL_H

#include <sifcmd.h>

/* one entry of a command handler table: the function, the data pointer it is
   handed and the gp it runs under */
typedef struct { /* field names derived */
    void (*fn)();
    void *data;
    unsigned int gp; /* the gp it was added under */
} SifCmdEntry;       /* derived name */

/* The SIF command data record (systbl/nsys
   and usrtbl/nusr are what sceSifSetSysCmdBuffer and sceSifSetCmdBuffer swap). */
typedef struct {   /* field names derived */
    void *sendbuf; /* the uncached alias of _pckt_buffer, its address OR 0x20000000 */
    void *ackbuf;  /* the same for _send_buffer */
    void *iopbuf;  /* the IOP's buffer address, read from and written to a SIF register */
    SifCmdEntry *systbl;
    int nsys;
    SifCmdEntry *usrtbl;
    int nusr;
    int *sreg;
} SifCmdData; /* derived name */

/* sifcmd.o's _data_table; sifrpc.o has a static of the same name */
extern SifCmdData sifcmd_data_table;

int _sceSifCmdIntrHdlr(int channel);

#endif /* SCE_LIBKERNL_SIFCMD_INTERNAL_H */
