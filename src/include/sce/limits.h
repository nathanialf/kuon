/*
 * sce/limits.h
 *
 * The ranges of the integer types, under the public name of the C header for
 * them.  long is 64 bits wide.
 */
#ifndef SCE_LIBC_LIMITS_H
#define SCE_LIBC_LIMITS_H

#define INT_MAX 0x7fffffff
#define LONG_MAX 0x7FFFFFFFFFFFFFFFL
#define LONG_MIN (-LONG_MAX - 1L)
#define ULONG_MAX (~0UL)

#endif /* SCE_LIBC_LIMITS_H */
