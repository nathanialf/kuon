/* libgcc.a member _umoddi3.o */
#include "udivmoddi4.h"

UDItype __umoddi3(UDItype u, UDItype v)
{
    UDItype w;

    (void)__udivmoddi4(u, v, &w);

    return w;
}
