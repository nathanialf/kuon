/*
 * Game.h (header name derived: the image names only Game.c)
 *
 * The game loop: starting a game, its data, and one frame of it.
 */
#pragma once

void InitGameData(void);
void InitGameDataAfterLoad(void);
void LoadGameTexture(void);
void ResetGameData(void);
int GameLoop(void);
void *GetGameTexList(void);

/* The other sources' entry points this file calls, whose headers are not in the tree yet. */
struct _mdlmng;
struct _ETC_EVENT_MNG_ST;
extern struct _ETC_EVENT_MNG_ST g_EtcEventMng;                                  /* EtcEvent.c */
int EtcEventMng_EneExtGeneEvent_Update(struct _ETC_EVENT_MNG_ST *pEtcEventMng); /* EtcEvent.c */
int EtcEventMng_EneExtGeneEvent_End(struct _ETC_EVENT_MNG_ST *pEtcEventMng);    /* EtcEvent.c */
void ResetDebug(void);                                                          /* Debug.c */
int CheckRiddleDrawModel(struct _mdlmng *lpMdlMng);                             /* Draw.c */
int CheckDramaDrawModel(struct _mdlmng *lpMdlMng);                              /* Draw.c */
void DrawCalcView(void);                                                        /* Draw.c */
void InitLightMat(void);                                                        /* Draw.c */
void DrawSynch(void);                                                           /* Draw.c */
int SetDrawOTModel(struct _mdlmng *lpMdlMng, float *WorldPos,
                   unsigned char Priority); /* DrawOT.c */
void DrawByOT(void);                        /* DrawOT.c */
void ClearDrawOT(void);                     /* DrawOT.c */
void DssInit(void);                         /* Dss.c */
void DamageProc(void);                      /* Damage.c */
void InitDamageMng(void);                   /* Damage.c */
void InitHitLine(void);                     /* Hmd.c */
void DrawDepthOfField(void);                /* DepthAlpha.c */
int CsMngDraw(void);                        /* ClothSimulator.c */
int CsMngUpdate(void);                      /* ClothSimulator.c */
void InitDizzyFilter(void);                 /* Dizzy.c */
void DrawDizzyFilter(void);                 /* Dizzy.c */
void DrawDizzyMask(void);                   /* Dizzy.c */
void DrawGameOver(void);                    /* Dizzy.c */
void InitDramaMng(void);                    /* Drama.c */
void PlayDrama(void);                       /* Drama.c */
int CheckDramaGameOver(void);               /* Drama.c */
int GetDramaFreeFlag(void);                 /* Drama.c */
void CheckDramaFreeFlag(void);              /* Drama.c */
void CheckFreeDramaData(void);              /* Drama.c */
void DrawPeepHole(void);                    /* Peep.c */
int FECard_Initialize(void);                /* FrontEnd_Card.c */
void FECard_Action(float dt_);              /* FrontEnd_Card.c */
void FECard_Draw(void);                     /* FrontEnd_Card.c */
void FECard_Enable_Draw(int bEnable_);      /* FrontEnd_Card.c */
void PlayRiddle(void);                      /* Riddle.c */
void CheckRiddleFree(void);                 /* Riddle.c */
void CheckFreeRiddleData(void);             /* Riddle.c */
void InitTextureScroll(void);               /* TexEffect.c */
void UpdateTextureScroll(void);             /* TexEffect.c */
int Menu_TD_Init(void);                     /* MenuTD.c */
int Menu_TD_Update(void);                   /* MenuTD.c */
int Menu_TD_Draw(void);                     /* MenuTD.c */
int KnMenuMng_Update(int call_check);       /* KuonMenu.c */
int KnMenuMng_Draw(void);                   /* KuonMenu.c */
int KnMenuMng_Crean(void);                  /* KuonMenu.c */
int Menu_TD_IsPlay(void);                   /* MenuTD.c */
void PlayEventFunc(void);                   /* Event.c */
