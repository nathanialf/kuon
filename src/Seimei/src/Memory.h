/*
 * Memory.h (header name derived: the image names only Memory.c)
 *
 * The game's memory manager.
 */
#pragma once

#include "sce/stddef.h"

void MemInit(void);
void *MemAllocReal(unsigned int size, const char *lpFuncName, const char *lpUseName);
void *MemAllocAlignReal(unsigned int size, unsigned int align, const char *lpFuncName,
                        const char *lpUseName);
void MemFree(void *lpMem);
void SetFixMemoryEndIndex(void);

/* The caller's name goes along with the request.  Derived names. */
#define MemAlloc(size) MemAllocReal(size, __FUNCTION__, "")
#define MemAllocAlign(size, align) MemAllocAlignReal(size, align, __FUNCTION__, "")

/* Frees a block and forgets its address.  Derived name. */
#define MEM_FREE(lpMem)                                                                            \
    {                                                                                              \
        MemFree(lpMem);                                                                            \
        (lpMem) = NULL;                                                                            \
    }
