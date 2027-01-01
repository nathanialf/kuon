/*
 * Main.h (header name derived: the image names only Main.c)
 *
 * The game's global state, and the flags that end a game.
 */
#pragma once

typedef struct {
    unsigned int SystemCounter;
    unsigned char ControlMode;
    unsigned char GameMode;
    unsigned char GameModePrev;
    unsigned char DebugMode;
    unsigned char StopMode;
    unsigned char sceneNo;
    unsigned char padport;
    unsigned char ShadowTest;
    unsigned char DepthTest;
    unsigned char ScriptMode;
    unsigned char DizzyTest;
    unsigned char Pause;
    unsigned char EnePause;
    unsigned char EnemyOff;
    unsigned char FadedTest;
    unsigned char PeepMask;
    unsigned char PlayerId;
    unsigned char PadVib;
    unsigned char KeyConfType;
    unsigned char EneSearchOff;
    unsigned char GameLevel;
    unsigned char StartEquip;
    unsigned char PenanceMode;
    unsigned char NineHitNum;
    unsigned char NegaPosi;
    unsigned char LoadStart;
    char Brightness;
    unsigned char GlareId;
    unsigned char MyAllAttack;
    unsigned char DebugMenuOn;
    unsigned char Sugoroku;
    unsigned char TutorialOff;
    float AmbRate;
    unsigned char ClearCount[3];
    unsigned char ExtraClear;
#if !defined(VERSION_JPN) && !defined(VERSION_KOR)
    unsigned char VoiceLanguage;
    unsigned char LastLanguage;
#ifdef VERSION_PAL
    unsigned char TextLanguage; /* derived name */
    unsigned char Pal50Hz;      /* derived name */
#else
    unsigned char unused[2];
#endif
#endif
} GAME_ST; /* derived name */

/* GameSt.VoiceLanguage (derived names) */
#define VOICE_JAPANESE 0
#define VOICE_ENGLISH 1

#ifdef VERSION_PAL
/* GameSt.TextLanguage (derived names) */
#define TEXT_ENGLISH 1
#define TEXT_FRENCH 2
#define TEXT_GERMAN 3
#endif

/* GameSt.GameMode */
#define GAME_MODE_GAME 0     /* derived name */
#define GAME_MODE_DRAMA 1    /* derived name */
#define GAME_MODE_MENU 2     /* derived name */
#define GAME_MODE_RIDDLE 3   /* derived name */
#define GAME_MODE_MINIGAME 4 /* derived name */

extern GAME_ST GameSt;

int main(int argc, char **argv);
unsigned int GetTime(void);
void ClearTime(void);
void SetKeyConfig(unsigned char Type);
void SetGoToTitleFlag(void);
int CheckGoToTitleFlag(void);
void SetGoToTitleFade(void);
void SetGoToEndingFlag(void);
int CheckGoToEndingFlag(void);
void SetGoToEndingFade(void);
