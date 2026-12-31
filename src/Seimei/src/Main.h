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
    unsigned char VoiceLanguage;
    unsigned char LastLanguage;
    unsigned char unused[2];
} GAME_ST; /* derived name */

extern GAME_ST GameSt;
extern int gTime;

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

/* The other sources' entry points main calls, whose headers are not in the tree yet. */
void DrawInit(void);                       /* Draw.c */
void DrawClearImage(void);                 /* Draw.c */
void DrawSetClearColor(int *col);          /* Draw.c */
void SetAllBindInfo(void);                 /* Binder.c */
void InitVagStm(void);                     /* VagStm.c */
void InitBloodStain(void);                 /* TexEffect.c */
int Menu_TD_Init(void);                    /* MenuTD.c */
int CsMngInitialize(void);                 /* ClothSimulator.c */
int CsMngInit(void);                       /* ClothSimulator.c */
void LoadTitleTexture(void);               /* Title.c */
void TitleLoop(int AfterClear);            /* Title.c */
void FreeTitleTexture(void);               /* Title.c */
int KnMenuMng_Initialize(void);            /* KuonMenu.c */
int KnMenuMng_Init(unsigned int menu_num); /* KuonMenu.c */
int SND_SecLoadCommon(void);               /* Sec.c, whose header declares GameSt itself */
