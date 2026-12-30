/*
 * fslibsd.h: declarations of fslibsd.c. The image does not name the header; its name is derived from
 * the source file's.
 */
#ifndef FSLIBSD_H
#define FSLIBSD_H

int fssdInit(void);
int fssdCleanup(void);
int fssdIsInited(void);
int fssdSetMasterVolume(int iCore, unsigned short usLeftVol, unsigned short usRightVol);
int fssdCallRpc(int iModule, int iIsBlock, int iCmd, ...);
int fssdCallRpcVoid(int iModule, int iIsBlock, int iCmd);
int fssdCallRpcInt(int iModule, int iIsBlock, int iCmd, int iParam);
int fssdCallRpcStruct(int iModule, int iIsBlock, int iSend, int iRecv, int iCmd, void *pStruct);
unsigned int *fssdGetCalledRpcResult(void);
void fssdRegister(int iSdModuleId, void *(*psrcFunc)(unsigned int, void *, int, int *));
int fssdRequireIopToEeRpc(void);

#endif /* FSLIBSD_H */
