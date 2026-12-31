/*
 * EtcEvent.h (header name derived: the image names only EtcEvent.c)
 *
 * The event that fills a room with enemies that belong to no scene file.
 */
#ifndef SEIMEI_ETCEVENT_H
#define SEIMEI_ETCEVENT_H

#include "Ene.h"
#include "Model.h"
#include "util.h"

struct _ETC_EVENT_MNSG__ENE_EXT_GENE_DATA_ST {
    int state;
    struct _mdlmng *pMdlMng;
    ENECTRL *pEneCtrl;
    unsigned int ene_num;
    unsigned int counter;
    unsigned int dmy[3];
};

struct _ETC_EVENT_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    int DrawState;
    unsigned char **pEtcEventFileBuf;
    struct _ETC_EVENT_MNSG__ENE_EXT_GENE_DATA_ST EneExtGeneEventData;
};

extern struct _ETC_EVENT_MNG_ST g_EtcEventMng;

int EtcEventMng_EneExtGeneEvent_Start_Room(struct _ETC_EVENT_MNG_ST *pEtcEventMng);
int EtcEventMng_EneExtGeneEvent_Start_Corpse(struct _ETC_EVENT_MNG_ST *pEtcEventMng);
int EtcEventMng_EneExtGeneEvent_Update(struct _ETC_EVENT_MNG_ST *pEtcEventMng);
int EtcEventMng_EneExtGeneEvent_End(struct _ETC_EVENT_MNG_ST *pEtcEventMng);

#endif /* SEIMEI_ETCEVENT_H */
