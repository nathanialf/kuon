/*
 * menu_util.h
 *
 * What the menus' items do, and the helpers the menu sources share. The image does not name its headers: this one's name is
 * derived from the source it declares for (menu_util.c).
 */
#ifndef SEIMEI_MENU_UTIL_H
#define SEIMEI_MENU_UTIL_H

int MenuReadFile(unsigned char **pOutputData, char *pFileName);
int Menu_CallMenu(unsigned char *pMenuMng, int menu_id, unsigned int vari);
void SetCtrlFuncCtrlId(int ctrl_id);
void Menu_SetNoSndOff(int off);
int Menu_SND_Play2D(int iSndId, short sVol, short sPitch);

#endif /* SEIMEI_MENU_UTIL_H */
