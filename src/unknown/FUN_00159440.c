#include "unknown.h"

int FUN_00159440(Vector4 *triangle, Vector4 *line, float *out)
{
    float t;

    if (FUN_001596e0(&line[0], &line[1], &triangle[0], &triangle[3], &triangle[4], &t)) {
        if (out) {
            out[0] = t;
            out[1] = t;
        }
        return 1;
    }
    return 0;
}
