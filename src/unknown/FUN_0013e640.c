#include "unknown.h"

void SetSpriteTexRegs(Unknown0013e640 *sprite, Unknown0013e640Tag texture, Unknown0013e640Tag clamp,
                      int width, int height)
{
    sprite->quad.texture = texture;
    sprite->quad.clamp = clamp;
    if (!sprite->perspective) {
        sprite->quad.coordinate[0].i[0] = 0;
        sprite->quad.coordinate[0].i[1] = 0;
        sprite->quad.coordinate[1].i[0] = width << 4;
        sprite->quad.coordinate[1].i[1] = 0;
        sprite->quad.coordinate[2].i[0] = 0;
        sprite->quad.coordinate[2].i[1] = height << 4;
        sprite->quad.coordinate[3].i[0] = width << 4;
        sprite->quad.coordinate[3].i[1] = height << 4;
    } else {
        sprite->quad.coordinate[0].f[0] = 0.0f;
        sprite->quad.coordinate[0].f[1] = 0.0f;
        sprite->quad.coordinate[0].f[2] = 1.0f;
        sprite->quad.coordinate[1].f[0] = 1.0f;
        sprite->quad.coordinate[1].f[1] = 0.0f;
        sprite->quad.coordinate[1].f[2] = 1.0f;
        sprite->quad.coordinate[2].f[0] = 0.0f;
        sprite->quad.coordinate[2].f[1] = 1.0f;
        sprite->quad.coordinate[2].f[2] = 1.0f;
        sprite->quad.coordinate[3].f[0] = 1.0f;
        sprite->quad.coordinate[3].f[1] = 1.0f;
        sprite->quad.coordinate[3].f[2] = 1.0f;
    }
}
