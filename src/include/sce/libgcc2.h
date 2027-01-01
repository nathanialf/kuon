/*
 * sce/libgcc2.h
 *
 * The declarations this archive's members share, under the public name the
 * archive's own sources use for this header.  Nothing here is copied from an
 * SDK header.
 */
#ifndef SCE_LIBGCC_LIBGCC2_H
#define SCE_LIBGCC_LIBGCC2_H

typedef int SItype;
typedef unsigned int USItype;
typedef long long DItype;
typedef unsigned long long UDItype;
typedef float SFtype;
typedef double DFtype;

struct DIstruct {
    SItype low, high;
};

typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

typedef void (*func_ptr)(void);
/* _ctors.o's constructor and destructor lists, which __main.o walks. */
extern func_ptr __CTOR_LIST__[];
extern func_ptr __DTOR_LIST__[];

DItype __fixunsdfdi(DFtype a);

#endif /* SCE_LIBGCC_LIBGCC2_H */
