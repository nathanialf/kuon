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
    char pad259[17];
    signed char part[2][2];
    signed char previousPart[2][2];
    short partTimer[2];
    short partCount[2];
    char pad292[92];
    unsigned char kind;
    char pad385[8];
    unsigned char pad393;
    unsigned char dead;
    unsigned char hidden;
    char pad396[8];
    int effect;
    char pad408[20];
    unsigned char watched;
    unsigned char slot;
    char pad430[5];
    unsigned char pad435;
    char pad436[39];
    unsigned char captured;
};

typedef struct /* field names derived */ {
    int id;
    char pad4[8];
    unsigned char group;
} Unknown0013c500Node;

typedef struct /* field names derived */ {
    char pad0[56];
    Unknown0013c500Node *node;
} Unknown0013c500Header;

typedef struct /* field names derived */ {
    char pad0[10];
    unsigned short kind;
    char pad12[4];
    Unknown0013c500Header *header;
} Unknown0013c500Model;

struct Unknown006a1450 /* field names derived */ {
    unsigned char kind;
    char pad1[4];
    unsigned char fadeState;
    char pad6[3];
    unsigned char hasMatrix;
    char pad10[2];
    Unknown0013c500Model *model;
    char pad16[176];
    float matrix[4][4];
    char pad256[4];
    short motion;
    char pad262[26];
    int life;
    char pad292[28];
    Unknown0013c500Header *attached;
    char pad324[4];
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

typedef struct Unknown007851c0 Unknown007851c0;

struct Unknown007851c0 /* field names derived */ {
    unsigned char used;
    unsigned char allocated;
    unsigned short pad2;
    char *base;
    char *address;
    int size;
    Unknown007851c0 *previous;
    Unknown007851c0 *next;
    int tag;
};

typedef struct /* field names derived */ {
    void *data;
    char pad4[8];
    unsigned char fadeState;
    unsigned char fadeFrom;
    unsigned char fadeTo;
    char pad15[12289];
} Unknown00262070;

typedef struct /* field names derived */ {
    unsigned char dmaBuffer[256];
    unsigned char data[32];
    char pad288[84];
    unsigned char vibration;
    unsigned char vibrationLevel;
    char pad374[7];
    unsigned char actuatorFlags;
    char pad382[1];
    unsigned char lockRequest;
    unsigned char lockMode;
    char pad385[1];
    unsigned char vibrationForced;
    unsigned char enabled;
    char pad388[60];
} Unknown00782200;

typedef struct /* field names derived */ {
    int busy;
    int pad4;
    int pad8;
    int address;
} Unknown00784b90;

typedef struct /* field names derived */ {
    int pad0[6];
} Unknown00784cd0;

typedef struct /* field names derived */ {
    char channel[24][24];
    Unknown00784b90 bank[4];
    unsigned char voice[64][4];
    Unknown00784cd0 stream[5];
    char pad1016[20];
    unsigned short pad1036;
    unsigned short started;
} Unknown00784950;

typedef struct /* field names derived */ {
    void *key;
    int pad4;
    int pad8;
    int handle;
} Unknown008fa750;

extern void *D_00257b4c;
extern int D_00257f4c;
extern int D_00257f5c;
extern int D_00257f60;
extern Unknown00262070 D_00262070[64];
extern Unknown00262070 D_00322470;
extern short D_003254a4[];
extern char D_00425c50[];
extern void *D_006f5c90[4];
extern char D_006f5ca0[4][131072];
extern Unknown00782200 D_00782200[8];
extern void *D_007835b0[];
extern Unknown00784950 D_00784950;
extern Unknown007851c0 D_007851c0[2048];
extern int D_007931c0[5];
extern Unknown008fa750 D_008fa750[150];
extern char D_008fb0b0[6144];
extern char D_0096a1c0[10240];

int FUN_0014ab80(void *);
void *FUN_0013f230(void *, void *);
void FUN_0014af80(void *);
void FUN_001683e0(int);
void FUN_00193790(void);
void FUN_001a9010(void);
void FUN_001a90d0(int);
void FUN_001f9bd0(void);
void FUN_001f9c70(void);
void FUN_001f9d30(void);
void FUN_001f9dd0(void);

typedef struct /* field names derived */ {
    unsigned short width;
    unsigned short pad2;
    unsigned short height;
    unsigned short pad6;
} Unknown00228940;

typedef struct /* field names derived */ {
    int pad0;
    int loaded;
    char pad8[60];
    void *texture;
    char pad72[24];
    void *packet;
} Unknown0013f4a0;

extern int D_00257e9c;
extern Unknown00228940 D_00228940[];
extern void *D_007846e0[16];

float sqrtf(float);
void FUN_0013a380(void);
void FUN_0013a410(void);
void FUN_00180c20(int, char *, int, int, void (*)(void), int, int);
void FUN_001a9960(void);
int FUN_0012f3f0(Unknown006a1450 *, int, float);
int FUN_0014ad40(int, int, char *, char *);
int FUN_0014aff0(int, char *, char *);
int FUN_00147e80(int, int, int);
void FUN_0015d7e0(Unknown006a1450 *, int *);
void FUN_001348b0(void);
void FUN_001398c0(void);
void FUN_00152350(void);
void FUN_00153660(void);
int FUN_00168b20(int, int);
void FUN_00192f50(int, int);
void FUN_00193c80(void);
void FUN_001a8fe0(int);
void FUN_001a91b0(int);
void FUN_001ab7a0(int);
void FUN_001d76c0(int);

#endif
