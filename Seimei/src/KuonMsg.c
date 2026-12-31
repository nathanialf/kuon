#include "KuonMsg.h"
#include "Main.h"
#include "sce/stddef.h"
#include "sce/string.h"

static struct _KUON_MSG_MNG_ST s_KnMsgMng;

static int KnMsgMng_Alloc(void);
static void KnMsgMng_Free(void);
static int KnMsgMng_Delete(void);

















































int KnMsgMng_Initialize(void)
{
    return 1;
}
int KnMsgMng_Init(void)
{








    MngState_Init(&s_KnMsgMng.mng_state);


    if (KnMsgMng_Alloc() != 1)
    {
        KnMsgMng_Delete();

        return 0;
    }



    s_KnMsgMng.mng_state.state = 2;

    return 1;

}












static int KnMsgMng_Alloc(void)
{
    sceVu0FVECTOR pos;





















    KnMsgMng_Free();




    pos[0] = 92.16f;
    pos[1] = 394.24f;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
#ifdef VERSION_JPN
    MsgFileMng_Init(&s_KnMsgMng.msg_file, 15);
#else
    MsgFileMng_Init(&s_KnMsgMng.msg_file, 19);
    MsgMng_Initialize(&s_KnMsgMng.msg_mng_test);
#endif
    MsgMng_Init(&s_KnMsgMng.msg_mng_test, &s_KnMsgMng.msg_file, 10, 100, pos);
#ifdef VERSION_PAL
    switch (GameSt.TextLanguage) {
    case TEXT_FRENCH:
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 1, "msg/french/system_msgF.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 2, "msg/french/item_msgF.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 3, "msg/french/stationed_msgF.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 4, "msg/french/test_msgF.fmg")) return 0;
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 5, "msg/french/map000_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 6, "msg/french/map010_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 7, "msg/french/map020_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 8, "msg/french/map030_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 9, "msg/french/map040_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 10, "msg/french/map050_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 11, "msg/french/map060_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 12, "msg/french/map070_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 13, "msg/french/map080_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 14, "msg/french/map090_msgF.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 15, "msg/french/item_msg2F.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 16, "msg/french/item_msg3F.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 17, "msg/french/item_msg4F.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 18, "msg/french/item_msg5F.fmg");
        break;
    case TEXT_GERMAN:
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 1, "msg/german/system_msgG.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 2, "msg/german/item_msgG.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 3, "msg/german/stationed_msgG.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 4, "msg/german/test_msgG.fmg")) return 0;
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 5, "msg/german/map000_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 6, "msg/german/map010_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 7, "msg/german/map020_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 8, "msg/german/map030_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 9, "msg/german/map040_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 10, "msg/german/map050_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 11, "msg/german/map060_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 12, "msg/german/map070_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 13, "msg/german/map080_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 14, "msg/german/map090_msgG.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 15, "msg/german/item_msg2G.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 16, "msg/german/item_msg3G.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 17, "msg/german/item_msg4G.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 18, "msg/german/item_msg5G.fmg");
        break;
    default:
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 1, "msg/english/system_msg.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 2, "msg/english/item_msg.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 3, "msg/english/stationed_msg.fmg")) return 0;
        if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 4, "msg/english/test_msg.fmg")) return 0;
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 5, "msg/english/map000_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 6, "msg/english/map010_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 7, "msg/english/map020_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 8, "msg/english/map030_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 9, "msg/english/map040_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 10, "msg/english/map050_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 11, "msg/english/map060_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 12, "msg/english/map070_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 13, "msg/english/map080_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 14, "msg/english/map090_msg.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 15, "msg/english/item_msg2.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 16, "msg/english/item_msg3.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 17, "msg/english/item_msg4.fmg");
        MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 18, "msg/english/item_msg5.fmg");
        break;
    }
#elif defined(VERSION_JPN)
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 1, "msg\\system_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 2, "msg\\item_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 3, "msg\\stationed_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 4, "msg\\testmsg.fmg")) return 0;
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 5, "msg\\map000_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 6, "msg\\map010_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 7, "msg\\map020_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 8, "msg\\map030_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 9, "msg\\map040_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 10, "msg\\map050_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 11, "msg\\map060_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 12, "msg\\map070_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 13, "msg\\map080_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 14, "msg\\map090_msg.fmg");
#elif defined(VERSION_KOR)
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 1, "msg/hangle/system_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 2, "msg/hangle/item_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 3, "msg/hangle/stationed_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 4, "msg/hangle/test_msg.fmg")) return 0;
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 5, "msg/hangle/map000_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 6, "msg/hangle/map010_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 7, "msg/hangle/map020_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 8, "msg/hangle/map030_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 9, "msg/hangle/map040_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 10, "msg/hangle/map050_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 11, "msg/hangle/map060_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 12, "msg/hangle/map070_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 13, "msg/hangle/map080_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 14, "msg/hangle/map090_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 15, "msg/hangle/item_msg2.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 16, "msg/hangle/item_msg3.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 17, "msg/hangle/item_msg4.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 18, "msg/hangle/item_msg5.fmg");
#else
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 1, "msg/english/system_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 2, "msg/english/item_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 3, "msg/english/stationed_msg.fmg")) return 0;
    if (!MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 4, "msg/english/test_msg.fmg")) return 0;
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 5, "msg/english/map000_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 6, "msg/english/map010_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 7, "msg/english/map020_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 8, "msg/english/map030_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 9, "msg/english/map040_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 10, "msg/english/map050_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 11, "msg/english/map060_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 12, "msg/english/map070_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 13, "msg/english/map080_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 14, "msg/english/map090_msg.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 15, "msg/english/item_msg2.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 16, "msg/english/item_msg3.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 17, "msg/english/item_msg4.fmg");
    MsgFileMng_ReadMsgFile(&s_KnMsgMng.msg_file, 18, "msg/english/item_msg5.fmg");
#endif


    return 1;

}

/* Derived name: the image has no copy of this function. */
static void KnMsgMng_Free(void)
{
    MsgMng_Delete(&s_KnMsgMng.msg_mng_test);
    MsgFileMng_Delete(&s_KnMsgMng.msg_file);
}

/* Derived name: the image has no copy of this function. */
static int KnMsgMng_Delete(void)
{
    KnMsgMng_Free();

    s_KnMsgMng.mng_state.state = 0;
    return 1;
}




























int KnMsgMng_Update(void)
{



    if (MngState_UpdateExeCheck(&s_KnMsgMng.mng_state) != 1) return 0;
















    if (!GameSt.Pause)
    {
        MsgMng_Update(&s_KnMsgMng.msg_mng_test);
    }

    return 1;

}












int KnMsgMng_Draw(void)
{



    if (MngState_DrawExeCheck(&s_KnMsgMng.mng_state) != 1) return 1;




    MsgMng_Draw(&s_KnMsgMng.msg_mng_test);

    return 1;

}

/* The link removed this function.  The debug information has an array char[256] without an owner, the
   type of KnMsgMng_Alloc's path.  Names, place and the form of the statement are derived; the rest of
   its text is not known. */
void KnMsgMng_ReadMsgFile(void) /* derived name */
{
    char path[256]; /* derived name */

    memset(path, 0, sizeof(path));
}










































int KnMsgMng_SendMsg(int id)
{
    return KnMsgMng_SendMsgExEx(id, 1, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
}
int KnMsgMng_SendMsgEx(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data)
{
    return KnMsgMng_SendMsgExEx(id, priority, user_data, 0, 0, 0, 0.0f, 0.0f, 0.0f);
}
int KnMsgMng_SendMsgEx_SetMdlId_AnimId(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data, int mdl_id, int anim_id)
{
    return KnMsgMng_SendMsgExEx(id, priority, user_data | KUON_MSG__USER_DATA__SET_MDL_ANIM_ID_START_PLAY, mdl_id, anim_id, 0, 0.0f, 0.0f, 0.0f);
}
int KnMsgMng_SendMsgEx_SetArg3(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data, int arg3)
{
    return KnMsgMng_SendMsgExEx(id, priority, user_data | KUON_MSG__USER_DATA__SET_ARG_ID3, 0, 0, arg3, 0.0f, 0.0f, 0.0f);
}
int KnMsgMng_SendMsgExEx(int id, int priority, enum _KUON_MSG__USER_DATA_EN user_data, int gene_id1,
                         int gene_id2, int gene_id3, float gene_fdata1, float gene_fdata2,
                         float gene_fdata3)
{
    struct _MSG_DATA_ST msg_data;


    if (MngState_UpdateExeCheck(&s_KnMsgMng.mng_state) != 1) return 0;






    msg_data.priority = priority;
    msg_data.state = MSG_MNG__MSG_STATE__EXEC_START;
    msg_data.msg_id = id;
    msg_data.proc_id = 0;
    msg_data.user_data = user_data;
    msg_data.msg_data_flag.wait_until_exec_wait = 0;
    msg_data.msg_data_flag.overwrite = 0;
    msg_data.id1 = gene_id1;
    msg_data.id2 = gene_id2;
    msg_data.id3 = gene_id3;
    msg_data.fdata1 = gene_fdata1;
    msg_data.fdata2 = gene_fdata2;
    msg_data.fdata3 = gene_fdata3;
    MsgMng_SendMsg(&s_KnMsgMng.msg_mng_test, msg_data);


    return 1;

}










unsigned short *KnMsgMng_GetMsgStr(int msg_id)
{
    if (MngState_UpdateExeCheck(&s_KnMsgMng.mng_state) != 1)


        return NULL;




    return MsgFileMng_GetMsgStr(&s_KnMsgMng.msg_file, msg_id);
}









int KnMsgMng_GetSelectNum(void)
{
    return s_KnMsgMng.msg_mng_test.befor_select;
}


int KnMsgMng_MsgClear(void)
{
    return MsgMng_MsgClearCounterUp(&s_KnMsgMng.msg_mng_test);
}


int KnMsgMng_MsgAllClear(void)
{
    if (!MsgMng_ClearList(&s_KnMsgMng.msg_mng_test))
    {
        TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, TMP_MENU__UDDRAW_ORDER__OFF);
    }
    return 1;

}


int KnMsgMng_CheckMsgNone(void)
{
    return s_KnMsgMng.msg_mng_test.now_draw_msg.state == MSG_MNG__MSG_STATE__NONE;

}



unsigned short **KnMsgMng_GetMapNameMsg(void)
{
    return (unsigned short **)KnMsgMng_GetMsgStr(110200 + GameSt.sceneNo);
}
