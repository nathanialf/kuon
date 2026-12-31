/*
 * sce/stddef.h
 *
 * The null pointer constant and the types of sizeof and of a pointer difference,
 * under the public name of the C header for them.
 */
#ifndef SCE_LIBC_STDDEF_H
#define SCE_LIBC_STDDEF_H

#ifndef NULL
#define NULL 0
#endif

typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;

#endif /* SCE_LIBC_STDDEF_H */
