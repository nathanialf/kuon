/*
 * libaio.h: declarations of libaio.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef LIBAIO_H
#define LIBAIO_H

typedef enum {
    AIOC_NONE,
    AIOC_OPEN,
    AIOC_CLOSE,
    AIOC_READ,
    AIOC_WRITE,
    AIOC_LSEEK,
    AIOC_LSEEK64,
    AIOC_CHSTAT,
    AIOC_GETSTAT,
    AIOC_RENAME,
    AIOC_REMOVE,
    AIOC_READLINK,
    AIOC_SYMLINK,
    AIOC_CHDIR,
    AIOC_MKDIR,
    AIOC_RMDIR,
    AIOC_DOPEN,
    AIOC_DCLOSE,
    AIOC_DREAD,
    AIOC_SYNC,
    AIOC_FORMAT,
    AIOC_MOUNT,
    AIOC_UMOUNT,
    AIOC_DEVCTL,
    AIOC_IOCTL2,
    AIOC_CD_SEARCHFILE
} AIO_COMMAND; /* derived name */

typedef struct {
    char name0[256];
    char name1[256];
    char buf[4096];
    int a[8];
    long al;
    AIO_COMMAND ccmd;
    AIO_COMMAND lcmd;
    int result;
} AIO; /* derived name */

int AioInit(int priority);
int AioCmdSync(int mode, int *cmd, int *result);
int AioCdSearchFile(char *filename, sceCdlFILE *buf);

#endif /* LIBAIO_H */
