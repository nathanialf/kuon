#include "unknown.h"

void DrawModel(Unknown006a1450 *obj)
{
    unsigned char fog = D_00257b00->fog;

    if (fog && obj->model->shadow) {
        DrawHmdModel(obj, fog);
    } else {
        DrawVmdModel(obj);
    }
}
