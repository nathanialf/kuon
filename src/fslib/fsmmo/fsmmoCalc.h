/*
 * fsmmoCalc.h (header name derived)
 *
 * An entry of the movie message's file, and where it stands at a time.
 * The function carries the image's name, the rest (types, members, parameters) is derived.
 */
#ifndef FSMMOCALC_H
#define FSMMOCALC_H

typedef struct {
    float x;
    float y;
    float w;
    float h;
} RECT;

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} COLOR;

typedef struct {
    float x;
    float y;
    float z;
    float rhw;
    unsigned int color;
    float u;
    float v;
} VERTEX;

typedef struct {
    unsigned short keyNum[2]; /* the screen's, the colour's */
    unsigned char type;
    unsigned char align;
    unsigned char reserve0[2];
    unsigned int keyOffset[2];
    unsigned int dataOffset;
    unsigned int startTime;
    unsigned char reserve1[8];

    union {
        unsigned int fontID;

        struct {
            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        } uv;
    } u;

    unsigned char reserve2[4];
    char isFixed;
    unsigned char reserve3[19];
} ENTRY;

int fsmmo_Calc(unsigned int time, ENTRY *pEntry, VERTEX *pVertex);

#endif
