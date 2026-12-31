#include "EtcEvent.h"
#include "Anim.h"
#include "DrawOT.h"
#include "Ene.h"
#include "Memory.h"
#include "sce/libvu0.h"
#include "sce/stdlib.h"

struct _ETC_EVENT_MNG_ST g_EtcEventMng;
















































































































































































































int EtcEventMng_EneExtGeneEvent_Start_Room(struct _ETC_EVENT_MNG_ST *pEtcEventMng)
{
    struct _ETC_EVENT_MNSG__ENE_EXT_GENE_DATA_ST *pEventData = &pEtcEventMng->EneExtGeneEventData;
    int i;
    EtcEventMng_EneExtGeneEvent_End(pEtcEventMng);

    pEventData->state = 1;
    pEventData->ene_num = 30;
    pEventData->counter = 0;

    pEventData->pMdlMng = MemAlloc(sizeof(struct _mdlmng) * pEventData->ene_num);
    pEventData->pEneCtrl = MemAlloc(sizeof(ENECTRL) * pEventData->ene_num);
    for (i = 0; i < pEventData->ene_num; i++)
    {
        pEventData->pMdlMng[i].bUse = 0;
    }

    for (i = 0; i < pEventData->ene_num / 2; i++)
    {


        sceVu0FVECTOR size = {1.0f, 1.0f, 1.0f, 1.0f};
        sceVu0FVECTOR pos = {8.5f + 0.01f * (float)(rand() % 300), -1.3f,
                             7.5f + 0.01f * (float)(rand() % 300), 1.0f};
        sceVu0FVECTOR ang = {0.0f, 0.1f * (float)(rand() % 3600), 0.0f, 1.0f};
        EneAppear(16, 1, &pEventData->pMdlMng[i], pos, ang[1], size, 1, 0xFFFF, 0, &pEventData->pEneCtrl[i], NULL);
    }

    return 1;
}
int EtcEventMng_EneExtGeneEvent_Start_Corpse(struct _ETC_EVENT_MNG_ST *pEtcEventMng)
{
    struct _ETC_EVENT_MNSG__ENE_EXT_GENE_DATA_ST *pEventData = &pEtcEventMng->EneExtGeneEventData;
    int i;
    if (pEventData->state != 1) { return 0; }
    pEventData->state = 2;
    for (i = pEventData->ene_num / 2; i < pEventData->ene_num; i++)
    {


        sceVu0FVECTOR size = {1.0f, 1.0f, 1.0f, 1.0f};
        sceVu0FVECTOR pos2 = {9.7f, -1.3f, 10.8f, 1.0f};

        sceVu0FVECTOR ang = {0.0f, 0.1f * (float)(rand() % 3600), 0.0f, 1.0f};
        FreeMdlMng(&pEventData->pMdlMng[i]);
        EneAppear(16, 1, &pEventData->pMdlMng[i], pos2, ang[1], size, 1, 0xFFFF, 0, &pEventData->pEneCtrl[i], NULL);
    }

    return 1;
}

int EtcEventMng_EneExtGeneEvent_Update(struct _ETC_EVENT_MNG_ST *pEtcEventMng)
{
    struct _ETC_EVENT_MNSG__ENE_EXT_GENE_DATA_ST *pEventData = &pEtcEventMng->EneExtGeneEventData;
    unsigned int i;

    if (!pEventData->state) { return 0; }

    for (i = 0; i < pEventData->ene_num; i++)
    {
        struct _mdlmng *lpMdlMng = &pEventData->pMdlMng[i];
        if (lpMdlMng->bUse)
        {
            EnePlay(lpMdlMng);

            PlayMi3(lpMdlMng);

            SetDrawOTModel(lpMdlMng, lpMdlMng->Pos, lpMdlMng->Priority);
        } }
    pEventData->counter++;


    return 1;
}












int EtcEventMng_EneExtGeneEvent_End(struct _ETC_EVENT_MNG_ST *pEtcEventMng)
{
    int i;
    struct _ETC_EVENT_MNSG__ENE_EXT_GENE_DATA_ST *pEventData = &pEtcEventMng->EneExtGeneEventData;

    if (!pEventData->state) { return 1; }

    pEventData->state = 0;

    for (i = 0; i < pEventData->ene_num; i++)
    {
        FreeMdlMng(&pEventData->pMdlMng[i]);
    }
    MEM_FREE(pEventData->pMdlMng);
    MEM_FREE(pEventData->pEneCtrl);

    return 1;
}
