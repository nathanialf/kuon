#ifndef STDARG_H
#define STDARG_H

typedef char *va_list;

/* Every register argument has an 8-byte slot below the caller's stack arguments. */
#define va_start(ap, last)                                                                         \
    (ap = (va_list)__builtin_next_arg(last) -                                                      \
          (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, type) (*(type *)((ap += 8) - 8))
#define va_end(ap) ((void)0)

#endif
