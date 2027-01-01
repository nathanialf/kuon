/*
 * sce/libkernl/kpatch/kpatch.h  (derived name: the file name is ours)
 *
 * The kernel code three members of libkernl carry as an array of words
 * (tlbsrc, osdsrc, srcfile): C compiled apart from the library, linked at the
 * kernel address it is copied to.  The first function of each answers the
 * address of the code for a system call; the member sets it as call 91.
 */
#ifndef SCE_LIBKERNL_KPATCH_H
#define SCE_LIBKERNL_KPATCH_H

typedef struct { /* field names derived */
    int num;
    void *func;
} SyscallEntry; /* derived name */

#endif /* SCE_LIBKERNL_KPATCH_H */
