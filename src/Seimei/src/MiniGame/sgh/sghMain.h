/*
 * sghMain.h
 *
 * The sugoroku game's main loop. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghMain.c).
 */
#ifndef SEIMEI_SGHMAIN_H
#define SEIMEI_SGHMAIN_H

#include "sce/libgraph.h"
#include "sce/libvu0.h"

/* Records and entry points of files whose headers are not in the tree yet. */
typedef struct {
    sceGsDBuff dbBuf;             /* 0 */
    sceVu0FVECTOR camPos;         /* 560 */
    sceVu0FVECTOR camAng;         /* 576 */
    sceVu0FVECTOR camPosB;        /* 592 */
    sceVu0FVECTOR camAngB;        /* 608 */
    sceVu0FMATRIX vsMat;          /* 624 */
    sceVu0FMATRIX wsMat;          /* 688 */
    sceVu0FMATRIX wvMat;          /* 752 */
    sceVu0FMATRIX lcMat;          /* 816 */
    sceVu0FMATRIX wcMat;          /* 880 */
    sceVu0FMATRIX csMat;          /* 944 */
    float scrDepth;               /* 1008 */
    unsigned int *sprBuf[2];      /* 1012 */
    int sprBufID;                 /* 1020 */
    unsigned int DMATag;          /* 1024 */
    int ctxt;                     /* 1028 */
    int dbBufID;                  /* 1032 */
    int oddeven;                  /* 1036 */
    unsigned int calcTime;        /* 1040 */
    unsigned int drawTime;        /* 1044 */
    unsigned int frameTime;       /* 1048 */
    float fov;                    /* 1052 */
    int TotalPolyNum;             /* 1056 */
    int TotalPrimNum;             /* 1060 */
    float WaterLevel;             /* 1064 */
    unsigned char DrawFlag;       /* 1068 */
    unsigned char DrawHitModel;   /* 1069 */
    unsigned char BlurMode;       /* 1070 */
    unsigned char BlurRate;       /* 1071 */
    unsigned char ProjectionType; /* 1072 */
    unsigned char unused[15];     /* 1073 */
    sceVu0FVECTOR PlaneParam;     /* 1088 */
    sceVu0FVECTOR FogParam;       /* 1104 */
    sceVu0FVECTOR FogParam16;     /* 1120 */
} DRAWMNG;                        /* derived name */

extern DRAWMNG *lpDrawMng; /* Draw.c */

typedef struct {
    unsigned int SystemCounter;  /* 0 */
    unsigned char ControlMode;   /* 4 */
    unsigned char GameMode;      /* 5 */
    unsigned char GameModePrev;  /* 6 */
    unsigned char DebugMode;     /* 7 */
    unsigned char StopMode;      /* 8 */
    unsigned char sceneNo;       /* 9 */
    unsigned char padport;       /* 10 */
    unsigned char ShadowTest;    /* 11 */
    unsigned char DepthTest;     /* 12 */
    unsigned char ScriptMode;    /* 13 */
    unsigned char DizzyTest;     /* 14 */
    unsigned char Pause;         /* 15 */
    unsigned char EnePause;      /* 16 */
    unsigned char EnemyOff;      /* 17 */
    unsigned char FadedTest;     /* 18 */
    unsigned char PeepMask;      /* 19 */
    unsigned char PlayerId;      /* 20 */
    unsigned char PadVib;        /* 21 */
    unsigned char KeyConfType;   /* 22 */
    unsigned char EneSearchOff;  /* 23 */
    unsigned char GameLevel;     /* 24 */
    unsigned char StartEquip;    /* 25 */
    unsigned char PenanceMode;   /* 26 */
    unsigned char NineHitNum;    /* 27 */
    unsigned char NegaPosi;      /* 28 */
    unsigned char LoadStart;     /* 29 */
    char Brightness;             /* 30 */
    unsigned char GlareId;       /* 31 */
    unsigned char MyAllAttack;   /* 32 */
    unsigned char DebugMenuOn;   /* 33 */
    unsigned char Sugoroku;      /* 34 */
    unsigned char TutorialOff;   /* 35 */
    float AmbRate;               /* 36 */
    unsigned char ClearCount[3]; /* 40 */
    unsigned char ExtraClear;    /* 43 */
    unsigned char VoiceLanguage; /* 44 */
    unsigned char LastLanguage;  /* 45 */
    unsigned char unused[2];     /* 46 */
} GAMEST;                        /* derived name */

extern GAMEST GameSt; /* Main.c */

unsigned int GetTime(void);                /* Main.c */
void ClearTime(void);                      /* Main.c */
void DrawSynch(void);                      /* Draw.c */
void DrawCalcView(void);                   /* Draw.c */
void DrawFrameFilter(void);                /* Filter.c */
void KickMdlPacket(void);                  /* Model.c */
void PlayGeneralVagStm(int id);            /* Sound/VagStm.c */
int CheckVagStmState(unsigned char track); /* Sound/VagStm.c */
int SND_Update(void);                      /* Sound/Snd.c */

int sghMainLoop(void);

#endif /* SEIMEI_SGHMAIN_H */
