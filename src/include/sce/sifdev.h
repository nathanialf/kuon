/*
 * sce/sifdev.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (sifdev.h).  Nothing here is copied
 * from an SDK header.  Only what this tree uses is declared.
 */
#ifndef SCE_SIFDEV_H
#define SCE_SIFDEV_H

int sceOpen(char *name, int flags, ...);
int sceRead(int fd, void *buf, int nbyte);
int sceClose(int fd);

#endif /* SCE_SIFDEV_H */
