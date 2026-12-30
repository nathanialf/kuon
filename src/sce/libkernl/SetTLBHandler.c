/* libkernl.a: the exception handlers a program can set */
#include <eekernel.h>
#include <libkernl_internal.h>

/* the TLB miss handler, which the thunk at 0x116640 calls, and the handler
   of each other cause, which the thunk at 0x116880 calls */
void *_kTLBRefillHandler = 0;
void *_kDebugHandler[16] = {0};

void *SetTLBHandler(void *handler)
{
    _kTLBRefillHandler = handler;
    SetVTLBRefillHandler(1, _kTLBException);
    SetVTLBRefillHandler(2, _kTLBException);
    SetVTLBRefillHandler(3, _kTLBException);
    return handler;
}

/* sets the handler of a cause; answers the one before */
unsigned int SetDebugHandler(int cause, void *handler)
{
    unsigned int old;

    if ((unsigned int)(cause - 1) >= 13) {
        return 0xFFFFFFFF;
    }
    old = (unsigned int)_kDebugHandler[cause];
    _kDebugHandler[cause] = handler;
    if ((unsigned int)(cause - 1) < 3) {
        SetVTLBRefillHandler(cause, _kDebugException);
    } else {
        SetVCommonHandler(cause, _kDebugException);
    }
    return old;
}
