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



#if defined(VERSION_KOR) || defined(VERSION_JPN)
    sprintf((char *)aFileName, "sound\\char\\c%03d.sec", id);
#else
    if (GameSt.VoiceLanguage == VOICE_JAPANESE)
        sprintf((char *)aFileName, "sound\\char\\c%03d.sec", id);
    else
        sprintf((char *)aFileName, "sound\\char\\c%03de.sec", id);
#endif




    SND_LoadSecFromFile(SE_KIND_2, (char *)aFileName);

    return 0;
}








int SND_SecLoadMap(int id)
{
    unsigned char aFileName[256];



#if defined(VERSION_KOR) || defined(VERSION_JPN)
    sprintf((char *)aFileName, "sound\\map\\s%04d.sec", id);
#else
    if (GameSt.VoiceLanguage == VOICE_JAPANESE)
        sprintf((char *)aFileName, "sound\\map\\s%04d.sec", id);
    else
        sprintf((char *)aFileName, "sound\\map\\s%04de.sec", id);
#endif




    SND_LoadSecFromFile(SE_KIND_3, (char *)aFileName);



#if defined(VERSION_KOR) || defined(VERSION_JPN)
    sprintf((char *)aFileName, "sound\\ene\\s%04d_e.sec", id);
#else
    if (GameSt.VoiceLanguage == VOICE_JAPANESE)
        sprintf((char *)aFileName, "sound\\ene\\s%04d_e.sec", id);
    else
        sprintf((char *)aFileName, "sound\\ene\\s%04d_ee.sec", id);
#endif




    SND_LoadSecFromFile(SE_KIND_4, (char *)aFileName);


    sprintf((char *)aFileName, "sound\\sqmidi\\sq%04d.bnd", id);

    SND_SqLoadSqFromFile((char *)aFileName);

    return 0;
}









int SND_SecLoadSpirit(int button, int id)
{
    int SeKind = button + SE_KIND_5;
    unsigned char aFileName[256];



#if defined(VERSION_KOR) || defined(VERSION_JPN)
    sprintf((char *)aFileName, "sound\\per\\p%03d.sec", id);
#else
    if (GameSt.VoiceLanguage == VOICE_JAPANESE)
        sprintf((char *)aFileName, "sound\\per\\p%03d.sec", id);
    else
        sprintf((char *)aFileName, "sound\\per\\p%03de.sec", id);
#endif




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









#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
void ChangeLanguageSound(void)
{

    if (GameSt.VoiceLanguage != GameSt.LastLanguage)
    {


        FreeAllMyEquipSound();
        SND_SecRemoveMap();
        SND_SecRemovePlayer();


        SND_SecLoadPlayer(GameSt.PlayerId + 1);
        SND_SecLoadMap(GameSt.sceneNo);
        ReadAllMyEquipSound();


        GameSt.LastLanguage = 255;
    } }







void RestartMapSe(void)
{
    CAM_INFO *lpCamInfo;
    CAM_PATH *lpCamPath;


    if (GameSt.LastLanguage == 255)
    {


        SND_SqPlay(HSYN_PORT_SQBGM, 0);
        SND_SqFadeStart(HSYN_PORT_SQBGM, SND_SQSONG_FADE_IN);
        SND_SqPlay(HSYN_PORT_SQBGM1, 1);
        SND_SqFadeStart(HSYN_PORT_SQBGM1, SND_SQSONG_FADE_IN);
        SND_SqPlay(HSYN_PORT_SQBGM2, 2);
        SND_SqFadeStart(HSYN_PORT_SQBGM2, SND_SQSONG_FADE_IN);
        SND_SqPlay(HSYN_PORT_SQBGM3, 3);
        SND_SqFadeStart(HSYN_PORT_SQBGM3, SND_SQSONG_FADE_IN);


        lpCamInfo = GetCamInfo();
        lpCamPath = GetCamPathData(lpCamInfo, lpCamInfo->nowIndex);
        SetCamReverb(lpCamPath);


        GameSt.LastLanguage = GameSt.VoiceLanguage;
    } }
#endif
