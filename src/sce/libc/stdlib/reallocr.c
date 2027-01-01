/* libc.a member reallocr.o */
#include <string.h>
#include <reent.h>
#include <stdlib.h>
#include <libc_internal.h>
#include "malloc_internal.h"

#define MALLOC_COPY(dest, src, nbytes)                                                             \
    do {                                                                                           \
        INTERNAL_SIZE_T mcsz = (nbytes);                                                           \
        if (mcsz <= 9 * sizeof(mcsz)) {                                                            \
            INTERNAL_SIZE_T *mcsrc = (INTERNAL_SIZE_T *)(src);                                     \
            INTERNAL_SIZE_T *mcdst = (INTERNAL_SIZE_T *)(dest);                                    \
            if (mcsz >= 5 * sizeof(mcsz)) {                                                        \
                *mcdst++ = *mcsrc++;                                                               \
                *mcdst++ = *mcsrc++;                                                               \
                if (mcsz >= 7 * sizeof(mcsz)) {                                                    \
                    *mcdst++ = *mcsrc++;                                                           \
                    *mcdst++ = *mcsrc++;                                                           \
                    if (mcsz >= 9 * sizeof(mcsz)) {                                                \
                        *mcdst++ = *mcsrc++;                                                       \
                        *mcdst++ = *mcsrc++;                                                       \
                    }                                                                              \
                }                                                                                  \
            }                                                                                      \
            *mcdst++ = *mcsrc++;                                                                   \
            *mcdst++ = *mcsrc++;                                                                   \
            *mcdst = *mcsrc;                                                                       \
        } else                                                                                     \
            memcpy(dest, src, mcsz);                                                               \
    } while (0)

void *_realloc_r(Reent *reent_ptr, void *oldmem, unsigned int bytes)
{
    INTERNAL_SIZE_T nb;

    mchunkptr oldp;
    INTERNAL_SIZE_T oldsize;

    mchunkptr newp;
    INTERNAL_SIZE_T newsize;
    void *newmem;

    mchunkptr next;
    INTERNAL_SIZE_T nextsize;

    mchunkptr prev;
    INTERNAL_SIZE_T prevsize;

    mchunkptr remainder;
    INTERNAL_SIZE_T remainder_size;

    mchunkptr bck;
    mchunkptr fwd;

    if (oldmem == 0)
        return _malloc_r(reent_ptr, bytes);

    __malloc_lock(reent_ptr);

    newp = oldp = mem2chunk(oldmem);
    newsize = oldsize = chunksize(oldp);

    nb = request2size(bytes);

    if ((long)(oldsize) < (long)(nb)) {
        next = chunk_at_offset(oldp, oldsize);
        if (next == top || !inuse(next)) {
            nextsize = chunksize(next);

            if (next == top) {
                if ((long)(nextsize + newsize) >= (long)(nb + MINSIZE)) {
                    newsize += nextsize;
                    top = chunk_at_offset(oldp, nb);
                    set_head(top, (newsize - nb) | PREV_INUSE);
                    set_head_size(oldp, nb);
                    __malloc_unlock(reent_ptr);
                    return chunk2mem(oldp);
                }
            }

            else if (((long)(nextsize + newsize) >= (long)(nb))) {
                unlink(next, bck, fwd);
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        if (!prev_inuse(oldp)) {
            prev = prev_chunk(oldp);
            prevsize = chunksize(prev);

            if (next != 0) {
                if (next == top) {
                    if ((long)(nextsize + prevsize + newsize) >= (long)(nb + MINSIZE)) {
                        unlink(prev, bck, fwd);
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = chunk2mem(newp);
                        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                        top = chunk_at_offset(newp, nb);
                        set_head(top, (newsize - nb) | PREV_INUSE);
                        set_head_size(newp, nb);
                        __malloc_unlock(reent_ptr);
                        return newmem;
                    }
                }

                else if (((long)(nextsize + prevsize + newsize) >= (long)(nb))) {
                    unlink(next, bck, fwd);
                    unlink(prev, bck, fwd);
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = chunk2mem(newp);
                    MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                    goto split;
                }
            }

            if (prev != 0 && (long)(prevsize + newsize) >= (long)nb) {
                unlink(prev, bck, fwd);
                newp = prev;
                newsize += prevsize;
                newmem = chunk2mem(newp);
                MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                goto split;
            }
        }

        newmem = _malloc_r(reent_ptr, bytes);

        if (newmem == 0) {
            __malloc_unlock(reent_ptr);
            return 0;
        }

        if ((newp = mem2chunk(newmem)) == next_chunk(oldp)) {
            newsize += chunksize(newp);
            newp = oldp;
            goto split;
        }

        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
        _free_r(reent_ptr, oldmem);
        __malloc_unlock(reent_ptr);
        return newmem;
    }

split:

    remainder_size = long_sub_size_t(newsize, nb);

    if (remainder_size >= (long)MINSIZE) {
        remainder = chunk_at_offset(newp, nb);
        set_head_size(newp, nb);
        set_head(remainder, remainder_size | PREV_INUSE);
        set_inuse_bit_at_offset(remainder, remainder_size);
        _free_r(reent_ptr, chunk2mem(remainder));
    } else {
        set_head_size(newp, newsize);
        set_inuse_bit_at_offset(newp, newsize);
    }

    __malloc_unlock(reent_ptr);
    return chunk2mem(newp);
}
