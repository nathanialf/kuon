/* libc.a member rand.o */
#include <stdlib.h>
#include <reent.h>

#define RAND_MAX 0x7fffffff

void srand(unsigned int seed)
{
    _impure_ptr->rand_next = seed;
}

int rand(void)
{
    /* This multiplier was obtained from Knuth, D.E., "The Art of
       Computer Programming," Vol 2, Seminumerical Algorithms, Third
       Edition, Addison-Wesley, 1998, p. 106 (line 26) & p. 108 */
    _impure_ptr->rand_next = _impure_ptr->rand_next * 6364136223846793005LL + 1;
    return (int)((_impure_ptr->rand_next >> 32) & RAND_MAX);
}
