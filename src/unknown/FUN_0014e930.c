#include "unknown.h"

int GetMdlInfoStart(unsigned int index)
{
    Unknown00257f50 *data = D_00257f50;

    switch (index) {
    case 0:
        return data->part[0];
    case 1:
        return data->part[1];
    case 2:
        return data->part[2];
    case 3:
        return data->part[3];
    case 4:
        return data->part[4];
    case 5:
        return data->part[5];
    case 6:
        return data->part[6];
    case 7:
        return data->part[7];
    }
    return 0;
}
