/*
 * sce/libkernl_internal.h  (derived name: the file name is ours)
 *
 * libkernl's declarations that are not in the public headers
 * (eekernel.h, sifdev.h, sifrpc.h, sifcmd.h): the start-up
 * helpers _InitSys calls, the DECI2 and tty layer, the file stub's and the
 * SIF members' internal helpers, and the assembled TLB and cache entry
 * points the C members call.
 */
#ifndef SCE_LIBKERNL_LIBKERNL_INTERNAL_H
#define SCE_LIBKERNL_LIBKERNL_INTERNAL_H

void sceSifExecNotifyHandler(int system,
                             int arg0); /* sceSifResetIop's and sceSifSyncIop's callee */
int Deci2Call(int req, void *args);
void *EndOfHeap(void);
void InitAlarm(void);
int InitThread(void);
int _iSuspendThread(int id);
int _iWakeupThread(int id);
void _sceIDC(unsigned int start, unsigned int end);
void _sceSDC(unsigned int start, unsigned int end);
void kprintf(char *fmt, ...);
void kputs(char *s);
int sceDeci2ExRecv(int s, void *buf, unsigned short len);
int sceDeci2ExSend(int s, void *buf, unsigned short len);
int sceDeci2Open(unsigned short protocol, void *opt, void *handler);
void sceDeci2Poll(int s);
int sceDeci2ReqSend(int s, signed char a1);
int sceFsInit(void);
void sceResetttyinit(void);
int sceTtyInit(void);
int sceTtyRead(void *buf, int size);
int sceTtyWrite(const char *buf, int len);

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
void sceSifInitRebootNotify(void);

extern char _end[]; /* the linker's: the end of the program's bss, where the heap starts */

/* the argument area the program loader reads: the words argv points to, then
   the strings they point to; the kernel's, set by InitTLBFunctions */
extern char **_kExecArg;

void _kTLBException(void);   /* an exception handler, not C */
void _kDebugException(void); /* an exception handler, not C */
void _kExitTLBHandler(void); /* the system call _kTLBException leaves by */

#endif /* SCE_LIBKERNL_LIBKERNL_INTERNAL_H */
