/*
 * fslibhit.h: declarations of fslibhit.c. The image does not name the header; its name is derived from
 * the source file's.
 */
#ifndef FSLIBHIT_H
#define FSLIBHIT_H

#include "sce/libvu0.h"

struct __fshit_line_st {
    float P[4];
    float V[4];
};

struct __fshit_polygon_st {
    float P1[4];
    float P2[4];
    float P3[4];
    float V12[4];
    float V13[4];
    float N[4];
};

struct __fshit_sphere_st {
    float P[4];
    float R;
};

struct __fshit_cylinder_st {
    sceVu0FVECTOR P;
    sceVu0FVECTOR N;
    float H;
    float R;
};

struct __fshit_ycylinder_st {
    float P[4];
    float H;
    float R;
};

struct __fshit_capsule_st {
    float P1[4];
    float P2[4];
    float R;
};

struct __fshit_hit_line_st {
    float t1;
    float t2;
};

struct __fshit_hit_sphere_st {
    float N[4];
    float depth;
};

struct __fshit_hit_cylinder_st {
    float N[4];
    float depth;
};

struct __fshit_hit_ycylinder_st {
    float N[4];
    float depth;
};

struct __fshit_hit_capsule_st {
    float N[4];
    float depth;
};

int fsHit_GetHitPolygonLine(struct __fshit_polygon_st *pPo, struct __fshit_line_st *pL,
                            struct __fshit_hit_line_st *pHL);

#endif /* FSLIBHIT_H */
