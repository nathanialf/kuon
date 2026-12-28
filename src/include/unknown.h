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
void FUN_00147f90(int, int, int, int, int);
void FUN_001818d0(void);
void FUN_001aa5c0(int);
void FUN_001aa5e0(void);
void FUN_001aa640(int, int);

#endif
