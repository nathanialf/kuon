/*
 * sce/unistd.h
 *
 * The system-call entry points libkernl's glue.c supplies to newlib, under the
 * name of newlib's header for them.  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBC_UNISTD_H
#define SCE_LIBC_UNISTD_H

int close(int fd);
long lseek(int fd, long offset, int whence);
int read(int fd, void *buf, int size);
int write(int fd, const void *buf, int size);
int isatty(int fd);
int getpid(void);
void *sbrk(int incr);
void _exit(int status);

#endif /* SCE_LIBC_UNISTD_H */
