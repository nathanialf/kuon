/*
 * sce/signal.h
 *
 * raise, the reentrant signal calls under it and kill, which libkernl's glue.c
 * supplies, under the name of newlib's header for them.  Nothing here is copied
 * from an SDK header.
 */
#ifndef SCE_LIBC_SIGNAL_H
#define SCE_LIBC_SIGNAL_H

int raise(int sig);
int _raise_r(void *ptr, int sig);
int _init_signal_r(void *ptr);
int __sigtramp_r(void *ptr, int signo);
int kill(int pid, int sig);

#endif /* SCE_LIBC_SIGNAL_H */
