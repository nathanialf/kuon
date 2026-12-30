/*
 * sce/libc/stdarg.h
 *
 * The compiler's own argument-list interface: ee-gcc 2.96 types the list and
 * steps it with builtins, which this header only names.  Nothing here is
 * copied from an SDK header.
 */
#ifndef SCE_LIBC_STDARG_H
#define SCE_LIBC_STDARG_H

typedef __builtin_va_list va_list;

#define va_start(ap, last) __builtin_stdarg_start((ap), last)
#define va_end(ap) __builtin_va_end(ap)
#define va_arg(ap, type) __builtin_va_arg((ap), type)

#endif /* SCE_LIBC_STDARG_H */
