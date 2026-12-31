/*
 * sce/libcdvd/libcdvd.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (libcdvd.h).  Each one is
 * the signature of the member that defines the symbol in sce/.  Nothing here
 * is copied from an SDK header.
 *
 * Only what this tree uses is declared.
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

int sceCdDiskReady(int mode); /* definition in sce/ */
int sceCdInit(int mode);
int sceCdMmode(int media); /* definition in sce/ */
int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf,
              CdRMode *mode);                                             /* definition in sce/ */
int sceCdReadClock(sceCdCLOCK *clock);                                    /* definition in sce/ */
int sceCdSearchFile(sceCdlFILE *fp, const char *name);                    /* definition in sce/ */
int sceCdStInit(int bufmax, int bankmax, void *buf);                      /* definition in sce/ */
int sceCdStRead(int sectors, void *buf, int mode, int *err);              /* definition in sce/ */
int sceCdStSeekF(int lsn);                                                /* definition in sce/ */
int sceCdStStart(int lsn, CdRMode *mode);                                 /* definition in sce/ */
int sceCdStStat(void);                                                    /* definition in sce/ */
int sceCdStStop(void);                                                    /* definition in sce/ */
int sceCdStream(int lsn, int sectors, void *buf, int cmd, CdRMode *mode); /* definition in sce/ */

int sceCdTrayReq(int param, int *traychk); /* definition in sce/ */

#endif /* SCE_LIBCDVD_LIBCDVD_H */
