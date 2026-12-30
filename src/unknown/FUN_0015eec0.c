#include "unknown.h"

void FUN_0015eec0(Unknown006a1450 *obj, Unknown006b2e10Work *work)
{
    int i;
    Unknown0013c500Parameter *parameter = obj->model->parameter;

    if (!work->voice && obj->pad296 == 1) {
        for (i = 0; i < 2; i++) {
            if (parameter->voice[i] && FUN_00128e70() % 100 <= parameter->voiceChance[i]) {
                work->voice = parameter->voice[i];
                return;
            }
        }
        work->voice = -1;
    }
}
