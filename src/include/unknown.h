#ifndef UNKNOWN_H
#define UNKNOWN_H

/* Declarations for functions and data that have no home yet. A name here is
   an address (FUN_<addr>, D_<addr>); a signature is what the callers and the
   body show. Each leaves this file when its source file is known. */

typedef struct /* field names derived */ {
    float x;
    float y;
    float z;
    float w;
} Vector4;

typedef struct /* field names derived */ {
    float value;
    int count;
    int kind;
} Unknown00262048;

typedef struct /* field names derived */ {
    short kind;
    short param;
    char pad4[6];
    char level[4];
} Unknown00132610Entry;

typedef struct /* field names derived */ {
    char pad0[96];
    Unknown00132610Entry *entry;
} Unknown00132610;

extern Unknown00262048 D_00262048;
extern Vector4 D_00262060;
extern int D_00257e88;
extern int D_00257ea8;
extern char D_00325b30[];

void FUN_00103070(void);
void FUN_001028a0(void);
void FUN_00102998(int);
int FUN_00147f90(int, int, int, ...);
void FUN_001818d0(void);
void FUN_001aa5c0(int);
void FUN_001aa5e0(void);
void FUN_001aa640(int, int);

typedef struct Unknown006a1450 Unknown006a1450;
typedef struct Unknown006a1450Work Unknown006a1450Work;

typedef struct /* field names derived */ {
    unsigned short id;
    unsigned short pad2;
    void *data;
    void *extra;
} Unknown0015e7a0Entry;

typedef struct /* field names derived */ {
    char pad0[12];
    unsigned int count;
    Unknown0015e7a0Entry entry[1];
} Unknown0015e7a0;

typedef struct /* field names derived */ {
    char pad0[136];
    unsigned char kind;
} Unknown00257f50;

typedef struct /* field names derived */ {
    int base;
    int current;
} Unknown00257b18;

typedef struct /* field names derived */ {
    char pad0[560];
    Vector4 eye;
    Vector4 target;
    Vector4 viewEye;
    Vector4 viewTarget;
    char pad624[408];
    int frame;
    char pad1036[16];
    float fov;
} Unknown00325640;

typedef struct /* field names derived */ {
    int frame;
    unsigned char pad4;
    unsigned char mode;
    unsigned char previousMode;
    char pad7[8];
    unsigned char paused;
    unsigned char forced;
    char pad17[3];
    unsigned char chapter;
    unsigned char room;
    unsigned char entry;
    char pad23[25];
} Unknown003a6410;

typedef struct /* field names derived */ {
    int port;
    int slot;
    int step;
    int phase;
    int pad16;
    int freeSize;
    int result;
} Unknown007821a0;

typedef struct /* field names derived */ {
    unsigned char active;
    char pad1[11];
    void *result;
} Unknown008fc8b0;

typedef void Unknown006a1450Handler(Unknown006a1450 *, Unknown006a1450Work *);

struct Unknown006a1450Work /* field names derived */ {
    Unknown006a1450Handler *update[32];
    Unknown006a1450Handler *react[32];
    unsigned char state;
    unsigned char pad257;
    unsigned char locked;
    char pad259[134];
    unsigned char pad393;
    char pad394[35];
    unsigned char slot;
    char pad430[5];
    unsigned char pad435;
};

struct Unknown006a1450 /* field names derived */ {
    unsigned char kind;
    char pad1[4];
    unsigned char fadeState;
    char pad6[3];
    unsigned char hasMatrix;
    char pad10[182];
    float matrix[4][4];
    char pad256[32];
    int life;
    char pad292[36];
    Unknown006a1450Work *work;
    float fadeSpeed;
    char pad336[112];
};

extern Unknown00325640 *D_00257b00;
extern Unknown00257b18 *D_00257b18;
extern void *D_00257e98;
extern int D_00257ea4;
extern int D_00257eac;
extern void *D_00257eb0;
extern int D_00257eb4;
extern int D_00257f24;
extern int D_00257f40;
extern Unknown00257f50 *D_00257f50;
extern unsigned char D_00257f54;
extern Vector4 D_003255f0;
extern char D_00783340[];
extern Unknown003a6410 D_003a6410;
extern Unknown006a1450 D_006a1450[770];
extern Unknown007821a0 D_007821a0;
extern Unknown008fc8b0 D_008fc8b0;

void FUN_001484c0(int, int, void *);
void *FUN_0013bd40(char *, void **, int, int);
void *FUN_0013f650(char *, void **, int, int);
int FUN_00138b80(char *, int, void **, int, int, int, int);
void FUN_00138090(void);
void FUN_00103e88(Vector4 *, Vector4 *);
void FUN_00103ed8(float (*)[4], float (*)[4]);
int FUN_001418a0(int, int, int, int);
int FUN_00147d60(int, int, int, int);
int FUN_00148c70(int, int, int, int, int, int, int, int);
void FUN_00157030(int);
int FUN_00181ca0(void);
int FUN_00181cb0(int);
int FUN_00181d80(char *, int, void **, int, int, int, int);
void FUN_00182050(void);
void FUN_001bba60(int);
void FUN_00205f10(int, int, void *);
void *FUN_00127be0(void *, int, unsigned int);

#endif
