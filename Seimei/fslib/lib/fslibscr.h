/*
 * fslibscr.h: declarations of fslibscr.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef FSLIBSCR_H
#define FSLIBSCR_H

/* a value: what it is, and its bits */
typedef struct {
    int kind;
    int val;
} SCR_VALUE; /* derived name */

/* a script function being run: its number, its arguments and its work */
typedef struct {
    int kind;
    SCR_VALUE arg[16];
    int wkL[7];
    float wkF[8];
} SCR_FIFO; /* derived name */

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

int fsScr_ScriptInit(unsigned char *pBuf, int size);
void fsScr_ScriptProc(void);
int fsScr_ScriptStart(unsigned int num);
void fsScr_SetPointerData(SCR_VALUE *Rp, int data);
void fsScr_SetPointerDataF(SCR_VALUE *Rp, float data);
void fsScr_SetGameVal(int id, void *addr);
void fsScr_SetScrFunc(int id, void (*func)());
void SCR_NoUse(SCR_FIFO *ss);
void SCR_Wait(SCR_FIFO *ss);
void SCR_CallScript(SCR_FIFO *ss);

#endif /* FSLIBSCR_H */
