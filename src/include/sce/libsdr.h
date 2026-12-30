/*
 * sce/libsdr/libsdr.h
 *
 * Declarations of the sound driver's remote library, under the public name
 * of the PS2 SDK header for it (libsdr.h).  Each one is the signature of the
 * member that defines the symbol in sce/.  Nothing here is copied from an
 * SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SCE_LIBSDR_LIBSDR_H
#define SCE_LIBSDR_LIBSDR_H

int sceSdRemoteInit(void);
int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int block);

#endif /* SCE_LIBSDR_LIBSDR_H */
