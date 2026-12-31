/*
 * Spirit.h
 *
 * Declarations of Spirit.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_SPIRIT_H
#define SEIMEI_SPIRIT_H

void InitSpiritMng(void);
void AddSpiritNum(int Id, short AddNum, unsigned char bApplyEquip);
short GetSpiritNum(int Id);
int CheckSpiritType(int Id);

#endif /* SEIMEI_SPIRIT_H */
