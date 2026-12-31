#include "sce/stddef.h"
#include "sce/string.h"
#include "fslibscr.h"

#define SCR_MAX 32         /* derived name */
#define SCR_FIFO_MAX 12    /* derived name */
#define SCR_REG_MAX 128    /* derived name */
#define SCR_STATIC_MAX 512 /* derived name */
#define SCR_GVALUE_MAX 64  /* derived name */
#define SCR_FUNC_MAX 400   /* derived name */
#define SCR_IF_MAX 32      /* derived name */

#define SCR_FIFO_HOLD 0x8000 /* derived name */

/* a word of a script: an operation and a number, or a kind and what it is of (derived names) */
#define SCR_GET_OP(x) (((x) & 0xffff0000) >> 16)
#define SCR_GET_NUM(x) ((x) & 0xffff)
#define SCR_GET_KIND(x) ((x) & 0xff)
#define SCR_GET_SUB(x) (((x) & 0xffffff00) >> 8)
#define SCR_GET_TYPE(x) ((unsigned short)(((x) & 0xffff00) >> 8))

/* the script's own operations; those below are the numbers of functions (derived names) */
enum {
    SCR_OP_START = SCR_FUNC_MAX,
    SCR_OP_END,
    SCR_OP_IF,
    SCR_OP_BLOCK = 404,
    SCR_OP_BLOCK_END,
    SCR_OP_CALC,
    SCR_OP_JUMP,
    SCR_OP_DATA = 413
};

/* where a value is (derived names) */
enum {
    SCR_KIND_CONST,
    SCR_KIND_GAME,
    SCR_KIND_AUTO,
    SCR_KIND_STATIC,
    SCR_KIND_GAME_PTR = 17,
    SCR_KIND_AUTO_PTR,
    SCR_KIND_STATIC_PTR
};

/* what a value is (derived names) */
enum {
    SCR_TYPE_S8,
    SCR_TYPE_U8,
    SCR_TYPE_S16,
    SCR_TYPE_U16,
    SCR_TYPE_S32,
    SCR_TYPE_U32,
    SCR_TYPE_F32
};

/* the words between the values of a calculation (derived names) */
enum { SCR_CALC_MODE = 4, SCR_CALC_END = 255 };

/* a running script */
typedef struct {
    unsigned short on;
    char pad1[2];
    unsigned int *ScrNow;
    char pad2[4];
    SCR_FIFO fifo[SCR_FIFO_MAX];
    unsigned char Reg[SCR_REG_MAX];
} SCR_WORK; /* derived name */

static int ScrSize;
static unsigned char *SCRP;
static SCR_WORK *ScrWk;

static unsigned char ScrStaticMem[SCR_STATIC_MAX];
static SCR_WORK SCR[SCR_MAX];
static void *SCR_GValue[SCR_GVALUE_MAX];
static void (*ScriptFunc[SCR_FUNC_MAX])(SCR_FIFO *);

static int SettingScript(SCR_WORK *Sp);
static unsigned int *SCR_IfCheck(SCR_WORK *Sp, unsigned int *now);
static unsigned int *CalculateProc(SCR_WORK *Sp, unsigned int *now);
static void GetValueData(SCR_WORK *Sp, unsigned int *np, SCR_VALUE *rv);
static void GetGameValue(SCR_VALUE *rv, int nn, int dd);
static void GetStaticValue(SCR_VALUE *rv, int nn, int dd);
static void GetAutoValue(SCR_VALUE *rv, SCR_WORK *Sp, int nn, int dd);
static void SetGameValue(SCR_VALUE *rv, int nn, int dd);
static void SetStaticValue(SCR_VALUE *rv, int nn, int dd);
static void SetAutoPTRValue(SCR_VALUE *rv, int nn, int dd);
static void SetAutoValue(SCR_VALUE *rv, SCR_WORK *Sp, int nn, int dd);
static void InitGameValue(void);
static void InitScriptFunc(void);

/* runs the functions of a script; how many are left (derived name) */
static int ExecFifo(SCR_WORK *Sp)
{
    int i;
    int cnt = 0;

    for (i = 0; i < SCR_FIFO_MAX; i++) {
        if (Sp->fifo[i].kind == 0)
            continue;

        if (Sp->fifo[i].kind & SCR_FIFO_HOLD) {
            cnt++;
            continue;
        }

        if (ScriptFunc[Sp->fifo[i].kind])
            ScriptFunc[Sp->fifo[i].kind](&Sp->fifo[i]);
        cnt++;
    }

    return cnt;
}

/* the word after an operation (derived name) */
static unsigned int *NextScript(unsigned int *now)
{
    unsigned int op = SCR_GET_OP(*now);
    unsigned int num = SCR_GET_NUM(*now);

    now++;
    switch (op) {
    case SCR_OP_START:
    case SCR_OP_END:
    case SCR_OP_BLOCK:
    case SCR_OP_BLOCK_END:
    case SCR_OP_JUMP:
        break;
    case SCR_OP_IF:
        now += (num >> 8) * 5 + 1;
        break;
    case SCR_OP_CALC:
        now += num;
        break;
    case SCR_OP_DATA:
        now += num + 1;
        break;
    default:
        now += num * 2;
        break;
    }

    return now;
}

int fsScr_ScriptInit(unsigned char *pBuf, int size)
{
    SCR_WORK *Sp;

    if (pBuf == NULL || size <= 0)
        return 0;

    SCRP = pBuf;
    ScrSize = size;
    ScrWk = NULL;
    memset(ScrStaticMem, 0, sizeof(ScrStaticMem));
    memset(SCR, 0, sizeof(SCR));
    for (Sp = SCR; Sp < &SCR[SCR_MAX]; Sp++) {
        Sp->ScrNow = (unsigned int *)SCRP;
    }

    InitGameValue();

    InitScriptFunc();

    return 1;
}

void fsScr_ScriptProc(void)
{
    SCR_WORK *Sp;

    for (Sp = SCR; Sp < &SCR[SCR_MAX]; Sp++) {
        if (Sp->on) {
            ScrWk = Sp;

            do {
                if (ExecFifo(Sp))
                    break;
            } while (SettingScript(Sp));
        }
    }
}

/* a free script; none when script num is running already (derived name) */
static SCR_WORK *GetFreeScript(unsigned int num)
{
    SCR_WORK *p;
    SCR_WORK *Sp;

    for (p = SCR; p < &SCR[SCR_MAX]; p++) {
        if (p->on == num)
            return NULL;
    }
    for (Sp = SCR; Sp < &SCR[SCR_MAX]; Sp++) {
        if (Sp->on == 0)
            return Sp;
    }

    return Sp;
}

/* whether the script fsScr_ScriptStart numbered no still runs (derived name) */
static int IsScript(int no)
{
    no--;
    return SCR[no].on;
}

int fsScr_ScriptStart(unsigned int num)
{
    SCR_WORK *Sp;
    unsigned int nn;
    int i;

    Sp = GetFreeScript(num);
    if (Sp == NULL)
        return -1;

    Sp->on = num;
    Sp->ScrNow = (unsigned int *)SCRP;
    do {
        nn = SCR_GET_NUM(*Sp->ScrNow);
        if (SCR_GET_OP(*Sp->ScrNow) == SCR_OP_START && nn == num)
            goto found;
        Sp->ScrNow = NextScript(Sp->ScrNow);
    } while ((unsigned int)Sp->ScrNow - (unsigned int)SCRP < ScrSize);

    Sp->on = 0;
    return 0;

found:
    for (i = 0; i < SCR_FIFO_MAX; i++) {
        Sp->fifo[i].kind = 0;
    }
    return Sp - SCR + 1;
}

void fsScr_SetPointerData(SCR_VALUE *Rp, int data)
{
    SCR_VALUE Ri;
    int nn;
    int dd;

    Ri.val = data;
    dd = Rp->val;
    nn = Rp->kind >> 8;

    switch (SCR_GET_KIND(Rp->kind)) {
    case SCR_KIND_GAME_PTR:
        SetGameValue(&Ri, nn, dd);
        break;
    case SCR_KIND_AUTO_PTR:
        SetAutoPTRValue(&Ri, nn, dd);
        break;
    case SCR_KIND_STATIC_PTR:
        SetStaticValue(&Ri, nn, dd);
        break;
    }
}

void fsScr_SetPointerDataF(SCR_VALUE *Rp, float data)
{
    SCR_VALUE Ri;
    int nn;
    int dd;

    Ri.val = *(int *)&data;
    dd = Rp->val;
    nn = Rp->kind >> 8;

    switch (SCR_GET_KIND(Rp->kind)) {
    case SCR_KIND_GAME_PTR:
        SetGameValue(&Ri, nn, dd);
        break;
    case SCR_KIND_AUTO_PTR:
        SetAutoPTRValue(&Ri, nn, dd);
        break;
    case SCR_KIND_STATIC_PTR:
        SetStaticValue(&Ri, nn, dd);
        break;
    }
}

static void InitGameValue(void) /* derived name */
{
    int i;

    for (i = SCR_GVALUE_MAX - 1; i >= 0; i--)
        SCR_GValue[i] = NULL;
}

static void InitScriptFunc(void) /* derived name */
{
    int i;

    for (i = SCR_FUNC_MAX - 1; i >= 0; i--)
        ScriptFunc[i] = NULL;

    ScriptFunc[0] = SCR_NoUse;
    ScriptFunc[1] = SCR_Wait;
    ScriptFunc[2] = SCR_CallScript;
}

void fsScr_SetGameVal(int id, void *addr)
{
    SCR_GValue[id] = addr;
}

void fsScr_SetScrFunc(int id, void (*func)())
{
    ScriptFunc[id] = func;
}

/* the first unused place of a script's functions (derived name) */
static int GetFreeFifo(SCR_WORK *Sp)
{
    int i;

    for (i = 0; i < SCR_FIFO_MAX; i++) {
        if (Sp->fifo[i].kind == 0)
            return i;
    }

    return 0;
}

/* puts function id in a script's functions; the word after its arguments (derived name) */
static unsigned int *SetFifo(SCR_WORK *Sp, unsigned int *now)
{
    unsigned int id = SCR_GET_OP(*now);
    unsigned int num = SCR_GET_NUM(*now);
    int no = GetFreeFifo(Sp);
    unsigned int i;

    now++;
    Sp->fifo[no].kind = id;
    for (i = 0; i < num; i++) {
        GetValueData(Sp, now, &Sp->fifo[no].arg[i]);
        now += 2;
    }
    memset(Sp->fifo[no].wkL, 0, sizeof(Sp->fifo[no].wkL));
    memset(Sp->fifo[no].wkF, 0, sizeof(Sp->fifo[no].wkF));

    return now;
}

static int SettingScript(SCR_WORK *Sp)
{
    int blk;
    int loop;
    unsigned int *now;
    int ret;

    ret = 0;
    blk = 0;
    loop = 1;
    now = Sp->ScrNow;

    while (loop) {
        unsigned int num = SCR_GET_NUM(*now); /* derived name */

        switch (SCR_GET_OP(*now)) {
        case SCR_OP_START:
            now++;
            break;
        case SCR_OP_END:
            Sp->on = 0;
            loop = 0;
            break;
        case SCR_OP_BLOCK:
            blk = 1;
            now++;
            break;
        case SCR_OP_BLOCK_END:
            blk = 0;
            loop = 0;
            now++;
            break;
        case SCR_OP_IF:
            now = SCR_IfCheck(Sp, now);
            break;
        case SCR_OP_JUMP:
            now++;
            now += (short)num;
            break;
        case SCR_OP_CALC:
            now = CalculateProc(Sp, now);
            break;
        case SCR_OP_DATA:
            break;
        default:
            now = SetFifo(Sp, now);
            loop = blk;
            ret = 1;
            break;
        }
    }

    Sp->ScrNow = now;
    return ret;
}

static unsigned int *SCR_IfCheck(SCR_WORK *Sp, unsigned int *now)
{
    unsigned int i;
    unsigned int num;
    unsigned int tp;
    unsigned int ret;
    unsigned int com;
    unsigned int ok[SCR_IF_MAX];
    unsigned int nomach;
    SCR_VALUE arg1;
    SCR_VALUE arg2;
    float fa1;
    float fa2;

    num = (*now & 0xff00) >> 8;
    tp = *now & 0xff;
    now++;
    nomach = *now++;

    for (i = 0; i < num; i++) {
        GetValueData(Sp, now, &arg1);
        now += 2;
        com = *now++;
        GetValueData(Sp, now, &arg2);
        now += 2;

        if (arg1.kind == SCR_TYPE_F32 || arg2.kind == SCR_TYPE_F32) {
            fa1 = *(float *)&arg1.val;
            fa2 = *(float *)&arg2.val;
            switch (com) {
            case 0:
                ok[i] = fa1 == fa2;
                break;
            case 1:
                ok[i] = fa1 != fa2;
                break;
            case 2:
                ok[i] = fa1 > fa2;
                break;
            case 3:
                ok[i] = fa1 < fa2;
                break;
            case 4:
                ok[i] = fa1 >= fa2;
                break;
            case 5:
                ok[i] = fa1 <= fa2;
                break;
            }
        } else {
            switch (com) {
            case 0:
                ok[i] = arg1.val == arg2.val;
                break;
            case 1:
                ok[i] = arg1.val != arg2.val;
                break;
            case 2:
                ok[i] = arg1.val > arg2.val;
                break;
            case 3:
                ok[i] = arg1.val < arg2.val;
                break;
            case 4:
                ok[i] = arg1.val >= arg2.val;
                break;
            case 5:
                ok[i] = arg1.val <= arg2.val;
                break;
            }
        }
    }

    if (num == 1) {
        ret = ok[0];
    } else {
        ret = ok[0];
        if (tp == 0) {
            for (i = 1; i < num; i++)
                ret |= ok[i];
        } else {
            for (i = 1; i < num; i++)
                ret &= ok[i];
        }
    }

    if (ret == 0)
        return now + nomach;
    return now;
}

static unsigned int *CalculateProc(SCR_WORK *Sp, unsigned int *now)
{
    int nn;
    int dd;
    int loop;
    unsigned int mode;
    int result;
    int tt;
    int zzz;
    SCR_VALUE rv;
    SCR_VALUE wkv;
    float resF;
    SCR_VALUE dst; /* derived name */

    now++;
    dst.kind = now[0];
    dd = now[1];
    GetValueData(Sp, now, &rv);
    now += 2;

    mode = 255;
    loop = 1;
    tt = 0;
    zzz = rv.kind == SCR_TYPE_F32;

    result = 0;
    while (loop) {
        if (tt == 0) {
            GetValueData(Sp, now, &wkv);
            now += 2;
            if (zzz == 0) {
                switch (mode) {
                case 255:
                    result = wkv.val;
                    break;
                case 0:
                    result += wkv.val;
                    break;
                case 1:
                    result -= wkv.val;
                    break;
                case 2:
                    result *= wkv.val;
                    break;
                case 3:
                    result /= wkv.val;
                    break;
                case 4:
                    result %= wkv.val;
                    break;
                case 5:
                    result <<= wkv.val;
                    break;
                case 6:
                    result >>= wkv.val;
                    break;
                case 7:
                    result &= wkv.val;
                    break;
                case 8:
                    result |= wkv.val;
                    break;
                default:
                    result = 0;
                    break;
                }
            } else {
                switch (mode) {
                case 255:
                    resF = *(float *)&wkv.val;
                    break;
                case 0:
                    resF += *(float *)&wkv.val;
                    break;
                case 1:
                    resF -= *(float *)&wkv.val;
                    break;
                case 2:
                    resF *= *(float *)&wkv.val;
                    break;
                case 3:
                    resF /= *(float *)&wkv.val;
                    break;
                }
            }
            mode = 255;
        } else {
            switch (SCR_GET_KIND(*now)) {
            case SCR_CALC_END:
                now++;
                loop = 0;
                break;
            case SCR_CALC_MODE:
                mode = *now >> 8;
                now++;
                break;
            }
        }

        tt = !tt;
    }

    rv.val = zzz == 0 ? result : *(int *)&resF;

    nn = SCR_GET_SUB(dst.kind);
    switch (SCR_GET_KIND(dst.kind)) {
    case SCR_KIND_GAME:
        SetGameValue(&rv, nn, dd);
        break;
    case SCR_KIND_AUTO:
        SetAutoValue(&rv, Sp, nn, dd);
        break;
    case SCR_KIND_STATIC:
        SetStaticValue(&rv, nn, dd);
        break;
    }

    return now;
}

static void GetValueData(SCR_WORK *Sp, unsigned int *np, SCR_VALUE *rv)
{
    int mm;
    int nn;
    int dd;
    int gg;

    mm = SCR_GET_OP(np[0]);
    nn = SCR_GET_SUB(np[0]);
    dd = np[1];
    gg = np[0];

    switch (SCR_GET_KIND(gg)) {
    case SCR_KIND_GAME:
        GetGameValue(rv, nn, dd);
        break;
    case SCR_KIND_AUTO:
        GetAutoValue(rv, Sp, nn, dd);
        break;
    case SCR_KIND_STATIC:
        GetStaticValue(rv, nn, dd);
        break;
    case SCR_KIND_CONST:
        rv->kind = mm;
        rv->val = dd;
        break;
    case SCR_KIND_GAME_PTR:
    case SCR_KIND_AUTO_PTR:
    case SCR_KIND_STATIC_PTR:
        rv->kind = gg;
        rv->val = dd;
        break;
    }
}

static void GetGameValue(SCR_VALUE *rv, int nn, int dd)
{
    int sz = SCR_GET_TYPE(nn);
    unsigned char *cc = SCR_GValue[nn & 0xff];

    cc += dd;
    switch (sz) {
    case SCR_TYPE_S8:
        rv->val = *(signed char *)cc;
        break;
    case SCR_TYPE_U8:
        rv->val = *(unsigned char *)cc;
        break;
    case SCR_TYPE_S16:
        rv->val = *(signed short *)cc;
        break;
    case SCR_TYPE_U16:
        rv->val = *(unsigned short *)cc;
        break;
    case SCR_TYPE_S32:
        rv->val = *(int *)cc;
        break;
    case SCR_TYPE_U32:
        rv->val = *(unsigned int *)cc;
        break;
    case SCR_TYPE_F32:
        rv->val = *(int *)cc;
        break;
    }

    rv->kind = sz;
}

static void GetStaticValue(SCR_VALUE *rv, int nn, int dd)
{
    int sz = SCR_GET_TYPE(nn);
    unsigned char *cc = &ScrStaticMem[dd];

    switch (sz) {
    case SCR_TYPE_S8:
        rv->val = *(signed char *)cc;
        break;
    case SCR_TYPE_U8:
        rv->val = *(unsigned char *)cc;
        break;
    case SCR_TYPE_S16:
        rv->val = *(signed short *)cc;
        break;
    case SCR_TYPE_U16:
        rv->val = *(unsigned short *)cc;
        break;
    case SCR_TYPE_S32:
        rv->val = *(int *)cc;
        break;
    case SCR_TYPE_U32:
        rv->val = *(unsigned int *)cc;
        break;
    case SCR_TYPE_F32:
        rv->val = *(int *)cc;
        break;
    }

    rv->kind = sz;
}

static void GetAutoValue(SCR_VALUE *rv, SCR_WORK *Sp, int nn, int dd)
{
    int sz = SCR_GET_TYPE(nn);
    unsigned char *cc = (unsigned char *)Sp->Reg + dd;

    switch (sz) {
    case SCR_TYPE_S8:
        rv->val = *(signed char *)cc;
        break;
    case SCR_TYPE_U8:
        rv->val = *(unsigned char *)cc;
        break;
    case SCR_TYPE_S16:
        rv->val = *(signed short *)cc;
        break;
    case SCR_TYPE_U16:
        rv->val = *(unsigned short *)cc;
        break;
    case SCR_TYPE_S32:
        rv->val = *(int *)cc;
        break;
    case SCR_TYPE_U32:
        rv->val = *(unsigned int *)cc;
        break;
    case SCR_TYPE_F32:
        rv->val = *(int *)cc;
        break;
    }

    rv->kind = sz;
}

static void SetGameValue(SCR_VALUE *rv, int nn, int dd)
{
    unsigned char *cc = SCR_GValue[nn & 0xff];

    cc += dd;
    switch (SCR_GET_TYPE(nn)) {
    case SCR_TYPE_S8:
        *(signed char *)cc = rv->val;
        break;
    case SCR_TYPE_U8:
        *(unsigned char *)cc = rv->val;
        break;
    case SCR_TYPE_S16:
        *(signed short *)cc = rv->val;
        break;
    case SCR_TYPE_U16:
        *(unsigned short *)cc = rv->val;
        break;
    case SCR_TYPE_S32:
        *(int *)cc = rv->val;
        break;
    case SCR_TYPE_U32:
        *(unsigned int *)cc = rv->val;
        break;
    case SCR_TYPE_F32:
        *(int *)cc = rv->val;
        break;
    }
}

static void SetStaticValue(SCR_VALUE *rv, int nn, int dd)
{
    unsigned char *cc = &ScrStaticMem[dd];

    switch (SCR_GET_TYPE(nn)) {
    case SCR_TYPE_S8:
        *(signed char *)cc = rv->val;
        break;
    case SCR_TYPE_U8:
        *(unsigned char *)cc = rv->val;
        break;
    case SCR_TYPE_S16:
        *(signed short *)cc = rv->val;
        break;
    case SCR_TYPE_U16:
        *(unsigned short *)cc = rv->val;
        break;
    case SCR_TYPE_S32:
        *(int *)cc = rv->val;
        break;
    case SCR_TYPE_U32:
        *(unsigned int *)cc = rv->val;
        break;
    case SCR_TYPE_F32:
        *(int *)cc = rv->val;
        break;
    }
}

static void SetAutoPTRValue(SCR_VALUE *rv, int nn, int dd)
{
    unsigned char *cc = (unsigned char *)ScrWk->Reg + dd;

    switch (SCR_GET_TYPE(nn)) {
    case SCR_TYPE_S8:
        *(signed char *)cc = rv->val;
        break;
    case SCR_TYPE_U8:
        *(unsigned char *)cc = rv->val;
        break;
    case SCR_TYPE_S16:
        *(signed short *)cc = rv->val;
        break;
    case SCR_TYPE_U16:
        *(unsigned short *)cc = rv->val;
        break;
    case SCR_TYPE_S32:
        *(int *)cc = rv->val;
        break;
    case SCR_TYPE_U32:
        *(unsigned int *)cc = rv->val;
        break;
    case SCR_TYPE_F32:
        *(int *)cc = rv->val;
        break;
    }
}

static void SetAutoValue(SCR_VALUE *rv, SCR_WORK *Sp, int nn, int dd)
{
    unsigned char *cc = (unsigned char *)Sp->Reg + dd;

    switch (SCR_GET_TYPE(nn)) {
    case SCR_TYPE_S8:
        *(signed char *)cc = rv->val;
        break;
    case SCR_TYPE_U8:
        *(unsigned char *)cc = rv->val;
        break;
    case SCR_TYPE_S16:
        *(signed short *)cc = rv->val;
        break;
    case SCR_TYPE_U16:
        *(unsigned short *)cc = rv->val;
        break;
    case SCR_TYPE_S32:
        *(int *)cc = rv->val;
        break;
    case SCR_TYPE_U32:
        *(unsigned int *)cc = rv->val;
        break;
    case SCR_TYPE_F32:
        *(int *)cc = rv->val;
        break;
    }
}

void SCR_NoUse(SCR_FIFO *ss)
{
    ss->kind = 0;
}

void SCR_Wait(SCR_FIFO *ss)
{
    if (--ss->arg[0].val <= 0)
        ss->kind = 0;
}

void SCR_CallScript(SCR_FIFO *ss)
{
    if (ss->wkL[0] == 0) {
        ss->wkL[0] = 1;
        ss->wkL[1] = fsScr_ScriptStart(ss->arg[0].val);
        if (ss->arg[1].val == 1)
            ss->kind = 0;
        return;
    }
    if (!IsScript(ss->wkL[1]))
        ss->kind = 0;
}
