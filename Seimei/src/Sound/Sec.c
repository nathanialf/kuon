#include "sce/stdio.h"
#include "Camera.h"
#include "Main.h"
#include "My.h"
#include "Sec.h"
#include "Snd.h"
#include "SndSq.h"

















int SND_SecLoadCommon(void)
{

    SND_LoadSecFromFile(SE_KIND_0, "sound\\common.sec");
    SND_LoadSecFromFile(SE_KIND_1, "sound\\common2.sec");

    return 0;
}








int SND_SecLoadPlayer(int id)
{
    unsigned char aFileName[256];



    sprintf((char *)aFileName, "sound\\char\\c%03d.sec", id);




    SND_LoadSecFromFile(SE_KIND_2, (char *)aFileName);

    return 0;
}








int SND_SecLoadMap(int id)
{
    unsigned char aFileName[256];



    sprintf((char *)aFileName, "sound\\map\\s%04d.sec", id);




    SND_LoadSecFromFile(SE_KIND_3, (char *)aFileName);



    sprintf((char *)aFileName, "sound\\ene\\s%04d_e.sec", id);




    SND_LoadSecFromFile(SE_KIND_4, (char *)aFileName);


    sprintf((char *)aFileName, "sound\\sqmidi\\sq%04d.bnd", id);

    SND_SqLoadSqFromFile((char *)aFileName);

    return 0;
}









int SND_SecLoadSpirit(int button, int id)
{
    int SeKind = button + SE_KIND_5;
    unsigned char aFileName[256];



    sprintf((char *)aFileName, "sound\\per\\p%03d.sec", id);




    SND_LoadSecFromFile(SeKind, (char *)aFileName);

    return 0;
}






















int SND_SecRemovePlayer(void)
{

    SND_RemoveSec(SE_KIND_2);

    return 0;
}








int SND_SecRemoveMap(void)
{

    SND_SqRemove();


    SND_RemoveSec(SE_KIND_4);


    SND_RemoveSec(SE_KIND_3);

    return 0;
}









int SND_SecRemoveSpirit(int button)
{



    SND_RemoveSec(button + SE_KIND_5);

    return 0;
}









