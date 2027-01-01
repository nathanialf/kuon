#include "P019Thk.h"
#include "Sound/SndVoice.h"

static void P019ThkStay(struct _mdlmng *, ENECTRL *);
static unsigned int CheckP019AttackState(struct _mdlmng *, ENECTRL *);



























void P019ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P019ThkStay;
}






static void P019ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (CheckP019AttackState(lpEne, lpCtrl))
        return; }






static unsigned int CheckP019AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    ENECTRL *lpTargetCtrl;



    if (!lpEne->Target.lpMdl) { return 0; }

    else if (lpEne->Target.lpMdl->TeamNo != lpEne->TeamNo) {
        lpTargetCtrl = lpEne->Target.lpMdl->lpCtrlSt;
        if (!lpTargetCtrl->lpP019) {

            lpTargetCtrl->lpP019 = lpEne;
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);

            lpCtrl->lifecutscl = 10;


            SFX_Delete(lpCtrl->SfxHdl[0], 1);
            lpCtrl->SfxHdl[0] = -1;


            if (lpCtrl->SfxHdl[1] == -1) {
                lpCtrl->SfxHdl[1] = SFX_Create_OnAng_Attach(437, VW, V0, lpEne, 0, 0, 0);
            }

            if (lpCtrl->SeHdl[1] == SND_NO_VOICE) {
                lpCtrl->SeHdl[1] = SND_Play3D(2190, 100, 300, &lpEne->Pos, 30.0f);
            }
        }
    }

    return 0;
}
