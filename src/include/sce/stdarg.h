/*
 * sce/libc/stdarg.h
 *
 * The compiler's own argument-list interface: ee-gcc 2.96 types the list and
 * steps it with builtins, which this header only names; under 2.9 the list is
 * a pointer over the 8-byte slots the registers are saved in.  Nothing here
 * is copied from an SDK header.
 */
#ifndef SCE_LIBC_STDARG_H
#define SCE_LIBC_STDARG_H

#if __GNUC_MINOR__ >= 96

typedef __builtin_va_list va_list;

#define va_start(ap, last) __builtin_stdarg_start((ap), last)
#define va_end(ap) __builtin_va_end(ap)
#define va_arg(ap, type) __builtin_va_arg((ap), type)

#else

typedef char *va_list;

/* the register slots left after the named arguments, 8 bytes each, end where
   the stack's arguments start */
#define va_start(ap, last)                                                                         \
    ((ap) = (va_list)__builtin_next_arg(last) -                                                    \
            (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_end(ap) ((void)0)
#define va_arg(ap, type)                                                                           \
    (((type *)((ap) += 8))[-(8 / (int)sizeof(type))]) /* no argument is wider than a slot */

#endif

#endif /* SCE_LIBC_STDARG_H */
