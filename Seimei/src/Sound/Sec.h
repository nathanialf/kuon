/*
 * Sec.h: declarations of Sec.c. The image does not name the header; its name is derived from the
 * source file's.
 */
#ifndef SEC_H
#define SEC_H

int SND_SecLoadCommon(void);
int SND_SecLoadPlayer(int id);
int SND_SecLoadMap(int id);
int SND_SecLoadSpirit(int button, int id);
int SND_SecRemovePlayer(void);
int SND_SecRemoveMap(void);
int SND_SecRemoveSpirit(int button);
#ifndef VERSION_KOR
void ChangeLanguageSound(void);
void RestartMapSe(void);
#endif

#endif /* SEC_H */
