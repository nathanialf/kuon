/* libc.a member impure.o: the default reentrancy record and the pointer
 * every reentrant wrapper reads. */
#include <reent.h>

/* The record's fields up to the rand seed: the three standard streams, an
 * empty emergency buffer, the "C" locale and a seed of 1. */
static Reent impure_data = {
    0,
    &impure_data.sf[0],
    &impure_data.sf[1],
    &impure_data.sf[2],
    0,
    "",
    0,
    "C",
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    "",
    {0},
    0,
    1,
};

Reent *_impure_ptr = &impure_data;
