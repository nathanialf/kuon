/*
 * fsmmoCalc.c (file name derived): the movie message's movements: place and colour at a time.
 * A source of its own: the base's symbol table lists the statics object by object, and those
 * of this code before those of fsmmo.c. The image has no debug record of this file: the functions
 * carry the image's names, the rest (file, types, members, parameters, macros) is derived.
 */

#include "fsmmoCalc.h"

/* one moment of a movement; the next one follows it */
typedef struct {
    unsigned int time;
    unsigned int reserve0;
    unsigned char isEnd;
    unsigned char prm;
    unsigned char reserve1[6];
    RECT rect;
} SCREEN_KEY;

typedef struct {
    unsigned int time;
    unsigned int reserve0;
    unsigned char isEnd;
    unsigned char prm;
    unsigned char reserve1[18];
    COLOR color;
} COLOR_KEY;

typedef float (*PRM_FUNC)(void *pKey, unsigned int time);

static float GetLinearPrm(void *pKey, unsigned int time);
static float GetEaseInPrm(void *pKey, unsigned int time);
static float GetEaseOutPrm(void *pKey, unsigned int time);
static float GetSlowEaseInPrm(void *pKey, unsigned int time);
static float GetSlowEaseOutPrm(void *pKey, unsigned int time);

static PRM_FUNC GetSplinePrm[] = {GetLinearPrm, GetEaseInPrm, GetEaseOutPrm, GetSlowEaseInPrm,
                                  GetSlowEaseOutPrm};

static void Calc_Screen(unsigned int time, SCREEN_KEY *pKey, VERTEX *pVertex, unsigned char align);

static COLOR CalcColor(void *lpKey, unsigned int time) /* derived name */
{
    COLOR_KEY *pKey = (COLOR_KEY *)lpKey;
    unsigned char c[4];
    PRM_FUNC pFunc = GetSplinePrm[pKey->prm];
    float prm;

    if (pFunc) {
        prm = pFunc(lpKey, time);
        c[0] = pKey[0].color.r + prm * ((float)pKey[1].color.r - (float)pKey[0].color.r);
        c[1] = pKey[0].color.g + prm * ((float)pKey[1].color.g - (float)pKey[0].color.g);
        c[2] = pKey[0].color.b + prm * ((float)pKey[1].color.b - (float)pKey[0].color.b);
        c[3] = pKey[0].color.a + prm * ((float)pKey[1].color.a - (float)pKey[0].color.a);
    }
    return *(COLOR *)c;
}

int fsmmo_Calc(unsigned int time, ENTRY *pEntry, VERTEX *pVertex)
{
    int i;
    unsigned int n;
    SCREEN_KEY *pKey;

    if (time < pEntry->startTime)
        return 0;
    time -= pEntry->startTime;
    for (i = 0; i < 2; i++) {
        if (pEntry->keyOffset[i]) {
            pKey = (SCREEN_KEY *)((char *)pEntry + pEntry->keyOffset[i]);
            pKey++;
            n = pEntry->keyNum[i] - 1;
            while (n) {
                if (time < pKey->time)
                    break;
                n--;
                pKey++;
            }
            if (n) {
                if (pKey[-1].isEnd == 1)
                    return 0;
                if (i == 0) {
                    Calc_Screen(time, pKey - 1, pVertex, pEntry->align);
                } else {
                    COLOR color = CalcColor(pKey - 1, time);

                    pVertex[0].color = pVertex[1].color = pVertex[2].color = pVertex[3].color =
                        color.a << 24 | color.r << 16 | color.g << 8 | color.b;
                }
            } else {
                return 0;
            }
        }
    }
    return 1;
}

static RECT CalcRect(void *lpKey, unsigned int time) /* derived name */
{
    SCREEN_KEY *pKey = (SCREEN_KEY *)lpKey;
    float v[4];
    PRM_FUNC pFunc = GetSplinePrm[pKey->prm];
    float prm;

    if (pFunc) {
        prm = pFunc(lpKey, time);
        v[0] = pKey[0].rect.x + prm * (pKey[1].rect.x - pKey[0].rect.x);
        v[1] = pKey[0].rect.y + prm * (pKey[1].rect.y - pKey[0].rect.y);
        v[2] = pKey[0].rect.w + prm * (pKey[1].rect.w - pKey[0].rect.w);
        v[3] = pKey[0].rect.h + prm * (pKey[1].rect.h - pKey[0].rect.h);
    }
    return *(RECT *)v;
}

static void AlignRect(float *r, unsigned char align) /* derived name */
{
    switch (align & 0xF) {
    default:
        r[0] -= r[2] / 2.0f;
        break;
    case 1:
        break;
    case 2:
        r[0] -= r[2];
        break;
    }
    switch ((align >> 4) & 0xF) {
    default:
        r[1] -= r[3] / 2.0f;
        break;
    case 1:
        break;
    case 2:
        r[1] -= r[3];
        break;
    }
}

static void Calc_Screen(unsigned int time, SCREEN_KEY *pKey, VERTEX *pVertex, unsigned char align)
{
    RECT src = CalcRect(pKey, time);
    float r[4] = {src.x, src.y, src.w, src.h};

    AlignRect(r, align);
    pVertex[0].z = pVertex[1].z = pVertex[2].z = pVertex[3].z = 0.0f;
    pVertex[0].rhw = pVertex[1].rhw = pVertex[2].rhw = pVertex[3].rhw = 1.0f;
    pVertex[0].x = pVertex[2].x = -0.5f + r[0];
    pVertex[1].x = pVertex[3].x = -0.5f + (r[0] + r[2]);
    pVertex[0].y = pVertex[1].y = -0.5f + r[1];
    pVertex[2].y = pVertex[3].y = -0.5f + (r[1] + r[3]);
}

/* how far the time is between a key and the next, 0 to 1 */
static float GetRate(void *pKey, unsigned int time) /* derived name */
{
    SCREEN_KEY *p = (SCREEN_KEY *)pKey;
    float length = p[1].time - p[0].time;
    float now = time - p[0].time;

    return now / length;
}

static float GetLinearPrm(void *pKey, unsigned int time)
{
    return GetRate(pKey, time);
}

static float GetEaseInPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * (2.0f - t);
    return t;
}

static float GetEaseOutPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * t;
    return t;
}

static float GetSlowEaseInPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * (t * (t - 3.0f) + 3.0f);
    return t;
}

static float GetSlowEaseOutPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * (t * t);
    return t;
}
