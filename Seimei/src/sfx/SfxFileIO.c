#include "SfxFileIO.h"
#include "Tex.h"
#include "../File.h"
#include "../MdlLink.h"
#include "../Model.h"
#include "Sfx.h"
#include "SfxCommon.h"
#include "SfxFog.h"
#include "sce/stddef.h"
#include "sce/stdio.h"
#include "sce/stdlib.h"
#include "sce/string.h"

#define SFX_MDLDATA_TOP 140 /* derived name */

/* s_SfxBndFile_LoadState */
#define LOADSTATE_NONE 0    /* derived name */
#define LOADSTATE_LOADING 1 /* derived name */
#define LOADSTATE_READ 2    /* derived name */
#define LOADSTATE_FINISH 3  /* derived name */

/* The kinds of file the bind file holds. */
#define FILETYPE_SFX 0          /* derived name */
#define FILETYPE_PTCL 1         /* derived name */
#define FILETYPE_MODEL 2        /* derived name */
#define FILETYPE_MODELTEX 3     /* derived name */
#define FILETYPE_SETTING 4      /* derived name */
#define FILETYPE_TEXTURE 5      /* derived name */
#define FILETYPE_UNKNOWN 0xFFFF /* derived name */

static unsigned short s_SfxBndFile_LoadState = 0;
static char s_szSfxFolderPath[32] = "Sfx/";
static BINDHEAD *s_pBindHead = NULL;
static char *s_pFileData_Sfx = NULL;
static char *s_pFileData_Ptcl = NULL;
static char *s_pFileData_Texture = NULL;
static unsigned short s_num_sfxm = 0;
/* The link removed this variable: its name, its type and that it had an initialiser are .debug's, the
   value is in no image (docs/FINISHING.md, F19). */
static unsigned short s_num_sfxt = 0;

static int _LoadFile_Setting(char *pFileData_);
static void LoadDramaFogSphere(void);
static void LoadInhibitReflect(unsigned char *abDrawMillor);
static void *ReadBindFile(char *szFilename_);

static char *SetSfxFile(char *pData) /* derived name */
{
    RemapBinderFile(pData);

    return pData;
}

static char *SetPtclFile(char *pData) /* derived name */
{
    RemapBinderFile(pData);
    GetBindOffsetByIndex((BINDHEAD *)pData, 0);

    return pData;
}

static void SetModelFile(char *pData, char *pszFilename) /* derived name */
{
    char num[8];
    int index;

    strncpy(num, pszFilename + 4, 3);
    index = SFX_MDLDATA_TOP + (unsigned short)atoi(num);

    MdlData[index].lpBndFile = pData;
    RemapBinderFile(pData);
    SetMdlBndFile(index);
}

static void SetTextureFile(char *pData) /* derived name */
{
    s_pFileData_Texture = pData;
    RemapMdlLink(pData);
    SetTexList(pData, 2);
}





char *SfxFIO_GetSfxDataFile_Data(void)
{
    return (char *)GetBindOffsetByIndex((BINDHEAD *)s_pFileData_Sfx, 0); }
char *SfxFIO_GetPtclDataFile_Data(void) { return (char *)GetBindOffsetByIndex((BINDHEAD *)s_pFileData_Ptcl, 0); }
char *SfxFIO_GetTextureFile_Data(void) { return s_pFileData_Texture; }










unsigned short SfxFIO_GetSfxDataNum(void)
{
    return ((BINDHEAD *)s_pFileData_Sfx)->filenum;
}






unsigned short SfxFIO_GetPtclDataNum(void)
{
    return ((BINDHEAD *)s_pFileData_Ptcl)->filenum;
}






int SfxFIO_StartLoadSfxBindFile(char *szFilename_)
{


    s_pBindHead = ReadBindFile(szFilename_);
    s_SfxBndFile_LoadState = LOADSTATE_LOADING;








    return 1;
}








int SfxFIO_CheckLoadSfxBindFile(void)
{ unsigned int i; unsigned int file_num; BINDOFFSET *pOffset; char *pszFilename;
    unsigned short file_type;
    if (s_SfxBndFile_LoadState == LOADSTATE_FINISH)
    {
        return 1;
    }


    else if (s_SfxBndFile_LoadState == LOADSTATE_READ)
    {
        RemapBinderFile(s_pBindHead);


        file_num = GetBindNum(s_pBindHead);
        pOffset = (BINDOFFSET *)(s_pBindHead + 1);

        for (i = 0; i < file_num; i++, pOffset++)
        {
            pszFilename = (char *)pOffset->nameoffset;

            file_type = FILETYPE_UNKNOWN;
            if (strcmp(pszFilename, "Sfx.bnd") == 0) { file_type = FILETYPE_SFX; }
            else if (strcmp(pszFilename, "Ptcl.bnd") == 0) { file_type = FILETYPE_PTCL; }
            else if (strcmp(pszFilename, "SfxSetting.txt") == 0) { file_type = FILETYPE_SETTING; }
            else if (strcmp(pszFilename, "Static.tex") == 0) { file_type = FILETYPE_TEXTURE; }
            else if (strncmp(pszFilename, "sfxm", 4) == 0) { file_type = FILETYPE_MODEL; }
            else if (strncmp(pszFilename, "sfxt", 4) == 0) { file_type = FILETYPE_MODELTEX; }

            switch (file_type) { case FILETYPE_SFX:
                s_pFileData_Sfx = SetSfxFile((char *)pOffset->dataoffset); break;
            case FILETYPE_PTCL: s_pFileData_Ptcl = SetPtclFile((char *)pOffset->dataoffset); break;
            case FILETYPE_MODEL: SetModelFile((char *)pOffset->dataoffset, pszFilename); s_num_sfxm++; break;
            case FILETYPE_MODELTEX: break;
            case FILETYPE_SETTING: _LoadFile_Setting((char *)pOffset->dataoffset); break;
            case FILETYPE_TEXTURE: SetTextureFile((char *)pOffset->dataoffset); break;
            default: SFXDBG_SET_MSG(0, "Unknown Filetype", 181);
                break; }
        }


        s_SfxBndFile_LoadState = LOADSTATE_FINISH;

        return 1;
    }


    return 0;

}





void SfxFIO_CallBack_FinishLoadSfxBindFile(void)
{
    s_SfxBndFile_LoadState = LOADSTATE_READ;


    SfxFIO_CheckLoadSfxBindFile();
    SFX_Initialize_LoadFinish_CallBack();
}






















































































































static int _LoadFile_Setting(char *pFileData_)
{
    struct SFX_SETTINGS_ST_ setting;
    char *token = strtok(pFileData_, "=\n");



    setting.sprite_far_clip = 25.0f;
    setting.sprite_near_clip = 5.0f;
    setting.sprite_power = 0.3f;
    setting.sprite_LowAlpha_limit = 0.0f;



    while (token != 0)
    {
        if (strncmp(token, "SPRITE_ALPHACTRL_FCLIP", strlen("SPRITE_ALPHACTRL_FCLIP")) == 0)
        {
            token = strtok(0, "=\n");
            setting.sprite_far_clip = atof(token);
        }
        else if (strncmp(token, "SPRITE_ALPHACTRL_NCLIP", strlen("SPRITE_ALPHACTRL_NCLIP")) == 0)
        {
            token = strtok(0, "=\n");
            setting.sprite_near_clip = atof(token);
        }
        else if (strncmp(token, "SPRITE_ALPHACTRL_POWER", strlen("SPRITE_ALPHACTRL_POWER")) == 0)
        {
            token = strtok(0, "=\n");
            setting.sprite_power = atof(token);
        }
        else if (strncmp(token, "SPRITE_LOWALPHA_LIMIT", strlen("SPRITE_LOWALPHA_LIMIT")) == 0)
        {
            token = strtok(0, "=\n");
            setting.sprite_LowAlpha_limit = atof(token);
        }
        else if (strncmp(token, "[DRAMA_FOGSPHERE]", strlen("[DRAMA_FOGSPHERE]")) == 0)
        {
            LoadDramaFogSphere();
        }
        else if (strncmp(token, "[INHIBIT_REFLECT]", strlen("[INHIBIT_REFLECT]")) == 0)
        {
            LoadInhibitReflect(setting.abDrawMillor);
        }
        token = strtok(0, "=\n");
    }


    SFX_SetSettingData(&setting);

    return 1;
}

static void LoadDramaFogSphere(void) /* derived name */
{
    char *token;
    int scene_id;
    int drama_id;
    float alpha;

    while (1)
    {
        token = strtok(0, "\n");
        if (strcmp(token, "\r") == 0)
        {
            break;
        }
        sscanf(token, "%d, %d, %f", &scene_id, &drama_id, &alpha);
        SfxFog_AddDramaSetting(scene_id, drama_id, alpha);
    }
}

static void LoadInhibitReflect(unsigned char *abDrawMillor) /* derived name */
{
    char *token;
    int id;

    memset(abDrawMillor, 1, 1024);

    token = strtok(0, ",=\n");
    while (token != 0)
    {
        if (strcmp(token, "\r") == 0)
        {
            break;
        }
        id = atoi(token);
        abDrawMillor[id] = 0;
        token = strtok(0, ",=\n");
    }
}

static void *ReadBindFile(char *szFilename_) /* derived name */
{
    char path[64];

    sprintf(path, "%s%s", s_szSfxFolderPath, szFilename_);
    if (0 <= FileRead(path, -1, (unsigned char **)&s_pBindHead, 0, -1, FILETYPE_SFX_BND, 16))
    {
        return s_pBindHead;
    }

    return 0;
}
