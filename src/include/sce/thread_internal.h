/*
 * thread_internal.h  (derived name: the file name is ours)
 *
 * What thread.o's functions share. The member is one source file; it is in
 * pieces here while iWakeupThread and iSuspendThread, which hold a system
 * call of their own, are not matched, and its statics are global for as long.
 */
#ifndef SCE_LIBKERNL_THREAD_INTERNAL_H
#define SCE_LIBKERNL_THREAD_INTERNAL_H

typedef struct { /* field names derived */
    unsigned char code;
    unsigned char id;
} KernEvent; /* derived name */

typedef struct { /* field names derived */
    int ridx;
    int widx;
    KernEvent ent[512];
} KernEventRing; /* derived name */

/* the semaphore that wakes the kernel event thread and the ring of events
   the interrupt-side calls post to it; defined here when the member is
   whole */
extern int topSema;
extern KernEventRing topArg;

/* the kernel event thread's id, zero until InitThread creates it */
extern int topId;

#endif /* SCE_LIBKERNL_THREAD_INTERNAL_H */
