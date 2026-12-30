/* libvu0.a: the camera, light, screen and shadow matrices, one run of C between
   VU0 functions; the archive's member boundaries are not known. */
#include <libvu0.h>

void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd)
{
    sceVu0FMATRIX t;
    sceVu0FVECTOR xd;

    sceVu0UnitMatrix(t);
    sceVu0OuterProduct(xd, yd, zd);
    sceVu0Normalize(t[0], xd);
    sceVu0Normalize(t[2], zd);
    sceVu0OuterProduct(t[1], t[2], t[0]);
    sceVu0TransMatrix(t, t, p);
    sceVu0InversMatrix(m, t);
}

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)
{
    sceVu0FVECTOR t;

    sceVu0ScaleVector(t, l0, -1.0f);
    sceVu0Normalize(m[0], t);
    sceVu0ScaleVector(t, l1, -1.0f);
    sceVu0Normalize(m[1], t);
    sceVu0ScaleVector(t, l2, -1.0f);
    sceVu0Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2,
                            sceVu0FVECTOR a)
{
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}

void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
                            float zmin, float zmax, float nearz, float farz)
{
    sceVu0FMATRIX t;
    float p;
    float q;

    q = ((-zmax) * nearz + zmin * farz) / (-nearz + farz);
    p = ((farz * nearz) * (-zmin + zmax)) / (-nearz + farz);

    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    sceVu0UnitMatrix(t);
    t[0][0] = ax;
    t[1][1] = ay;
    t[2][2] = p;
    t[3][0] = cx;
    t[3][1] = cy;
    t[3][2] = q;
    sceVu0MulMatrix(m, t, m);
}

void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, int mode, float a, float b, float c)
{
    if (mode != 0) {
        float p0 = lp[0];
        float p1 = lp[1];
        float p2 = lp[2];
        float d;

        d = 1.0f - (a * p0 + b * p1 + c * p2);
        m[0][0] = a * p0 + d;
        m[1][0] = b * p0;
        m[2][0] = c * p0;
        m[3][0] = -p0;
        m[0][1] = a * p1;
        m[1][1] = b * p1 + d;
        m[2][1] = c * p1;
        m[3][1] = -p1;
        m[0][2] = a * p2;
        m[1][2] = b * p2;
        m[2][2] = c * p2 + d;
        m[3][2] = -p2;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - 1.0f;
    } else {
        float p0 = lp[0];
        float p1 = lp[1];
        float p2 = lp[2];
        float d = a * p0 + b * p1 + c * p2;
        float k = -1.0f / d;
        m[0][0] = k * (a * p0 - d);
        m[1][0] = k * (b * p0);
        m[2][0] = k * (c * p0);
        m[3][0] = k * (-p0);
        m[0][1] = k * (a * p1);
        m[1][1] = k * (b * p1 - d);
        m[2][1] = k * (c * p1);
        m[3][1] = k * (-p1);
        m[0][2] = k * (a * p2);
        m[1][2] = k * (b * p2);
        m[2][2] = k * (c * p2 - d);
        m[3][2] = k * (-p2);
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = k * (-d);
    }
}
