/*
 * MiniGame.h
 *
 * The minigame mode: its loop, its status and the board's tables. The image does not name its headers: this one's name is
 * derived from the source it declares for (MiniGame.c).
 */
#ifndef SEIMEI_MINIGAME_H
#define SEIMEI_MINIGAME_H

#include "sce/libvu0.h"

#ifdef VERSION_JPN
#define SPRITE_NUM 82 /* derived name */
#define TEX_NUM 30    /* derived name */
#elif defined(VERSION_PAL)
#define SPRITE_NUM 116 /* derived name */
#define TEX_NUM 33     /* derived name */
#else
#define SPRITE_NUM 108 /* derived name */
#define TEX_NUM 33     /* derived name */
#endif

/* The minigame's models in MdlMng: the first of each kind.  Derived names. */
#define SHADOW_MDLMNG_TOP 0
#define BOARD_MDLMNG 48
#define PIECE_MDLMNG_TOP 161
#define MARKER_MDLMNG_TOP 191
#define DICE_MDLMNG_TOP 211
#define FAN_MDLMNG_TOP 213 /* the fans of the result */

#define PIECE_NUM 30        /* derived name */
#define PLAYER_PIECE_NUM 15 /* derived name */
#define DICE_NUM 2          /* derived name */
#define DICE_ALPHA_OFF 0.3f /* derived name: a die that is not chosen */

#define DEG2RAD(deg) (0.01745f * (float)(deg)) /* derived name */

/* MGPRCSTATUS.ctrlID.  Derived names. */
#define CTRL_MENU 0
#define CTRL_TMK 1
#define CTRL_SGH 2

typedef struct {
    unsigned char ctrlID;   /* 0 */
    unsigned char sgmodeID; /* 1 */
} MGPRCSTATUS;              /* derived name */

typedef struct {
    unsigned short id;       /* 0 */
    unsigned char draw_sw;   /* 2 */
    unsigned char before_sw; /* 3 */
    int pos_x;               /* 4 */
    int pos_y;               /* 8 */
    int width;               /* 12 */
    int height;              /* 16 */
    int bk_pos_x;            /* 20 */
    int bk_pos_y;            /* 24 */
    int bk_width;            /* 28 */
    int bk_height;           /* 32 */
    sceVu0IVECTOR col;       /* 48 */
    sceVu0IVECTOR anime_col; /* 64 */
    int tex_x;               /* 80 */
    int tex_y;               /* 84 */
    int tex_w;               /* 88 */
    int tex_h;               /* 92 */
    unsigned char alpha;     /* 96 */
} MG_SPRITE_INFO;            /* derived name */

typedef struct {
    MG_SPRITE_INFO a_sprite[SPRITE_NUM]; /* 0 */
} MG_SPRITE_DRAW;                        /* derived name */

typedef struct {
    float x;   /* 0 */
    float y;   /* 4 */
} MGSHADOWPOS; /* derived name */

typedef struct {
    unsigned char PieceNum;     /* 0 */
    unsigned char PieceID[16];  /* 1 */
    sceVu0FVECTOR PiecePos[16]; /* 32 */
    MGSHADOWPOS ShadowPos[16];  /* 288 */
} MGPIECETBL;                   /* derived name */

MGPRCSTATUS *GetMGPrcStatus(void);
MG_SPRITE_DRAW *GetSpriteDraw(void);
MGPIECETBL *GetPieceTable(void);
unsigned char *GetDiceNum(void);
void InitMiniGameData(void);
void ResetMiniGameData(void);
int MiniGameLoop(void);

/* MGSprite.c */
void DrawBackSprite(MG_SPRITE_DRAW *lpSprite);
void DrawSprite(MG_SPRITE_DRAW *lpSprite);

#ifndef VERSION_JPN
/* The messages MGInit.c looks up. */
extern unsigned short **gsHdOrderSerMsg;
extern unsigned short **gsHdPlayerName[2][2];
extern unsigned short **gsHdNowPlayerMsg[2][2];
extern unsigned short **gsOrderEndMsg[2][2];
extern unsigned short **gsOrderRetryMsg;
extern unsigned short **gsHelpTurnRestMsg;
extern unsigned short **gsScoreMsg[2][3];
extern unsigned short **gsReplayMsg[3];
extern unsigned short **gsGameEndMsg[3];
extern unsigned short **gsHelpKakunin;
extern unsigned short **gsHelpDiceCast;
extern unsigned short **gsHelpChoiKoma;
extern unsigned short **gsHelpChoiDice;
#endif

#endif /* SEIMEI_MINIGAME_H */
