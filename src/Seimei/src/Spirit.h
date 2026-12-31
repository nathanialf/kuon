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

/* Defined in other sources, declared here until the headers of those sources declare them. */
int ItemMng_Add(unsigned short type_, unsigned short idx_, short num_);
unsigned short ItemMng_GetItemNum(unsigned short type_, unsigned short idx_);

#endif /* SEIMEI_SPIRIT_H */
