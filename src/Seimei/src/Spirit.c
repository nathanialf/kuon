#include "Spirit.h"
#include "ItemMng.h"































void InitSpiritMng(void) {}






void AddSpiritNum(int Id, short AddNum, unsigned char bApplyEquip)
{



    if (bApplyEquip) { ItemMng_Add(3, Id, AddNum); }
}






short GetSpiritNum(int Id)
{
    return ItemMng_GetItemNum(3, Id);
}






int CheckSpiritType(int Id)
{
    switch (Id) {
    case 8:
    case 9:
    case 10:
    case 12:
    case 20:
    case 38:
        return 1;
    }
    return 0;
}
