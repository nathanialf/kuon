/* libmpeg.a(pack.o), first part: the PSS stream ids.  The functions between
 * this part and pack_header.c switch the gp register around the callbacks
 * they register and call, which is assembly, and are not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>

/* the ten PSS stream descriptors: the id template of the stream and the mask
 * of the bits its stream number occupies */
typedef struct { /* field names derived */
    unsigned long long id;
    unsigned long long mask;
} StrDesc; /* derived name */

static StrDesc streamDesc[10] /* derived name */ = {
    {0xE000000000ULL, 0xFF00000000ULL}, {0xBDFFC00000ULL, 0xFFFFFFFFFFULL},
    {0xBDFFA00000ULL, 0xFFFFFFFFFFULL}, {0xBDFFA10000ULL, 0xFFFFFFFFFFULL},
    {0xBDFF900000ULL, 0xFFFFFFFFFFULL}, {0xC000000000ULL, 0xFF00000000ULL},
    {0xBD80000000ULL, 0xFFFF000000ULL}, {0xBDA0000000ULL, 0xFFFF000000ULL},
    {0xBD88000000ULL, 0xFFFF000000ULL}, {0xBD90000000ULL, 0xFFFF000000ULL},
};

long long _type2id(int type, int ch)
{
    long long id = 0;
    int sh = 0;

    if ((unsigned int)type < 10) {
        switch (streamDesc[type].mask) {
        case 0xFFFFFFFFFFULL:
            sh = 0;
            break;
        case 0xFFFF000000ULL:
            sh = 24;
            break;
        case 0xFF00000000ULL:
            sh = 32;
            break;
        }
        id = streamDesc[type].id | ((long long)ch << sh);
    }
    return id;
}

int _id2type(int *type, int *num, unsigned long long id)
{
    StrDesc *p = streamDesc;
    unsigned int i;
    int found = 0;

    for (i = 0; i < 10 && found == 0; i++) {
        unsigned long long m = p->mask;
        unsigned long long k;

        switch (m) {
        case 0xFFFFFFFFFFULL:
            m = id & 0xFFFFFF0000ULL;
            if (m == p->id) {
                *type = i;
                *num = id & 0xFFFF;
                found = 1;
            }
            break;
        case 0xFFFF000000ULL:
            switch (p->id) {
            case 0xBD20000000ULL:
                m = id & 0xFFE0000000ULL;
                k = 0x1F;
                break;
            case 0xBD80000000ULL:
            case 0xBD88000000ULL:
            case 0xBD90000000ULL:
            case 0xBDA0000000ULL:
                m = id & 0xFFF8000000ULL;
                k = 7;
                break;
            default:
                m = id & 0xFFFF000000ULL;
                k = 0;
                break;
            }
            if (m == p->id) {
                *type = i;
                *num = (id >> 24) & k;
                found = 1;
            }
            break;
        case 0xFF00000000ULL:
            if (p->id == 0xE000000000ULL) {
                m = id & 0xF000000000ULL;
                k = 0xF;
            } else if (p->id == 0xC000000000ULL) {
                m = id & 0xE000000000ULL;
                k = 0x1F;
            } else {
                m = id & m;
                k = 0;
            }
            if (m == p->id) {
                *type = i;
                *num = (id >> 32) & k;
                found = 1;
            }
            break;
        }
        p++;
    }
    return found;
}
