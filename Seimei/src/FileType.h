/*
 * FileType.h (header name derived)
 *
 * What is done with a file once it is read (File.c). The image has the values alone; they are an enumeration's: the
 * Japanese release has no kind for the message files, and every kind behind it is one less there.
 */
#pragma once

enum _FILETYPE_EN { /* derived name, as its enumerators' */
                    FILETYPE_MDL_BND,
                    FILETYPE_CAMERA,
                    FILETYPE_MAP,
                    FILETYPE_FONT_CCM,
                    FILETYPE_FONT_TM2,
                    FILETYPE_MDL_LINK,
                    FILETYPE_TEX_LIST,
                    FILETYPE_GAME_TEX,
                    FILETYPE_MAP_TEX,
                    FILETYPE_ANI,
                    FILETYPE_HDL,
                    FILETYPE_SDL,
                    FILETYPE_12, /* no reader of this kind is known */
                    FILETYPE_RTA,
#ifndef VERSION_JPN
                    FILETYPE_MSG,
#endif
                    FILETYPE_MAP_ICON,
                    FILETYPE_MENU_BND,
                    FILETYPE_STAGE_TEX,
                    FILETYPE_SCRIPT,
                    FILETYPE_DEBUG_PARAM,
                    FILETYPE_MSG_TEX,
                    FILETYPE_DRAMA,
                    FILETYPE_SEC,
                    FILETYPE_ENE_PARAM,
                    FILETYPE_SQ,
                    FILETYPE_SCENE,
                    FILETYPE_26, /* the same */
                    FILETYPE_SFX_BND,
                    FILETYPE_28, /* the same */
                    FILETYPE_RIDDLE,
                    FILETYPE_30, /* the same */
                    FILETYPE_MIZ,
                    FILETYPE_MOVIE_MSG,
                    FILETYPE_RAND_SE,
};

/* Two more, far from the others. */
#define FILETYPE_MDL_BND_FIX 128 /* derived name: a model's file read into the caller's buffer */
#define FILETYPE_LOAD_TEX 129    /* derived name: the picture of the loading screen */
