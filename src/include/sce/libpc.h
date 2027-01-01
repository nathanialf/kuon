/*
 * sce/libpc.h
 *
 * The performance counter calls of libkernel, under the public name of the
 * PS2 SDK header for them (libpc.h).  Nothing here is copied from an SDK
 * header: the bits are the performance counter control register's.
 */
#ifndef SCE_LIBPC_H
#define SCE_LIBPC_H

#define SCE_PC_U0 (1 << 4)            /* counter 0 counts in user mode */
#define SCE_PC0_CPU_CYCLE (1 << 5)    /* counter 0: processor cycles */
#define SCE_PC_U1 (1 << 14)           /* counter 1 counts in user mode */
#define SCE_PC1_DCACHE_MISS (6 << 15) /* counter 1: data cache misses */
#define SCE_PC_CTE (1U << 31)         /* counter enable */

int scePcStart(int ctrl, unsigned int pcr0, unsigned int pcr1);
int scePcStop(void);

#endif /* SCE_LIBPC_H */
