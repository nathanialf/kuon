/*
 * FrontEnd_Card.h (header name derived: the image names only FrontEnd_Card.c)
 *
 * The two cards of the screen's corner: what the attack buttons are equipped with.
 */
#pragma once

#include "sce/libvu0.h"
#include "Tex.h"

/* a value that fades between two limits */
struct FADEMNG_ST_ {
    float alpha;
    float alpha_min;
    float alpha_max;
    float alpha_spd;
    unsigned char state;
};

/* a card */
struct CARD_WINDOW_ST_ {
    sceVu0FVECTOR pos;
    unsigned short frame;
    unsigned short frame_phase;
    unsigned short state;
    unsigned short btn;
    TEX_MNG *pBaseTex;
    TEX_MNG *pFrontTex;
    TEX_MNG *pNextTex;
    short num;
    int card_id;
    int next_card_id;
    unsigned char dmy[26];
};

void FECard_Enable_Draw(int bEnable_);
int FECard_Initialize(void);
void FECard_Action(float dt_);
void FECard_Draw(void);
void FECard_StartVanish(unsigned short btn_);
void FECard_SetFade(unsigned char fade_, int bAppear_);
void FECard_CancelVanish(unsigned short btn_);
void FECard_CancelVannishAll(void);
