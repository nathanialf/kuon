/*
 * sce/libdev.h
 *
 * The entry points of libdev.a the game calls and their neighbours, under the
 * public name of the SDK's header for them.  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBDEV_LIBDEV_H
#define SCE_LIBDEV_LIBDEV_H

void sceDevVif0Reset(void);
void sceDevVif1Reset(void);
void sceDevVu1Reset(void);
int sceDevVu1Pause(void);
int sceDevVu1Continue(void);
void sceDevVu1PutDBit(int on);
void sceDevVu1PutTBit(int on);
int sceDevVu1GetDBit(void);
int sceDevVu1GetTBit(void);
void sceDevVu1Exec(unsigned short addr);
unsigned short sceDevVu1GetTpc(void);

#endif /* SCE_LIBDEV_LIBDEV_H */
