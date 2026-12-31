/*
 * MGMsg.h
 *
 * The colours of a choice in the minigame's messages. The image does not name its headers: this
 * one is derived from the two colours being static in each of GameFunc.c, MGInit.c and
 * sgh/sghMsg.c, and in no other file.
 */
#ifndef SEIMEI_MGMSG_H
#define SEIMEI_MGMSG_H

#include "Font.h"

#ifdef VERSION_JPN
/* The messages.  Nothing fetches them: they are the text itself. */
static const char gsHdOrderSerMsg[] = "　　　　　先手・後手決め";
static char *gsHdPlayerName[2][2] = {
    {"あなた", "相手"},
    {"白", "黒"},
};
static char *gsHdNowPlayerMsg[2][2] = {
    {"　　　　　%sの番です", "　　　　　　%sの番です"},
    {"　　　　　　　%sの番です", "　　　　　　　%sの番です"},
};
static char *gsOrderEndMsg[2][2] = {
    {"　　　　あなたが先攻です", "　　　　あなたは後攻です"},
    {"　　　　　　先攻は白です", "　　　　　　先攻は黒です"},
};
static const char gsOrderRetryMsg[] = "出目が等しいのでもう一度";
static const char gsHelpTurnRestMsg[] = "残りの賽で動かせる駒がありません　②確認";
static char *gsScoreMsg[2][3] = {
    {"実戯戦績", " 　　%2d勝", " 　　%2d敗"},
    {"対戦戦績", "　白　　　%2d勝", "　黒　　　%2d勝"},
};
static char *gsReplayMsg[3] = {"再戦しますか？", " 　もう一度", "　メニューへ"};
static char *gsGameEndMsg[3] = {"メニュー画面にもどりますか？", "はい", "いいえ"};
static const char gsHelpKakunin[] = "　　　　　　　　　②確認";
static const char gsHelpDiceCast[] = "　　　　　　　②サイを振る";
static const char gsHelpChoiKoma[] = "　　　　　①コマ選択  　②決定";
static const char gsHelpChoiDice[] = "　　①サイ選択  　②決定　③コマ選択解除";
#endif
static const FONT_COLOR CL_CHOICE = {255, 153, 0, 128};
static const FONT_COLOR CL_UNCHOICE = {255, 255, 255, 48};

#endif /* SEIMEI_MGMSG_H */
