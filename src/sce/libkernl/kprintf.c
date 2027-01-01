/* libkernl.a(kprintf.o) */
#include <eekernel.h>
#include <libkernl_internal.h>

static int kputchar(int c)
{
    /* volatile: the EE's serial port status register */
    while (*(volatile unsigned int *)0x1000F130 & 0x8000) {}
    /* volatile: the serial port's transmit FIFO */
    *(volatile unsigned char *)0x1000F180 = c;
    return c;
}

typedef void (*PutcharFn)(int c); /* derived name */

/* deci2Putchar's line buffer and its fill count; kputs sends a full line. */
static int count = 0;

static char linebuf[128];

static void deci2Putchar(int c)
{
    int n;

    if (count >= 126) {
        count = 0;
        linebuf[127] = 0;
        kputs(linebuf);
    }
    n = count;
    if (c == '\n') {
        count = 0;
        linebuf[n] = c;
        linebuf[n + 1] = 0;
        kputs(linebuf);
    } else {
        count = n + 1;
        linebuf[n] = c;
    }
}

static void serialPutchar(int c)
{
    if (c == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(c);
    }
}

/* the character sink _printf writes through; scePrintf swaps in deci2Putchar */
static PutcharFn _putchar = serialPutchar;

static int ftoi(unsigned long long a)
{
    unsigned long long m = a;
    long long e;

    e = (long long)((m << 1) >> 53);
    e -= 1075;
    if (e < -53) {
        return 0;
    }
    if (e >= 13) {
        return 9999;
    }
    m = (m << 12) >> 12;
    m |= (unsigned long long)1 << 52;
    if (e < 0) {
        int s;

        e = -e;
        s = e - 2;
        m >>= s;
        if ((m & 3) == 3) {
            m = (m >> 2) + 1;
        } else {
            m >>= 2;
        }
    } else {
        m <<= e;
    }
    return (int)m;
}

static void printfloat(double v)
{
    double zero = 0.0;
    int e = 0;
    int n;

    if (v < zero) {
        v = zero - v;
        _putchar('-');
    }
    if (v < 0.1) {
        while (v < 0.1) {
            v *= 10.0;
            e--;
        }
    } else if (v >= 1.0) {
        while (v >= 1.0) {
            v /= 10.0;
            e++;
        }
    }
    v *= 1000000.0;
    n = ftoi(v);
    kprintf("0.%d", n);
    if (e >= 0) {
        kprintf("e+%d", e);
    } else {
        kprintf("e%d", e);
    }
}

void _printf(char *fmt, char *ap)
{
    char buf[32];
    char *s;
    char *p;
    char *pad;
    char *t;
    char *q;
    char c;
    int sz;
    int n;
    int m;
    long long val;
    unsigned long long uval;
    unsigned long long d;
    float f;
    int eie;

    eie = DIntr();
    s = fmt;
    while (*s) {
        c = *s;
        pad = 0;
        sz = 0;
        if (c == '%') {
            p = s + 1;
        next:
            s = p;
            switch (*s) {
            case '0':
                n = p[1] - '0';
                m = p[2];
                if ((unsigned char)n < 10) {
                    if ((unsigned int)(m - '0') < 10) {
                        n = n * 10 + (m - '0');
                        if (n >= 32) {
                            n = 31;
                        }
                        s = p + 2;
                    } else {
                        s = p + 1;
                    }
                    pad = &buf[31 - n];
                    if (n > 0) {
                        p = s + 1;
                    fill:
                        buf[31 - n] = '0';
                        n--;
                        if (n > 0) {
                            goto fill;
                        }
                        goto next;
                    }
                    p = s + 1;
                    goto next;
                }
                p++;
                goto next;
            case 'l':
                sz = 'l';
                p++;
                goto next;
            case 'h':
                sz = 'h';
                p++;
                goto next;
            case 'o':
                if (sz == 'l') {
                    ap += 8;
                    uval = *(unsigned long long *)(ap - 8);
                } else if (sz == 'h') {
                    ap += 8;
                    uval = *(unsigned short *)(ap - 8);
                } else {
                    ap += 8;
                    uval = *(unsigned int *)(ap - 8);
                }
                s = &buf[31];
                *s = 0;
                if (uval == 0) {
                    *--s = '0';
                    p++;
                } else {
                    p++;
                    do {
                        *--s = (uval & 7) + '0';
                        uval >>= 3;
                    } while (uval != 0);
                }
                if (pad != 0 && pad < s) {
                    s = pad;
                }
                while (*s) {
                    (*_putchar)(*s++);
                }
                break;
            case 'x':
                if (sz == 'l') {
                    ap += 8;
                    uval = *(unsigned long long *)(ap - 8);
                } else if (sz == 'h') {
                    ap += 8;
                    uval = *(unsigned short *)(ap - 8);
                } else {
                    ap += 8;
                    uval = *(unsigned int *)(ap - 8);
                }
                s = &buf[31];
                *s = 0;
                if (uval == 0) {
                    *--s = '0';
                    p++;
                } else {
                    p++;
                    do {
                        d = uval & 0xF;
                        if (d < 10) {
                            *--s = d + '0';
                        } else {
                            *--s = d + 'a' - 10;
                        }
                        uval >>= 4;
                    } while (uval != 0);
                }
                if (pad != 0 && pad < s) {
                    s = pad;
                }
                while (*s) {
                    (*_putchar)(*s++);
                }
                break;
            case 'd':
                if (sz == 'l') {
                    ap += 8;
                    val = *(long long *)(ap - 8);
                } else if (sz == 'h') {
                    ap += 8;
                    val = *(short *)(ap - 8);
                } else {
                    ap += 8;
                    val = *(int *)(ap - 8);
                }
                s = &buf[31];
                *s = 0;
                if (val == 0) {
                    *--s = '0';
                    p++;
                } else {
                    if (val < 0) {
                        val = -val;
                        (*_putchar)('-');
                    }
                    while (val != 0) {
                        *--s = val % 10 + '0';
                        val /= 10;
                    }
                    p++;
                }
                if (pad != 0 && pad < s) {
                    s = pad;
                }
                while (*s) {
                    (*_putchar)(*s++);
                }
                break;
            case 'u':
                if (sz == 'l') {
                    ap += 8;
                    uval = *(unsigned long long *)(ap - 8);
                } else if (sz == 'h') {
                    ap += 8;
                    uval = *(unsigned short *)(ap - 8);
                } else {
                    ap += 8;
                    uval = *(unsigned int *)(ap - 8);
                }
                s = &buf[31];
                *s = 0;
                if (uval == 0) {
                    *--s = '0';
                    p++;
                } else {
                    p++;
                    while (uval != 0) {
                        *--s = uval % 10 + '0';
                        uval /= 10;
                    }
                }
                if (pad != 0 && pad < s) {
                    s = pad;
                }
                while (*s) {
                    (*_putchar)(*s++);
                }
                break;
            case 'e':
            case 'f':
                ap += 8;
                f = *(double *)(ap - 8);
                if (f == 0.0f) {
                    (*_putchar)('0');
                } else {
                    printfloat(f);
                }
                goto skip;
            case 's':
                ap += 8;
                t = *(char **)(ap - 8);
                if (*t == 0) {
                    (*_putchar)('(');
                    (*_putchar)('n');
                    (*_putchar)('u');
                    (*_putchar)('l');
                    (*_putchar)('l');
                    (*_putchar)(')');
                } else {
                    q = t;
                    while (*q) {
                        (*_putchar)(*q);
                        q++;
                    }
                }
                goto skip;
            case 'c':
                ap += 8;
                val = *(char *)(ap - 8);
                (*_putchar)(val);
                goto skip;
            default:
                goto skip;
            }
        } else {
            p = s;
            (*_putchar)(c);
        skip:
            p++;
        }
        s = p;
    }
    if (eie) {
        EIntr();
    }
}

void kprintf(char *fmt, ...)
{
    void *va = (char *)__builtin_next_arg(fmt) - 56;
    _printf(fmt, va);
}

void scePrintf(char *fmt, ...)
{
    void *va = (char *)__builtin_next_arg(fmt) - 56;
    PutcharFn save = _putchar;

    _putchar = deci2Putchar;
    _printf(fmt, va);
    _putchar = save;
}
