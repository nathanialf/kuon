/*
 * Memory.h (header name derived: the image names only Memory.c)
 *
 * The game's memory manager.
 */
#pragma once

void MemInit(void);
void *MemAllocReal(unsigned int size, char *lpFuncName, char *lpUseName);
void *MemAllocAlignReal(unsigned int size, unsigned int align, char *lpFuncName, char *lpUseName);
void MemFree(void *lpMem);
void SetFixMemoryEndIndex(void);
