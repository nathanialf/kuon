/*
 * sce/sifdev.h
 *
 * The file calls and the ELF loader of libkernl, under the public name of the PS2 SDK header for
 * them (sifdev.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_SIFDEV_H
#define SCE_SIFDEV_H

#define SCE_NOWAIT 0x8000 /* sceOpen's flag: the calls do not wait for the IOP */

struct sce_stat {
    unsigned int st_mode;
    unsigned int st_attr;
    unsigned int st_size;
    unsigned char st_ctime[8];
    unsigned char st_atime[8];
    unsigned char st_mtime[8];
    unsigned int st_hisize;
    unsigned int st_private[6];
};

struct sce_dirent {
    struct sce_stat d_stat;
    char d_name[256];
    void *d_private;
};

/* what sceSifLoadElf gives ExecPS2 */
typedef struct { /* field names derived */
    unsigned int epc;
    unsigned int gp;
    unsigned int sp;
    unsigned int dummy;
} sceExecData;

int sceFsReset(void);
int sceOpen(char *name, int flags, ...);
int sceRead(int fd, void *buf, int nbyte);
int sceClose(int fd);
int sceWrite(int fd, void *buf, int nbyte);
int sceLseek(int fd, int offset, int where);
long sceLseek64(int fd, long offset, int where);
int sceChstat(char *name, struct sce_stat *buf, unsigned int cbit);
int sceGetstat(char *name, struct sce_stat *buf);
int sceRename(char *oldname, char *newname);
int sceRemove(char *name);
int sceReadlink(char *path, char *buf, unsigned int bufsize);
int sceSymlink(char *existing, char *newname);
int sceChdir(char *name);
int sceMkdir(char *name, int flag);
int sceRmdir(char *name);
int sceDopen(char *name);
int sceDclose(int fd);
int sceDread(int fd, struct sce_dirent *buf);
int sceSync(char *path, int flag);
int sceFormat(char *path, char *blkdev, void *arg, int arglen);
int sceMount(char *fs, char *dev, int flag, void *arg, int arglen);
int sceUmount(char *name);
int sceDevctl(char *name, int cmd, void *arg, unsigned int arglen, void *bufp, unsigned int buflen);
int sceIoctl2(int fd, int cmd, void *arg, unsigned int arglen, void *bufp, unsigned int buflen);
int sceSifLoadElf(const char *name, sceExecData *data);
int sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data);

#endif /* SCE_SIFDEV_H */
