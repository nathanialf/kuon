#include "unknown.h"

void InitGameData(void)
{
    SetObjFunc();
    InitLightMat();
    DssInit();
    InitDamageMng();
    InitPointLight();
    InitEneSave();
    InitDramaMng();
    SfxPostEffect_Initialize();
    InitHitLine();
    FUN_001a5390();
    FUN_0018de30();
}
