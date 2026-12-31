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

void sceSifExecNotifyHandler(int system,
                             int arg0); /* sceSifResetIop's and sceSifSyncIop's callee */
int Deci2Call(int req, void *args);     /* the spelling at 1 site */
void *EndOfHeap(void);
void InitAlarm(void); /* definition in sce/ */
int InitThread(void); /* definition in sce/ */
int _iSuspendThread(int id);
int _iWakeupThread(int id);
void _sceIDC(unsigned int start, unsigned int end);
void _sceSDC(unsigned int start, unsigned int end);
void kprintf(char *fmt, ...);                                        /* definition in sce/ */
void kputs(char *s);                                                 /* definition in sce/ */
int sceDeci2ExRecv(int s, void *buf, unsigned short len);            /* definition in sce/ */
int sceDeci2ExSend(int s, void *buf, unsigned short len);            /* definition in sce/ */
int sceDeci2Open(unsigned short protocol, void *opt, void *handler); /* definition in sce/ */
void sceDeci2Poll(int s);                                            /* definition in sce/ */
int sceDeci2ReqSend(int s, signed char a1);                          /* definition in sce/ */
int sceFsInit(void);                                                 /* definition in sce/ */
void sceResetttyinit(void);                                          /* definition in sce/ */
int sceTtyInit(void);                                                /* definition in sce/ */
int sceTtyRead(void *buf, int size);                                 /* definition in sce/ */
int sceTtyWrite(const char *buf, int len);                           /* definition in sce/ */

/* a system call number and the entry it is given: the members that replace
   kernel calls each carry a table of these */
typedef struct { /* field names derived */
    int num;
    void *func;
} SyscallEntry; /* derived name */

int SetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1);

void *SetTLBHandler(void *handler);
unsigned int SetDebugHandler(int cause, void *handler);
void InitTLBFunctions(void);
int InitTLB(void);
extern int __sce_sema_id;
int __sceKernlGetEhSemaId(void);
unsigned int GetSystemCallEntry(int num);
void _InitSys(void);
void InitExecPS2(void);
void InitAlarm(void);
void sceSifInitRebootNotify(void);

extern char _end[]; /* the linker's: the end of the program's bss, where the heap starts */

/* the argument area the program loader reads: the words argv points to, then
   the strings they point to; the kernel's, set by InitTLBFunctions */
extern char **_kExecArg;

void _kTLBException(void);   /* an exception handler, not C */
void _kDebugException(void); /* an exception handler, not C */
void _kExitTLBHandler(void); /* the system call _kTLBException leaves by */

#endif /* SCE_LIBKERNL_LIBKERNL_INTERNAL_H */
