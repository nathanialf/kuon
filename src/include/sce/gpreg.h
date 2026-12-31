/*
 * sce/libkernl/gpreg.h  (derived name: the file name is ours)
 *
 * The gp register.  A handler that a program registers with the SDK runs
 * under the gp of the module that registered it.
 */
#ifndef SCE_LIBKERNL_GPREG_H
#define SCE_LIBKERNL_GPREG_H

static inline unsigned int GetGp(void) /* derived name */
{
    unsigned int gp;

    __asm__ __volatile__("move %0, $28" : "=r"(gp) : : "memory");
    return gp;
}

/* loads gp and answers what it was */
static inline unsigned int SetGp(unsigned int gp) /* derived name */
{
    unsigned int old;

    __asm__ __volatile__("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

#endif /* SCE_LIBKERNL_GPREG_H */
