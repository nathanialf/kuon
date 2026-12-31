#ifndef UNKNOWN_H
#define UNKNOWN_H

#define NULL ((void *)0)

/* Declarations for functions and data that have no home yet. A name here is
   an address (FUN_<addr>, D_<addr>); a signature is what the callers and the
   body show. Each leaves this file when its source file is known. */

typedef struct /* field names derived */ {
    float x;
    float y;
    float z;
    float w;
} Vector4;

typedef struct /* field names derived */ {
    float value;
    int count;
    int kind;
} Unknown00262048;

typedef struct /* field names derived */ {
    short kind;
    short param;
    char pad4[6];
    char level[4];
} Unknown00132610Entry;

extern Unknown00262048 D_00262048;
extern Vector4 D_00262060;
extern int D_00257e88;
extern int D_00257ea8;
extern char D_00325b30[];

void sceDevVif1Reset(void);
void sceDevVu1Reset(void);
void sceDevVu1PutTBit(int);
int fssdCallRpc(int, int, int, ...);
int CdvdCheckAsyncBusy(void);
void SND_SetReverbStudioC(int);
void SND_SetReverbOff(void);
void SND_SqVolSetValue(int, int);

typedef struct Unknown006a1450 Unknown006a1450;
typedef struct Unknown006a1450Work Unknown006a1450Work;

typedef struct /* field names derived */ {
    unsigned short id;
    unsigned short pad2;
    void *data;
    void *extra;
} Unknown0015e7a0Entry;

typedef struct /* field names derived */ {
    char pad0[12];
    unsigned int count;
    Unknown0015e7a0Entry entry[1];
} Unknown0015e7a0;

typedef struct /* field names derived */ {
    char pad0[32];
    int part[8];
    char pad64[72];
    unsigned char kind;
} Unknown00257f50;

typedef struct /* field names derived */ {
    int base;
    int current;
} Unknown00257b18;

typedef struct /* field names derived */ {
    char pad0[256];
    unsigned char clearColor0[4];
    char pad260[236];
    unsigned char clearColor1[4];
    char pad500[60];
    Vector4 eye;
    Vector4 target;
    Vector4 viewEye;
    Vector4 viewTarget;
    float worldView[4][4];
    float worldScreen[4][4];
    char pad752[64];
    float viewScreen[4][4];
    float worldClip[4][4];
    float viewClip[4][4];
    char pad1008[24];
    int frame;
    int field;
    char pad1040[8];
    int time;
    float fov;
    char pad1056[13];
    unsigned char fog;
    char pad1070[18];
    Vector4 nearPlane;
} Unknown00325640;

typedef struct /* field names derived */ {
    int frame;
    char pad4[1];
    unsigned char mode;
    unsigned char previousMode;
    char pad7[2];
    unsigned char room;
    unsigned char port;
    unsigned char pad11;
    unsigned char pad12;
    char pad13[2];
    unsigned char paused;
    unsigned char forced;
    char pad17[3];
    unsigned char chapter;
    unsigned char vibration;
    unsigned char entry;
    char pad23[1];
    unsigned char pad24;
    char pad25[11];
    float pad36;
    char pad40[4];
    unsigned char pad44;
    unsigned char pad45;
    char pad46[2];
} Unknown003a6410;

typedef struct /* field names derived */ {
    int pad0[4];
    int pad16[4];
    int port;
    int slot;
    int request;
    int step;
    int retry;
    int freeSize;
    int result;
    int phase;
    char *path;
    int pad68;
    int size;
    int mode;
    char *names;
    void *writeData;
    void *readData;
} Unknown00782180;

typedef struct /* field names derived */ {
    unsigned char active;
    char pad1[11];
    void *result;
} Unknown008fc8b0;

typedef void Unknown006a1450Handler(Unknown006a1450 *, Unknown006a1450Work *);

struct Unknown006a1450Work /* field names derived */ {
    Unknown006a1450Handler *update[32];
    Unknown006a1450Handler *react[32];
    unsigned char state;
    unsigned char pad257;
    unsigned char locked;
    char pad259[13];
    unsigned char *pad;
    signed char stick[2][2];
    signed char previousStick[2][2];
    short stickTimer[2];
    short stickCount[2];
    char pad292[92];
    char pad384[9];
    unsigned char pad393;
    unsigned char dead;
    unsigned char hidden;
    char pad396[1];
    unsigned char pad397;
    char pad398[1];
    unsigned char released;
    unsigned char slowed;
    char pad401[3];
    int effect;
    int sound;
    int savedLife;
    char pad416[12];
    unsigned char watched;
    unsigned char slot;
    char pad430[5];
    unsigned char pad435;
    int pad436;
    char pad440[4];
    int voice;
};

typedef struct /* field names derived */ {
    char pad0[272];
    void (*damage)(Unknown006a1450 *, void *, int);
    char pad276[108];
    unsigned char kind;
    char pad385[15];
    void (*draw)(Unknown006a1450 *, void *);
    void (*drawShadow)(Unknown006a1450 *, void *);
    char pad408[67];
    unsigned char captured;
    char pad476[18];
    short timer;
    char pad496[3];
    unsigned char pad499;
    char pad500[84];
    unsigned char pad584;
    char pad585[1];
    unsigned char pad586;
    unsigned char pad587;
    unsigned char pad588;
    char pad589[11];
    int voice;
} Unknown006b2e10Work;

typedef struct /* field names derived */ {
    int id;
    char pad4[8];
    unsigned char group;
} Unknown0013c500Node;

typedef struct /* field names derived */ {
    char pad0[56];
    Unknown0013c500Node *node;
} Unknown0013c500Header;

typedef struct /* field names derived */ {
    char pad0[52];
    short parent;
    char pad54[42];
} Unknown0013c500Bone;

typedef struct /* field names derived */ {
    char pad0[16];
    short boneCount;
    char pad18[10];
    Unknown0013c500Bone *bone;
} Unknown0013c500Skeleton;

typedef struct /* field names derived */ {
    char pad0[24];
    unsigned short height;
    char pad26[32];
    unsigned char voiceChance[2];
    int voice[2];
} Unknown0013c500Parameter;

typedef struct /* field names derived */ {
    char pad0[10];
    unsigned short kind;
    char pad12[4];
    Unknown0013c500Header *header;
    char pad20[4];
    void *shadow;
    char pad28[44];
    void *pad72;
    Unknown0013c500Parameter *parameter;
} Unknown0013c500Model;

struct Unknown006a1450 /* field names derived */ {
    unsigned char kind;
    char pad1[1];
    unsigned char visible;
    unsigned char pad3;
    char pad4[1];
    unsigned char fadeState;
    char pad6[3];
    unsigned char hasMatrix;
    char pad10[2];
    Unknown0013c500Model *model;
    float (*world)[4][4];
    void *pad20;
    float (*local)[4][4];
    char pad28[4];
    Vector4 position;
    Vector4 rotation;
    Vector4 scale;
    char pad80[112];
    float matrix[4][4];
    void *animation;
    short motion;
    char pad262[6];
    float alpha;
    float radius;
    float height;
    char pad280[8];
    int life;
    char pad292[4];
    unsigned char pad296;
    char pad297[7];
    unsigned char pad304;
    unsigned char hidden;
    unsigned char locked;
    unsigned char pad307;
    int pad308;
    Unknown006a1450 *pad312;
    char pad316[4];
    Unknown0013c500Header *attached;
    char pad324[4];
    Unknown006a1450Work *work;
    float fadeSpeed;
    char pad336[44];
    void *item;
    char pad384[12];
    void *pad396;
    unsigned char room;
    char pad401[7];
    float targetAngle;
    float targetDistance;
    char pad416[20];
    Unknown006a1450 *target;
    int lastLife;
    char pad444[4];
};

extern Unknown00325640 *D_00257b00;
extern Unknown00257b18 *D_00257b18;
extern void *D_00257e98;
extern int D_00257ea4;
extern int D_00257eac;
extern void *D_00257eb0;
extern int D_00257eb4;
extern int D_00257f24;
extern int D_00257f40;
extern Unknown00257f50 *D_00257f50;
extern unsigned char D_00257f54;
extern Vector4 D_003255f0;
extern char D_00783340[];
extern Unknown003a6410 D_003a6410;
extern Unknown006a1450 D_006a1450[770];
extern Unknown00782180 D_00782180;
extern Unknown008fc8b0 D_008fc8b0;

void FUN_001484c0(int, int, void *);
void *ReadMdlLink(char *, void **, int, int);
void *FUN_0013f650(char *, void **, int, int);
int FUN_00138b80(char *, int, void **, int, int, int, int);
void DrawSetViewRange(void);
void sceVu0CopyVector(Vector4 *, Vector4 *);
void sceVu0CopyMatrix(float (*)[4], float (*)[4]);
int InitVramMng(int, int, int, int);
int fssdCallRpcInt(int, int, int, int);
int fssdsynthSeStreamOn(int, int, int, int, int, int, int, int);
void SetMyPadMode(int);
int FUN_00181ca0(void);
int CdvdAsyncProc(int);
int CdvdRead(char *, int, void **, int, int, int, int);
void InitCdvdRead(void);
void SFX_DeleteAll(int);
void FsSpuMmng_AddMemBlock(int, int, void *);
void *memset(void *, int, unsigned int);

typedef struct Unknown007851c0 Unknown007851c0;

struct Unknown007851c0 /* field names derived */ {
    unsigned char used;
    unsigned char allocated;
    unsigned short pad2;
    char *base;
    char *address;
    int size;
    Unknown007851c0 *previous;
    Unknown007851c0 *next;
    int tag;
};

typedef struct /* field names derived */ {
    char pad0[16];
    unsigned short id;
    char pad18[62];
    void *flags;
    char pad84[8];
    Vector4 *spawn;
    Unknown00132610Entry *entry;
    char pad100[12];
} Unknown00262070Node;

typedef struct /* field names derived */ {
    char pad0[14];
    unsigned short nodeCount;
    unsigned short flagCount;
    char pad18[6];
    Unknown00262070Node *node;
} Unknown00262070Data;

typedef struct /* field names derived */ {
    unsigned char flags[48];
} Unknown00262070Flags;

typedef struct /* field names derived */ {
    Unknown00262070Data *data;
    int pad4;
    char pad8[4];
    unsigned char fadeState;
    signed char fadeFrom;
    signed char fadeTo;
    char pad15[1];
    Unknown00262070Flags nodeFlags[256];
} Unknown00262070;

typedef struct /* field names derived */ {
    unsigned char delay;
    unsigned char interval;
    unsigned char timer;
    unsigned char state;
} Unknown00782200Repeat;

typedef struct /* field names derived */ {
    unsigned char dmaBuffer[256];
    unsigned char data[2];
    unsigned short held;
    char pad260[28];
    unsigned short pressed;
    unsigned short repeated;
    Unknown00782200Repeat repeat[16];
    unsigned short repeatMask;
    char pad358[14];
    unsigned char vibration;
    unsigned char vibrationLevel;
    char pad374[7];
    unsigned char capability;
    char pad382[1];
    unsigned char modeRequest;
    unsigned char mode;
    char pad385[1];
    unsigned char vibrationForced;
    unsigned char enabled;
    char pad388[60];
} Unknown00782200;

typedef struct /* field names derived */ {
    int busy;
    int pad4;
    int pad8;
    int address;
} Unknown00784b90;

typedef struct /* field names derived */ {
    int handle;
    int id;
    short a;
    short b;
    int c;
    int d;
    short e;
    short f;
} Unknown00784cd0;

typedef struct /* field names derived */ {
    int state;
    char pad4[16];
} Unknown007931c0;

typedef struct /* field names derived */ {
    char pad0[12];
    unsigned short record;
} Unknown00257b4c;

typedef struct /* field names derived */ {
    char channel[24][24];
    Unknown00784b90 bank[4];
    unsigned char voice[64][4];
    Unknown00784cd0 stream[5];
    char pad1016[4];
    int pad1020;
    char pad1024[4];
    int pad1028;
    char pad1032[4];
    unsigned short pad1036;
    unsigned short started;
} Unknown00784950;

typedef struct /* field names derived */ {
    void *owner;
    int pad4;
    int pad8;
    int handle;
} Unknown008fa750;

typedef struct /* field names derived */ {
    unsigned char used;
    unsigned char kind;
    unsigned char owner;
    char pad3[77];
} Unknown0096a1c0;

extern Unknown00257b4c *D_00257b4c;
extern int D_00257f4c;
extern int D_00257f5c;
extern int D_00257f60;
extern Unknown00262070 D_00262070[64];
extern Unknown00262070 D_00322470;
extern short D_003254a4[];
extern char D_00425c50[];
extern void *D_006f5c90[4];
extern char D_006f5ca0[4][131072];
extern Unknown00782200 D_00782200[8];
extern void *D_007835b0[];
extern Unknown00784950 D_00784950;
extern Unknown007851c0 D_007851c0[2048];
extern Unknown007931c0 D_007931c0;
extern Unknown008fa750 D_008fa750[150];
extern char D_008fb0b0[6144];
extern Unknown0096a1c0 D_0096a1c0[128];

int FreeMemory(void *);
void *MakeTexListPacket(void *, void *);
void MemFree(void *);
void SetLoadCamReserve(int);
void FECard_Initialize(void);
void SND_SecRemoveMap(void);
void SND_SecLoadMap(int);
void MGFreeModel(void);
void MGLoadModel(void);
void MGFreeTexture(void);
void MGLoadTexture(void);

typedef struct /* field names derived */ {
    unsigned short room;
    unsigned short pad2;
    unsigned short entry;
    unsigned short pad6;
} Unknown00228940;

typedef struct /* field names derived */ {
    int pad0;
    int loaded;
    char pad8[60];
    void *texture;
    char pad72[24];
    void *packet;
} Unknown0013f4a0;

extern int D_00257e9c;
extern Unknown00228940 D_00228940[];
extern void *D_007846e0[16];

float sqrtf(float);
void FUN_0013a380(void);
void FUN_0013a410(void);
void SetFadeMng(int, char *, int, int, void (*)(void), int, int);
void SND_RemoveSound(void);
int ChangeAnimParam(Unknown006a1450 *, int, float);
int AllocateMemory(int, int, char *, char *);
int MemAllocReal(int, char *, char *);
int fssdCallRpcVoid(int, int, int);
int CheckHitMap(Unknown006a1450 *);
void LoadDebugParam(void);
void LoadGameTexture(void);
void InitMyEquip(void);
void ReadMyMdl(void);
int SetSceneLoad(int, int);
void FECard_SetFade(int, int);
void ReadEneParam(void);
void SND_SecRemoveSpirit(int);
void SND_SecLoadPlayer(int);
void SND_Stop(int);
void KnMenuMng_ReLoadMenu(int);

typedef struct /* field names derived */ {
    unsigned char active;
    unsigned char loading;
    short count;
    int kind;
    int id;
} Unknown008fa560;

typedef struct Unknown00775ca0 Unknown00775ca0;

typedef struct /* field names derived */ {
    char pad0[16];
    void *data;
} Unknown0015e2d0;

struct Unknown00775ca0 /* field names derived */ {
    unsigned char used;
    char pad1[1];
    unsigned short id;
    char pad4[4];
    void *owner;
    char pad12[4];
    char name[32];
    char file[48];
};

typedef struct /* field names derived */ {
    void *owner;
    char pad4[6];
    unsigned short kind;
    char pad12[4];
    void *source;
    char pad20[4];
    void *data;
    char pad28[20];
    void *file;
    char pad52[16];
    void *texture;
    char pad72[12];
    void *motion;
    char pad88[4];
    void *shadow;
    char pad96[1568];
} Unknown00625c50;

typedef struct Unknown0013f5c0 Unknown0013f5c0;

struct Unknown0013f5c0 /* field names derived */ {
    char pad0[12];
    int a;
    int b;
    char pad20[4];
    Unknown0013f5c0 *next;
};

typedef struct /* field names derived */ {
    char pad0[34];
    unsigned char group;
    unsigned char index;
    char pad36[12];
} Unknown0013bed0Node;

typedef struct /* field names derived */ {
    char pad0[13];
    unsigned char count;
    char pad14[114];
    Unknown0013bed0Node node[1];
} Unknown0013bed0;

/* derived name */
static inline void Unknown008fa750_Clear(Unknown008fa750 *entry)
{
    if (entry) {
        entry->owner = NULL;
        entry->pad4 = 0;
        entry->handle = -1;
    }
}

extern int D_00257b1c;
extern int D_00257ec0[2];
extern int D_00257ec8[2];
extern int D_00257f28;
extern unsigned char D_00257f38[8];
extern char D_00325ab0[128];
extern char D_00325bb0[];
extern Unknown00625c50 D_00625c50[];
extern Unknown00775ca0 D_00775ca0[512];
extern unsigned char D_00783000[];
extern char D_00783140[];
extern char D_00783540[];
extern char D_00783590[];
extern Unknown008fa560 D_008fa560[][2];

int sceGsSyncV(int);
int sceGsSwapDBuff(void *, int);
int DeleteThread(int);
int TerminateThread(int);
int GetThreadId(void);
int FlushCache(int);
int sceSifInitRpc(int);
int sceSifSetRpcQueue(void *, int);
int sceSifRegisterRpc(void *, int, void *, void *, int, int, void *);
int sceSifRemoveRpc(void *, void *);
int sceSifRemoveRpcQueue(void *);
void sceSifRpcLoop(void *);
int sceFsReset(void);
int sceSifInitIopHeap(void);
int FUN_00114d58(int);
int sceSifLoadFileReset(void);
int scePadPortOpen(int, int, void *);
int sceCdInit(int);
int sceCdMmode(int);
int sceMcInit(void);
int sprintf(char *, char *, ...);
char *strcat(char *, char *);
char *strncpy(char *, char *, int);
char *strrchr(char *, int);
float Math_GetAngleDist(float, float);
float Math_VectorToAngle(float, float);
void KickMdlPacket(void);
void FreeMdlMng(Unknown006a1450 *);
Unknown00775ca0 *GetTexMngByName(void *, char *);
int IopToEeRpcDispatch(int, void *, int);
int GetRiddleFreeState(void);
extern char D_00a01270[];
void FUN_00132600(int);
void DrawVmdModel(Unknown006a1450 *);
void InitLightMat(void);
void FreeAllMyEquip(void);
void ClearMyStruggleStick(Unknown006a1450 *, Unknown006a1450Work *);
void MyFree(void);
void SetMyStay(Unknown006a1450 *, Unknown006a1450Work *, unsigned short);
int GetHitRateLinePolygon(Vector4 *, Vector4 *, Vector4 *, Vector4 *, Vector4 *, float *);
int GetHitLinePolygon(Vector4 *, Vector4 *, Vector4 *, Vector4 *, Vector4 *, float *);
void DssInit(void);
void InitDamageMng(void);
void DrawHmdModel(Unknown006a1450 *, int);
float CheckHitMapLine(Vector4 *, Vector4 *);
void InitHitLine(void);
void RemapHmdData(void *);
int ReadBinderFile(char *, void **, int, int);
void InitEneSave(void);
void InitPointLight(void);
void SetEventFlag(int);
int CheckEventFlag(int);
void InitDramaMng(void);
void KnMsgMng_MsgAllClear(void);
void TmpMenuMng_SetUDBlackDraw(char *, int);
void SetObjFunc(void);
void FUN_0018de30(void);
void FUN_001939c0(int);
void FUN_001a5390(void);
void SND_SecRemovePlayer(void);
void SND_SecLoadSpirit(int, int);
void FUN_001bba90(int, int);
void SfxPostEffect_Initialize(void);
void KnMenuMng_ReMakeMenu(int);

int sceSifCheckStatRpc(void *);
void PadUpdate(void);
void GetAnalogPad(void *, unsigned short *);
void FreeTexList(void *);
void SetTm2Data(void *, int, int);
void DrawSetViewScreenClipMatrix(float (*)[4], float (*)[4], float (*)[4], float, float, float,
                                 float, float, float, float, float, float, float, float);
void ResetVramAddr(void);
char *FUN_00147b40(void);
int fssdCallRpcStruct(int, int, int, int, int, void *);
void GetMapAmbient(Vector4 *);
void fspad_PadSetSmallVibra(int, int, int);
void fspad_PadSetVibra(int, int, unsigned char);
void fspad_PadSetRepeat(int, int, unsigned short, int, int);
void EneDeadProc(Unknown006a1450 *, Unknown006b2e10Work *);
int FUN_00138b50(void);
void FUN_00135340(Vector4 *);
void SetDizzy(int);
int GetDramaFreeFlag(void);
int CheckMyTired(Unknown006a1450 *);
void *GetMovePath(int, int);
int *MakeBloodStain(int *);
int FUN_001a7a20(void);

typedef struct /* field names derived */ {
    char pad0[528];
    short held;
} Unknown001a52b0;

typedef struct /* field names derived */ {
    int level;
    int time;
    int motor;
    int pad12;
    char pad16[16];
} Unknown006f5950;

typedef struct {
    char pad0[384];
} Unknown006f57d0;

extern int D_00782120[2][4];
extern int D_00782140[2][4];
extern Unknown006f5950 D_006f5950[];
extern Unknown006f57d0 D_006f57d0;

typedef struct /* field names derived */ {
    float m[4][4];
} Matrix44;

/* derived name: the write position in a DMA packet, stepped by the size of what was written */
typedef union {
    int *word;
    unsigned long *dword;
    Vector4 *quad;
    Matrix44 *matrix;
} UnknownPacket;

typedef struct Unknown0013bca0 Unknown0013bca0;

struct Unknown0013bca0 /* field names derived */ {
    char *name;
    char *source;
    int pad8;
    char *data;
    char *extra;
    int pad20;
    Unknown0013bca0 *next;
};

typedef struct /* field names derived */ {
    int tag[4];
    int modeTag[4];
    unsigned long mode;
    unsigned long modeRegister;
    int fillTag[4];
    unsigned long fill;
    unsigned long fillRegister;
} Unknown00257eb0Packet;

typedef struct /* field names derived */ {
    unsigned long value;
} Unknown0013e640Tag;

typedef struct /* field names derived */ {
    union {
        float f[4];
        int i[4];
    } coordinate[4];

    Unknown0013e640Tag texture;
    Unknown0013e640Tag clamp;
} Unknown0013e640Quad;

typedef struct /* field names derived */ {
    unsigned char pad0 : 1;
    unsigned char perspective : 1;
    unsigned char pad2 : 6;
    char pad1[143];
    Unknown0013e640Quad quad;
} Unknown0013e640;

typedef struct /* field names derived */ {
    unsigned char used;
    char pad1[3];
    int handle;
    Unknown006a1450 *obj;
    int pad12;
} Unknown007931e0;

typedef struct /* field names derived */ {
    unsigned short count;
    char pad2[14];
    struct Unknown00131560Frame *frame;
} Unknown00131560Header;

typedef struct Unknown00131560Frame /* field names derived */ {
    unsigned short time;
    char pad2[30];
} Unknown00131560Frame;

typedef struct /* field names derived */ {
    float time;
    float previous;
    float start;
    float end;
    float length;
    char pad20[20];
    unsigned char loop;
    char pad41[7];
    Unknown00131560Header *header;
    char pad52[4];
    Unknown00131560Frame *frame;
} Unknown00131560;

typedef struct /* field names derived */ {
    char pad0[16];
    unsigned int attribute;
    char pad20[12];
} Unknown0015cc90Hit;

extern Unknown007931e0 D_007931e0[64];
extern char D_0022b430[];

float atan2f(float, float);
void sceVu0SubVector(Vector4 *, Vector4 *, Vector4 *);
int strcmp(char *, char *);
int strncmp(char *, char *, int);
int toupper(int);
int CheckAnimEndFrame(void *);
void SetHokanFrame(Unknown006a1450 *, float);
void MasterMove(Unknown006a1450 *);
void PlayMi3(Unknown006a1450 *);
int CheckDrawMapByCamParam(int);
void ReadMdlBndFile(char *, int, void *);
void PadSetVib(int, int, float, float, int, int);
void CsMngStabilize(Unknown006a1450 *, int);
void CsMngRtaSetMat(Unknown006a1450 *, void *, int);
void SND_Play3DPoint(int, float, int, int, Vector4 *);
void FUN_001bb9b0(int, int, int);
void FUN_001bb9c0(int, int, int);
float CheckHitMapLineGetNormal(Vector4 *, Vector4 *, Unknown0015cc90Hit *);

typedef struct /* field names derived */ {
    unsigned short id;
    char pad2[46];
    char *part[4];
} Unknown00159750Entry;

typedef struct /* field names derived */ {
    char pad0[4];
    int index;
    char pad8[120];
} Unknown00159750Part;

typedef struct /* field names derived */ {
    char pad0[8];
    unsigned int count;
    int pad12;
    Unknown00159750Entry entry[1];
} Unknown00159750;

typedef struct Unknown00140e50 Unknown00140e50;

struct Unknown00140e50 /* field names derived */ {
    char *name;
    char *data;
    Unknown00140e50 *sibling;
    Unknown00140e50 *child;
    char *extra;
};

typedef struct /* field names derived */ {
    unsigned int pad0 : 6;
    unsigned int tagTransfer : 1;
    unsigned int pad7 : 25;
} Unknown001020f8;

typedef struct {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} sceCdCLOCK;

typedef struct {
    void *data;
    void *addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

extern int D_00257e8c;
extern unsigned char *D_00257ed0[2];
extern char D_0021c900[];
extern char D_0021cb10[];
extern char D_0021da90[];
extern char D_0021f150[];
extern char D_002204f0[];
extern char D_00221380[];
extern char D_00222bd0[];
extern char D_00222ee0[];
extern unsigned char D_00784640[160];
extern sceSifDmaData D_00784940;

float sinf(float);
float cosf(float);
float atanf(float);
void srand(unsigned int);
int rand(void);
void sceVu0ApplyMatrix(Vector4 *, float (*)[4], Vector4 *);
void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
Unknown001020f8 *sceDmaGetChan(int);
void sceDmaSend(Unknown001020f8 *, void *);
int sceCdReadClock(sceCdCLOCK *);
int sceSifSetDma(sceSifDmaData *, int);
int sceSifDmaStat(int);
void SetCamDirLockFlag(int, int);
void SetCamReverb(Unknown00262070Node *);
void SetPadVibFlag(int);
void SetMyLumpOn(void);
void SetMyEquip(Unknown006a1450 *, int, int, int, int);
void FreeDss(Unknown006a1450 *);
void CsMngFreeRtaData(Unknown006a1450 *);
void SetMirror(int, int);
void FUN_001bc6b0(int, Vector4 *);
void FreeMdlData(Unknown00625c50 *, int);
int CheckPadEnable(unsigned char);

#endif
