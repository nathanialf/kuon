#include "unknown.h"

void UpdateWorldMatrixNoAnim(Unknown006a1450 *obj, float (*matrix)[4])
{
    unsigned int i;
    Unknown0013c500Skeleton *skeleton = (Unknown0013c500Skeleton *)obj->model->header;
    Unknown0013c500Bone *bone = skeleton->bone;

    for (i = 0; i < skeleton->boneCount; i++, bone++) {
        if (bone->parent >= 0) {
            sceVu0MulMatrix(obj->world[i], obj->world[bone->parent], obj->local[i]);
        } else {
            sceVu0MulMatrix(obj->world[i], matrix, obj->local[i]);
        }
    }
}
