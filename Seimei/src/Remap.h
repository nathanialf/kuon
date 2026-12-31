/*
 * Remap.h (header name derived: the macro has no source file of its own)
 *
 * Turning a file's offsets into addresses once it is in memory.
 */
#pragma once

/* An offset of 0 stays a null pointer.  Derived name. */
#define REMAP(lpTop, lpMember)                                                                     \
    if (lpMember)                                                                                  \
    (lpMember) = (void *)((unsigned int)(lpTop) + (unsigned int)(lpMember))
