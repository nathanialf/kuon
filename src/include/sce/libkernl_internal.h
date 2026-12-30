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
void InitAlarm(void);      /* definition in sce/ */
int InitThread(void);      /* definition in sce/ */
int _iSuspendThread(void); /* the spelling at 1 site */
int _iWakeupThread(void);  /* the spelling at 1 site */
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

/* The members' own thunks of system calls 90, 91 and 116.  Call 90 is what
   the member first sets, by call 116, to its copy routine; 91 it then sets to
   an entry of the code it copied, which answers the handler of a call. */
int tlb_Copy(void *dest, void *src, unsigned int size);
void *tlb_GetEntryAddress(int num);
void tlb_setup(int num, void *func);
int SetTLBEntry(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1);
int initsys_Copy(void *dest, void *src, unsigned int size);
unsigned int *FindAddress(unsigned int *start, unsigned int *end, void *value);
void initsys_setup(int num, void *func);
void osd_setup(int num, void *func);
int osd_Copy(void *dest, void *src, unsigned int size);
void *osd_GetEntryAddress(int num);
int exec_Copy(void *dest, void *src, unsigned int size);
void exec_setup(int num, void *func);
void alarm_setup(int num, void *func);
int alarm_Copy(void *dest, void *src, unsigned int size);
void *alarm_GetEntryAddress(int num);

void *SetTLBHandler(void *handler);
unsigned int SetDebugHandler(int cause, void *handler);
int tlb_kCopy(unsigned int *dest, unsigned int *src, unsigned int size);
void InitTLBFunctions(void);
int InitTLB(void);
int InitTLB32MB(void);
extern int __sce_sema_id;
void supplement_crt0(void);
int __sceKernlGetEhSemaId(void);
int initsys_kCopy(unsigned int *dest, unsigned int *src, unsigned int size);
unsigned int *kFindAddress(unsigned int *start, unsigned int *end, unsigned int value);
unsigned int GetSystemCallEntry(int num);
void InitSystemCallTableAddress(void);
void _InitSys(void);
int osd_kCopy(unsigned int *dest, unsigned int *src, unsigned int size);
int PatchIsNeeded(void);
void InitExecPS2(void);
int exec_kCopy(unsigned char *dest, unsigned char *src, unsigned int size);
char *SetArg(char *name, int argc, char **argv);
void TerminateLibrary(void);
int alarm_kCopy(unsigned int *dest, unsigned int *src, unsigned int size);
void InitAlarm(void);
void sceSifInitRebootNotify(void);

/* the argument area the program loader reads: the words argv points to, then
   the strings they point to; the kernel's, set by InitTLBFunctions */
extern char **_kExecArg;

/* a function to run when the IOP is reset */
typedef struct { /* field names derived */
    int (*func)(int arg0, void *arg);
    void *arg;
    int gp; /* the gp it was given under */
    int pad;
} ResetEntry; /* derived name */

#define RESET_ENTRIES 32

/* the program's table and its length, and the library's own */
extern ResetEntry *g_pUserRebootBuf;
extern int g_iUserRebootSize;
extern ResetEntry g_SysRebootBuf[RESET_ENTRIES];

void _kTLBException(void);   /* an exception handler, not C */
void _kDebugException(void); /* an exception handler, not C */
void _kExitTLBHandler(void); /* the system call _kTLBException leaves by */

#endif /* SCE_LIBKERNL_LIBKERNL_INTERNAL_H */
