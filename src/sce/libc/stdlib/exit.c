/* libc.a member exit.o */
#include <stdlib.h>
#include <unistd.h>
#include <reent.h>

void exit(int code)
{
    struct Atexit *p;
    int n;

    for (p = _impure_ptr->atexit; p; p = p->next) {
        for (n = p->ind; --n >= 0;) {
            (*p->fns[n])();
        }
    }
    if (_impure_ptr->cleanup) {
        (*_impure_ptr->cleanup)(_impure_ptr);
    }
    _exit(code);
}
