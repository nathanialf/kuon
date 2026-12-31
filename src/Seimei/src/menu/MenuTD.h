/*
 * MenuTD.h
 *
 * The messages the game opens over play: the queue of calls and the dialog that shows them. The image does not name its headers: this one's name is
 * derived from the source it declares for (MenuTD.c).
 */
#ifndef SEIMEI_MENUTD_H
#define SEIMEI_MENUTD_H

int Menu_TD_Init(void);
int Menu_TD_CallOrder(int msg_id, int flag, int check);
int Menu_TD_IsPlay(void);
int Menu_TD_Update(void);
int Menu_TD_Draw(void);

#endif /* SEIMEI_MENUTD_H */
