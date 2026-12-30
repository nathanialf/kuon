/*
 * Sec.h: declarations of Sec.c. The image does not name the header; its name is derived from the
 * source file's.
 */
#ifndef SEC_H
#define SEC_H

int SND_SecLoadCommon(void);
int SND_SecLoadPlayer(int id);
int SND_SecLoadMap(int id);
int SND_SecLoadSpirit(int button, int id);
int SND_SecRemovePlayer(void);
int SND_SecRemoveMap(void);
int SND_SecRemoveSpirit(int button);
void ChangeLanguageSound(void);
void RestartMapSe(void);

/* what Main.c, Camera.c and My.c define of what Sec.c uses, until their own headers have it */
typedef struct {
    unsigned int SystemCounter;
    unsigned char ControlMode;
    unsigned char GameMode;
    unsigned char GameModePrev;
    unsigned char DebugMode;
    unsigned char StopMode;
    unsigned char sceneNo;
    unsigned char padport;
    unsigned char ShadowTest;
    unsigned char DepthTest;
    unsigned char ScriptMode;
    unsigned char DizzyTest;
    unsigned char Pause;
    unsigned char EnePause;
    unsigned char EnemyOff;
    unsigned char FadedTest;
    unsigned char PeepMask;
    unsigned char PlayerId;
    unsigned char PadVib;
    unsigned char KeyConfType;
    unsigned char EneSearchOff;
    unsigned char GameLevel;
    unsigned char StartEquip;
    unsigned char PenanceMode;
    unsigned char NineHitNum;
    unsigned char NegaPosi;
    unsigned char LoadStart;
    char Brightness;
    unsigned char GlareId;
    unsigned char MyAllAttack;
    unsigned char DebugMenuOn;
    unsigned char Sugoroku;
    unsigned char TutorialOff;
    float AmbRate;
    unsigned char ClearCount[3];
    unsigned char ExtraClear;
    unsigned char VoiceLanguage;
    unsigned char LastLanguage;
    unsigned char unused[2];
} GAME_STATUS; /* derived name */

extern GAME_STATUS GameSt;

typedef struct {
    unsigned char *lpCamData;
    int nowIndex;
    float frame;
    unsigned char LockDirFlag;
    char LockL3V;
    char LockL3H;
    unsigned char noneUpdate;
    unsigned char eraseMap[256][48];
} CAM_INFO; /* derived name */

typedef struct {
    char cam_name[16];
    unsigned short cam_id;
    unsigned short cam_type;
    unsigned short pos_key_num;
    unsigned short ang_key_num;
    unsigned short fov_key_num;
    unsigned short wall_num;
    float fov;
    float position[4];
    float angle[4];
    unsigned int posData;
    unsigned int angData;
    unsigned int fovData;
    unsigned int wallData;
    unsigned int mapInfo;
    unsigned int charData;
    unsigned char limitAngX;
    unsigned char limitAngY;
    unsigned char bUseAng;
    unsigned char unused1;
    unsigned int ambData;
    unsigned int reverbData;
    unsigned int unused2[3];
} CAM_PATH; /* derived name */

CAM_INFO *GetCamInfo(void);
CAM_PATH *GetCamPathData(CAM_INFO *lpCamInfo, int index);
void SetCamReverb(CAM_PATH *lpCamPath);

void FreeAllMyEquipSound(void);
void ReadAllMyEquipSound(void);

#endif /* SEC_H */
