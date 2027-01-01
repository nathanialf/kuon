/* libgcc.a member _udivdi3.o */
#include "udivmoddi4.h"

UDItype __udivdi3(UDItype u, UDItype v)
{
    return __udivmoddi4(u, v, (UDItype *)0);
}
