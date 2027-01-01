/*
 * sce/libcdvd.h
 *
 * The library's declarations, under the public name of the header for them
 * (libcdvd.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBCDVD_LIBCDVD_H
#define SCE_LIBCDVD_LIBCDVD_H

/* The read mode sceCdRead and sceCdStream take. */
typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} CdRMode; /* derived name */

/* a file's place on the disc, as sceCdSearchFile finds it */
typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} sceCdlFILE;

/* sceCdGetError's code for a tray opened while reading. */
#define SCECdErTRMOPN 0x31

/* the real-time clock as sceCdReadClock returns it, the fields in BCD */
typedef struct {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} sceCdCLOCK;

int sceCdDiskReady(int mode);
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, CdRMode *mode);
int sceCdReadClock(sceCdCLOCK *clock);
int sceCdSearchFile(sceCdlFILE *fp, const char *name);
int sceCdStInit(int bufmax, int bankmax, void *buf);
int sceCdStRead(int sectors, void *buf, int mode, int *err);
int sceCdStSeekF(int lsn);
int sceCdStStart(int lsn, CdRMode *mode);
int sceCdStStat(void);
int sceCdStStop(void);
int sceCdStream(int lsn, int sectors, void *buf, int cmd, CdRMode *mode);

int sceCdTrayReq(int param, int *traychk);

#endif /* SCE_LIBCDVD_LIBCDVD_H */
