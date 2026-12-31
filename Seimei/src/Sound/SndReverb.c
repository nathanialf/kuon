#include "sce/libsdr.h"
#include "sce/stddef.h"
#include "sce/string.h"
#include "../../fslib/lib/fslibsdsynth.h"
#include "Snd.h"
#include "SndReverb.h"

typedef enum {
    REVERB_CMD_NONE,
    REVERB_CMD_TYPECHANGE,
    REVERB_CMD_VOLCHANGE
} REVERB_CMD; /* derived name */

typedef struct {
    unsigned char ucType;
    unsigned char ucVolume;
    unsigned char ucDelay;
    unsigned char ucFeedback;
    char cDmy[4];
} REVERB_STATUS; /* derived name */

typedef struct {
    REVERB_STATUS Current;
    REVERB_STATUS Next;
    REVERB_CMD Cmd;
} REVERB_MNG; /* derived name */

#define REVERB_IS_ID(id) ((id) >= 0 && (id) < FSSD_SYNTH_REVERB_MAX) /* derived name */

/* derived name */
#define REVERB_SET_STATUS(st, type, vol, delay, feedback)                                          \
    {                                                                                              \
        (st).ucType = (type);                                                                      \
        (st).ucVolume = (vol);                                                                     \
        (st).ucDelay = (delay);                                                                    \
        (st).ucFeedback = (feedback);                                                              \
    }

/* moves cur one step toward next and counts the change; derived name */
#define REVERB_STEP(cur, next, count)                                                              \
    if ((cur) != (next)) {                                                                         \
        if ((cur) > (next))                                                                        \
            (cur)--;                                                                               \
        else                                                                                       \
            (cur)++;                                                                               \
        (count)++;                                                                                 \
    }

REVERB_MNG s_Mng;

static void _SetReverb(int iMode, signed short sDelay, signed short sFeedback,
                       signed short sVolume);











































void SND_SetReverbOff(void)
{
    _SetReverb(SD_REV_MODE_OFF, 0, 0, 0);
}
























































void SND_SetReverbStudioC(int iVol)
{
    _SetReverb(SD_REV_MODE_STUDIO_C, 0, 0, iVol);
}


























































































static void _SetReverb(int iMode, signed short sDelay, signed short sFeedback, signed short sVolume)
{
    SND_CLAMP(sDelay, 0, 127)
    SND_CLAMP(sFeedback, 0, 127)
    SND_CLAMP(sVolume, 0, 127)

    REVERB_SET_STATUS(s_Mng.Next, iMode, sVolume, sDelay, sFeedback)
}

/* the reverb unit of one core, from the current state */
static void _AddReverb(int iCore) /* derived name */
{
    signed short sVol = s_Mng.Current.ucVolume * 129;

    g_pSndMng->rid[SND_REVERB_SECORE0 + iCore] =
        fssdsynthAddReverb(s_Mng.Current.ucType, sVol, sVol, s_Mng.Current.ucDelay,
                           s_Mng.Current.ucFeedback, sVol, sVol, iCore);
}

static void _ExecReverb(int iCore) /* derived name */
{
    if (REVERB_IS_ID(g_pSndMng->rid[SND_REVERB_SECORE0 + iCore]))
        fssdsynthSetReverb(g_pSndMng->rid[SND_REVERB_SECORE0 + iCore]);
}

static void _RemoveReverb(int iCore) /* derived name */
{
    if (REVERB_IS_ID(g_pSndMng->rid[SND_REVERB_SECORE0 + iCore])) {
        fssdsynthRemoveReverb(g_pSndMng->rid[SND_REVERB_SECORE0 + iCore]);
        g_pSndMng->rid[SND_REVERB_SECORE0 + iCore] = -1;
    }
}

static void _SetEffectVolume(int iVolume) /* derived name */
{
    int iParam;

    SND_CLAMP(iVolume, 0, 127)
    iParam = iVolume * 129;
    SND_CLAMP(iParam, 0, 16383)

    fssdsynthSetParam(SD_P_EVOLL | SD_CORE_1, iParam);
    fssdsynthSetParam(SD_P_EVOLR | SD_CORE_1, iParam);
}






























































void SND_ReverbProc(void)
{
    REVERB_STATUS *pCur = &s_Mng.Current;
    REVERB_STATUS *pNext = &s_Mng.Next;

    if (g_pSndMng == NULL)
        return;

    if (pCur->ucType != pNext->ucType) {

        if (pCur->ucVolume > 0) {
            pCur->ucVolume--;
            _SetEffectVolume(pCur->ucVolume);
        }
        else {
            memcpy(pCur, pNext, sizeof(REVERB_STATUS));
            pCur->ucVolume = 0;


            _RemoveReverb(1);




            _AddReverb(1);


            _ExecReverb(1);
        }

    } else {
        char volcheck = 0;
        char etccheck = 0;


        if (pCur->ucVolume != pNext->ucVolume) {
            if (pCur->ucVolume > pNext->ucVolume) {
                pCur->ucVolume--;
            } else {
                pCur->ucVolume++;
            }
            volcheck = 1;
        }

        REVERB_STEP(pCur->ucDelay, pNext->ucDelay, etccheck)

        REVERB_STEP(pCur->ucFeedback, pNext->ucFeedback, etccheck)


        if (etccheck > 0) {


            _AddReverb(1);
        }
        else if (volcheck) {
            _SetEffectVolume(pCur->ucVolume);
        }
    }
}







































void SND_InitReverb(void)
{
    int i;


    for (i = 0; i < SND_ARRAY_NUM(g_pSndMng->rid); i++) {
        g_pSndMng->rid[i] = -1;
    }


    _SetReverb(SD_REV_MODE_OFF, 0, 0, 0);


    _AddReverb(0);
    _AddReverb(1);

    _ExecReverb(0);
    _ExecReverb(1);

}

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists s_Mng as used before g_pSndMng, which only a last function that uses s_Mng
 * gives, and has the type SND_REVERB, which nothing left here has a variable of. Each of these has
 * the one use that lists it; the form of the uses and the name are derived, and what the function
 * did is not known.
 */
void SND_QuitReverb(SND_REVERB i) /* derived name */
{
    s_Mng.Current.ucVolume = i;
}
