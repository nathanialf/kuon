/* srcfile: the kernel's alarm calls on timer 3, linked at 0x80076000; the
   handlers run in user mode (usercall.s). The routine is linked into the image as bytes without symbols:
   its functions, variables, types and macros have derived names. */
#include "kpatch.h"

#define INTC_STAT ((volatile int *)0x1000F000)
#define INTC_TIMER3 0x1000
#define T3_COUNT ((volatile int *)0xB0001800)
#define T3_MODE ((volatile int *)0xB0001810)
#define T3_COMP ((volatile int *)0xB0001820)

#define ALARMS 64
#define USER_CODE ((void *)0x00082000) /* eenull */

typedef struct { /* field names derived */
    unsigned short target;
    unsigned short start;
    int id;
    void (*handler)(int id, unsigned short time, void *arg);
    void *arg;
    int gp;
} Alarm; /* derived name */

static void *GetEntryAddress(int num);
static int iSetAlarm(unsigned short time, void *handler, void *arg);
static int SetAlarm(unsigned short time, void *handler, void *arg);
static int ReleaseAlarm(int id);
static void SetCompare(int target);
static void AlarmHandler(void);
extern void CallHandler(void *, void *, int, int, void *);
extern void ReturnHandler(void);

static int alarm_num = 0;
static unsigned long used = 0; /* a bit an id */
static SyscallEntry SysEntry[6] = {{252, SetAlarm},     {254, SetAlarm},     {253, ReleaseAlarm},
                                   {255, ReleaseAlarm}, {300, AlarmHandler}, {8, ReturnHandler}};
static Alarm alarms[ALARMS]; /* soonest first */

static void *GetEntryAddress(int num)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        if (num == SysEntry[i].num) {
            return SysEntry[i].func;
        }
    }
    return 0;
}

/* a count after now */
static int after(int now, int count)
{
    if (count < now) {
        return count | 0x10000;
    }
    return count;
}

static int insert(int now, int target)
{
    int i;
    int j;

    for (i = 0; i < alarm_num; i++) {
        if (target < after(now, alarms[i].target)) {
            for (j = alarm_num - 1; j >= i; j--) {
                alarms[j + 1] = alarms[j];
            }
            break;
        }
    }
    return i;
}

static inline int alloc_id(void)
{
    int i;

    for (i = 0; i < ALARMS; i++) {
        if (((used >> i) & 1) == 0) {
            used |= 1L << i;
            return i;
        }
    }
    return -1;
}

static int iSetAlarm(unsigned short time, void *handler, void *arg)
{
    int now;
    int target;
    int id;
    int i;
    int gp;

    target = time;
    now = *T3_COUNT;
    target += now;
    if (alarm_num >= ALARMS) {
        return -1;
    }
    id = alloc_id();
    if (id < 0) {
        return id;
    }
    __asm__ __volatile__("move %0, $28" : "=r"(gp));
    i = insert(now, target);
    alarms[i].target = target;
    alarms[i].start = now;
    alarms[i].id = id;
    alarms[i].handler = handler;
    alarms[i].arg = arg;
    alarms[i].gp = gp;
    alarm_num++;
    SetCompare(alarms[0].target);
    return alarms[i].id;
}

static int ReleaseAlarm(int id)
{
    int ret;
    int i;
    int j;
    int start;

    ret = -1;
    if (alarm_num > 0) {
        for (i = 0; i < alarm_num; i++) {
            if (id == alarms[i].id) {
                if (alarms[i].target == *T3_COMP && (*INTC_STAT & INTC_TIMER3)) {
                    return -1;
                }
                start = alarms[i].start;
                for (j = i; j < alarm_num - 1; j++) {
                    alarms[j] = alarms[j + 1];
                }
                alarm_num--;
                used &= ~(1L << id);
                if (i == 0) {
                    SetCompare(alarms[0].target);
                }
                if (alarm_num == 0) {
                    *T3_MODE = 0x83;
                }
                ret = after(start, *T3_COUNT) - start;
                break;
            }
        }
    }
    __asm__ __volatile__("sync");
    return ret;
}

static int SetAlarm(unsigned short time, void *handler, void *arg)
{
    int ret;

    ret = iSetAlarm(time, handler, arg);
    __asm__ __volatile__("sync");
    return ret;
}

static void SetCompare(int target)
{
    *T3_COMP = target;
    __asm__ __volatile__("sync");
    *T3_MODE = 0x583;
}

static void AlarmHandler(void)
{
    Alarm a;
    int i;
    int gp;

    for (i = 0; i < alarm_num; i++) {
        if (alarms[0].target != alarms[i].target) {
            SetCompare(alarms[i].target);
            break;
        }
    }
    do {
        a = alarms[0];
        alarm_num--;
        for (i = 0; i < alarm_num; i++) {
            alarms[i] = alarms[i + 1];
        }
        __asm__ __volatile__("move %0, $28" : "=r"(gp));
        __asm__ __volatile__("move $28, %0" : : "r"(a.gp));
        used &= ~(1L << a.id);
        CallHandler(USER_CODE, a.handler, a.id, a.target, a.arg);
        __asm__ __volatile__("move $28, %0" : : "r"(gp));
    } while (alarm_num > 0 && a.target == alarms[0].target);
    if (alarm_num > 0) {
        SetCompare(alarms[0].target);
    } else {
        *T3_MODE = 0x483;
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}
