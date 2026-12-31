/*
 * Dizzy.h (header name derived: the image names only Dizzy.c)
 *
 * What the picture goes through when a character is dizzy: the filters that draw the last frame
 * over itself, and the end of the game.
 */
#ifndef SEIMEI_DIZZY_H
#define SEIMEI_DIZZY_H

/* The modes of a filter. */
#define DIZZY_FULL 1     /* derived name */
#define DIZZY_APPEAR 2   /* derived name: a circle around something that appears */
#define DIZZY_GAMEOVER 3 /* derived name */
#define DIZZY_LIGHT 4    /* derived name */

typedef struct {
    unsigned char Mode;
    unsigned char Flag;
    unsigned char Alpha;
    unsigned char Counter;
    float Rate;
    float Max;
    float Add;
    short PosX;
    short PosY;
    short HalfSizeW;
    short HalfSizeH;
    struct _mdlmng *lpMdlMng;
} DIZZY_FILTER_MNG; /* derived name */

int SetAppearEffect(float *Pos, float Size);
void UpdateAppearEffect(int Index, float *Pos, float Size);
void DeleteAppearEffect(int Index);
void InitDizzyFilter(void);
void SetDizzy(int Mode);
void SetLightDizzy(int Mode);
DIZZY_FILTER_MNG *SetDizzyFilter(unsigned char Mode, short PosX, short PosY, short SizeW,
                                 short SizeH);
void UpdateDizzyFilter(void);
void DrawDizzyFilter(void);
void DrawDizzyMask(void);
void InitDizzyWorm(void);
void SetGameOver(void);
void DrawGameOver(void);

/* Defined in other sources, declared here until their headers declare them. */
int Menu_TD_CallOrder(int msg_id, int flag, int check); /* menu/MenuTD.c */
void PlayBgmVagStm(int sceneNo, int id);                /* Sound/VagStm.c */
int CheckVagStmState(unsigned char track);
void StopVagStm(unsigned char track);
int FsFontGetSize(float *pWidth, float *pHeight, unsigned short *str,
                  unsigned short lastCode); /* fslib/lib/FsFont.c */
int FsFontSetScale(float x, float y);
int SND_SecRemoveMap(void);          /* Sound/Sec.c: Sound/Sec.h declares GameSt itself */
int FECard_Enable_Draw(int bEnable); /* FrontEnd/FrontEnd_Card.c */

#endif /* SEIMEI_DIZZY_H */
