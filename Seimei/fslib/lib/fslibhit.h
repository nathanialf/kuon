/*
 * fslibhit.h: declarations of fslibhit.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef FSLIBHIT_H
#define FSLIBHIT_H

#include "sce/libvu0.h"

struct __fshit_line_st {
    sceVu0FVECTOR P;
    sceVu0FVECTOR V;
};

struct __fshit_polygon_st {
    sceVu0FVECTOR P1;
    sceVu0FVECTOR P2;
    sceVu0FVECTOR P3;
    sceVu0FVECTOR V12;
    sceVu0FVECTOR V13;
    sceVu0FVECTOR N;
};

struct __fshit_sphere_st {
    sceVu0FVECTOR P;
    float R;
};

struct __fshit_cylinder_st {
    sceVu0FVECTOR P;
    sceVu0FVECTOR N;
    float H;
    float R;
};

struct __fshit_ycylinder_st {
    sceVu0FVECTOR P;
    float H;
    float R;
};

struct __fshit_capsule_st {
    sceVu0FVECTOR P1;
    sceVu0FVECTOR P2;
    float R;
};

struct __fshit_hit_line_st {
    float t1;
    float t2;
};

struct __fshit_hit_sphere_st {
    sceVu0FVECTOR N;
    float depth;
};

struct __fshit_hit_cylinder_st {
    sceVu0FVECTOR N;
    float depth;
};

struct __fshit_hit_ycylinder_st {
    sceVu0FVECTOR N;
    float depth;
};

struct __fshit_hit_capsule_st {
    sceVu0FVECTOR N;
    float depth;
};

int fsHit_GetHitPolygonLine(struct __fshit_polygon_st *pPo, struct __fshit_line_st *pL,
                            struct __fshit_hit_line_st *pHL);

#endif /* FSLIBHIT_H */
