/*
 * sce/libkernl/libkernl_internal.h  (derived name: the file name is ours)
 *
 * libkernl's declarations that are not in the public headers this tree
 * reconstructs (eekernel.h, sifdev.h, sifrpc.h, sifcmd.h): the start-up
 * helpers _InitSys calls, the DECI2 and tty layer, the file stub's and the
 * SIF members' internal helpers, and the assembled TLB and cache entry
 * points the C members call.  Each declaration is the definition's in
 * sce/libkernl.
 */
#ifndef SCE_LIBKERNL_LIBKERNL_INTERNAL_H
#define SCE_LIBKERNL_LIBKERNL_INTERNAL_H

int sceSifExecNotifyHandler(int a0, int a1); /* sceSifResetIop's and sceSifSyncIop's callee */
int Deci2Call(int req, void *args);          /* the spelling at 1 site */
void *EndOfHeap(void);
void InitAlarm(void);                       /* definition in sce/ */
int InitThread(void);                       /* definition in sce/ */
int _iSuspendThread(void);                  /* the spelling at 1 site */
int _iWakeupThread(void);                   /* the spelling at 1 site */
void _change_addr(void *pkt, void *data);   /* definition in sce/ */
void _set_sreg(void *pkt, void *data);      /* definition in sce/ */
int _sceSifCmdIntrHdlr(int channel);        /* AddDmacHandler's handler, asm definition in sce/ */
void _request_bind(void *pkt, void *data);  /* definition in sce/ */
void _request_call(void *pkt, void *data);  /* definition in sce/ */
void _request_end(void *pkt, void *data);   /* definition in sce/ */
void _request_rdata(void *pkt, void *data); /* definition in sce/ */
int _sceCallCode(void *name, int code);     /* definition in sce/ */
void _sceFsIobSemaMK(void);                 /* definition in sce/ */
void _sceFsSigSema(void);                   /* definition in sce/ */
void _sceIDC(unsigned int start, unsigned int end);
void _sceSDC(unsigned int start, unsigned int end);
void deci2Putchar(int c);      /* definition in sce/ */
void *get_iob(unsigned int i); /* definition in sce/ */
void kExpandScratchPad(void);  /* the spelling at 1 site, asm definition in sce/ */
void kGetTLBEntry(void);       /* the spelling at 1 site, asm definition in sce/ */
void kProbeTLBEntry(void);     /* the spelling at 1 site, asm definition in sce/ */
void kPutTLBEntry(void);       /* the spelling at 1 site, asm definition in sce/ */
void kSetTLBEntry(void);       /* the spelling at 1 site, asm definition in sce/ */
void kprintf(char *fmt, ...);  /* definition in sce/ */
void kputs(char *s);           /* definition in sce/ */
int sceDeci2ExRecv(int s, void *buf, unsigned short len);            /* definition in sce/ */
int sceDeci2ExSend(int s, void *buf, unsigned short len);            /* definition in sce/ */
int sceDeci2Open(unsigned short protocol, void *opt, void *handler); /* definition in sce/ */
void sceDeci2Poll(int s);                                            /* definition in sce/ */
int sceDeci2ReqSend(int s, signed char a1);                          /* definition in sce/ */
int sceFsInit(void);                                                 /* definition in sce/ */
void sceResetttyinit(void);                                          /* definition in sce/ */
void sceTtyHandler(int event, int param, void *opt);                 /* definition in sce/ */
int sceTtyInit(void);                                                /* definition in sce/ */
int sceTtyRead(void *buf, int size);                                 /* definition in sce/ */
int sceTtyWrite(const char *buf, int len);                           /* definition in sce/ */
void topThread(void *arg);                                           /* definition in sce/ */

/* a system call number and the entry it is given: the members that replace
   kernel calls each carry a table of these */
typedef struct { /* field names derived */
    int num;
    void *func;
} SyscallEntry; /* derived name */

/* The members' own thunks of system calls 90, 91 and 116.  Call 90 is what
   the member first sets, by call 116, to its copy routine; 91 it then sets to
   an entry of the code it copied, which answers the handler of a call. */
int FUN_001161e0(void *dest, void *src, unsigned int size);
void *FUN_00116228(int num);
void FUN_00116238(int num, void *func);
int SetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1);
int FUN_00116a68(void *dest, void *src, unsigned int size);
unsigned int *FindAddress(unsigned int *start, unsigned int *end, void *value);
void FUN_00116c38(int num, void *func);
void FUN_00116ca0(int num, void *func);
int FUN_00116cb0(void *dest, void *src, unsigned int size);
void *FUN_00116cf8(int num);
int FUN_00116e20(void *dest, void *src, unsigned int size);
void FUN_00116e60(int num, void *func);
void FUN_001170c0(int num, void *func);
int FUN_001170d0(void *dest, void *src, unsigned int size);
void *FUN_00117118(int num);

void *SetTLBHandler(void *handler);
unsigned int SetDebugHandler(int cause, void *handler);
int FUN_001161f0(unsigned int *dest, unsigned int *src, unsigned int size);
void InitTLBFunctions(void);
int InitTLB(void);
int InitTLB32MB(void);
extern int D_00225410;
void supplement_crt0(void);
int FUN_00116a58(void);
int FUN_00116a78(unsigned int *dest, unsigned int *src, unsigned int size);
unsigned int *kFindAddress(unsigned int *start, unsigned int *end, unsigned int value);
unsigned int GetSystemCallEntry(int num);
void InitSystemCallTableAddress(void);
void _InitSys(void);
int FUN_00116cc0(unsigned int *dest, unsigned int *src, unsigned int size);
int PatchIsNeeded(void);
void InitExecPS2(void);
int FUN_00116e30(unsigned char *dest, unsigned char *src, unsigned int size);
char *SetArg(char *name, int argc, char **argv);
void FUN_00116f88(void);
int FUN_001170e0(unsigned int *dest, unsigned int *src, unsigned int size);
void sceSifInitRebootNotify(void);

/* the argument area the program loader reads: the words argv points to, then
   the strings they point to; the kernel's, set by InitTLBFunctions */
extern char **D_00225120;

/* a function to run when the IOP is reset */
typedef struct { /* field names derived */
    int (*func)(int arg0, void *arg);
    void *arg;
    int gp; /* the gp it was given under */
    int pad;
} ResetEntry; /* derived name */

#define RESET_ENTRIES 32

/* the program's table and its length, and the library's own */
extern ResetEntry *D_002263a8;
extern int D_002263ac;
extern ResetEntry D_002601c8[RESET_ENTRIES];

void _kTLBException(void);   /* an exception handler, not C */
void _kDebugException(void); /* an exception handler, not C */
void _kExitTLBHandler(void); /* the system call _kTLBException leaves by */

#endif /* SCE_LIBKERNL_LIBKERNL_INTERNAL_H */
