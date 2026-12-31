/*
 * Param.h
 *
 * Declarations of Param.c. The image does not name its headers: this one's name is derived from
 * the source's.
 */
#ifndef SEIMEI_PARAM_H
#define SEIMEI_PARAM_H

typedef struct {
    unsigned int power;        /* 0 */
    unsigned char per;         /* 4 */
    unsigned char clingAt;     /* 5 */
    unsigned char pushAt;      /* 6 */
    unsigned char blowAt;      /* 7 */
    unsigned short ang;        /* 8 */
    unsigned short angCorrect; /* 10 */
    unsigned short area[2];    /* 12 */
    unsigned char finish;      /* 16 */
    unsigned char damageID;    /* 17 */
    unsigned short waitTime;   /* 18 */
    unsigned char pullAt;      /* 20 */
    unsigned char pauseAt;     /* 21 */
    unsigned char recover;     /* 22 */
    unsigned char fire;        /* 23 */
    unsigned char perframe;    /* 24 */
    unsigned char disnodamage; /* 25 */
    unsigned char blastAt;     /* 26 */
    unsigned char unused1[13]; /* 27 */
} ENEATTACKPARAM;              /* derived name */

typedef struct {
    unsigned short no;             /* 0 */
    unsigned short game_no;        /* 2 */
    unsigned int hp;               /* 4 */
    unsigned char revival;         /* 8 */
    unsigned char clingTarget;     /* 9 */
    unsigned char pushTarget;      /* 10 */
    unsigned char blowTarget;      /* 11 */
    unsigned char wanderType;      /* 12 */
    unsigned char thinkType;       /* 13 */
    unsigned char unionThink;      /* 14 */
    unsigned char searchType;      /* 15 */
    unsigned short searchArea[2];  /* 16 */
    unsigned short searchAng;      /* 20 */
    unsigned short hitR;           /* 22 */
    unsigned short hitH;           /* 24 */
    unsigned short angMoveCorrect; /* 26 */
    unsigned short angStayCorrect; /* 28 */
    unsigned char throughSearch;   /* 30 */
    unsigned char throughMove;     /* 31 */
    unsigned short scale;          /* 32 */
    unsigned char summonAnimType;  /* 34 */
    unsigned char useHeart;        /* 35 */
    unsigned short shadowSize;     /* 36 */
    unsigned char noDamageFlag;    /* 38 */
    unsigned char headId;          /* 39 */
    unsigned short shadowHigh;     /* 40 */
    unsigned short sfxId;          /* 42 */
    unsigned short lifecut;        /* 44 */
    unsigned char decoy;           /* 46 */
    unsigned char breakfollow;     /* 47 */
    unsigned char revival_rate;    /* 48 */
    unsigned char bite_rate;       /* 49 */
    unsigned short revival_time;   /* 50 */
    unsigned short bite_wait_time; /* 52 */
    unsigned short no_damage_time; /* 54 */
    unsigned short use_wait;       /* 56 */
    unsigned char item_rate[2];    /* 58 */
    unsigned int item_id[2];       /* 60 */
    unsigned char unused1[92];     /* 68 */
    ENEATTACKPARAM Attack[5];      /* 160 */
} ENEPARAM;                        /* derived name */

void ReadEneParam(void);
ENEPARAM *GetEneParam(int EneID, unsigned char TeamNo);

/* Defined in other sources, declared here until the headers of those sources declare them. */
unsigned int GetBindOffsetByIndex(void *lpBindHead, unsigned short Index);
void ReadBinderFile(char *filename, void **lplpBuf, int dataindex, int filetype);

#endif /* SEIMEI_PARAM_H */
