#include "ClothSimulator.h"
#include "Main.h"
#include "Model.h"

/* The number of a model's record in MdlMng.  Derived name. */
#define GetDataId(mdl_handle) (((mdl_handle) - (unsigned int)MdlMng) / sizeof(struct _mdlmng))

/* Never emitted: expanded in CsMngRtaUpdate.  Derived name. */
static int CheckClothStop(void)
{
    if (GameSt.GameMode == GAME_MODE_MINIGAME) {
        return 1;
    }
    return 0;
}

























int CsMngInitialize(void)
{
#ifdef VERSION_JPN
    return 1;
#else
    return RtaMngInitialize();
#endif
}
int CsMngInit(void)
{
    struct _mdlmng *lpMdlMng;
    if (RtaMngInit() != 1) { return 0; }




















    for (lpMdlMng = MdlMng; lpMdlMng != &MdlMng[MDLMNG_MAX]; lpMdlMng++) {

        int cloth_id = GetClothDataId(lpMdlMng);
        if (cloth_id >= 0)
            CsMngMakeRtaData((unsigned int)lpMdlMng);
    }



    return 1;
}











int CsMngMakeRtaData(unsigned int mdl_handle)
{
    unsigned int data_id;


    if (!mdl_handle) { return 0; }
    data_id = GetDataId(mdl_handle);


    if (GetClothDataId((struct _mdlmng *)mdl_handle) > 0) {
        return RtaMngMakeRtaData(data_id, GetClothDataId((struct _mdlmng *)mdl_handle));
    }

    return 0;
}









int CsMngFreeRtaData(unsigned int mdl_handle)
{



    if (!mdl_handle) { return 0; }


    RtaMngDeleteRtaData(GetDataId(mdl_handle));

    return 0;
}





























int CsMngUpdate(void)
{


    return RtaMngUpdate() == 1;




}










int CsMngRtaUpdate(unsigned int mdl_handle)
{






    if (CheckClothStop()) { return 0; }



    return RtaMngRtaUpdate(GetDataId(mdl_handle), mdl_handle) == 1;





















}











int CsMngRtaSetMat(unsigned int mdl_handle, sceVu0FMATRIX mat,
                   enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type)
{








    return RtaMngRtaSetMat(GetDataId(mdl_handle), mdl_handle, mat, set_mat_type) == 1;




}











int CsMngStabilize(unsigned int mdl_handle, unsigned int repeat_num)
{





    unsigned int data_id = GetDataId(mdl_handle);
    unsigned int i;



    RtaMngSetstabilizeOnOff(1);
    for (i = 0; i < repeat_num; i++) {

        if (i == repeat_num - 1) { RtaMngSetstabilizeOnOff(0); }
        if (RtaMngRtaUpdate(data_id, mdl_handle) != 1) return 0;
    }
    RtaMngSetstabilizeOnOff(0);






    return 1;
}





















int CsMngDraw(void)
{
    return 1;
}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. The debug
 * information of the file has struct _RTA_MNG_ST, which no function left in it declares anything of,
 * and 67 lines are free here. The compiler lists no type that is not used, so it had a use; the form
 * of that statement is derived, from what CsMngSetBufType sets, and so is the name.
 */
unsigned int CsMngGetBufType(void) /* derived name */
{
    struct _RTA_MNG_ST *pRtaMng = RtaMngGetRtaMng();

    return pRtaMng->buf_id;
}





















































int CsMngCheckClothJoint(unsigned int mdl_handle, unsigned int obj_id)
{
    struct _RTA_TABLE_ST *pRtaTable;




    pRtaTable = RtaMng_GetRtaParamFromObjectId(GetDataId(mdl_handle), mdl_handle, obj_id);
    if (!pRtaTable) return 0;
    if (pRtaTable->follow_mdl_or_anm == 0) return 1;
    else if (pRtaTable->follow_mdl_or_anm == 1) return 2;



    return 0;
}










void CsMngSetBufType(unsigned int buf_type)
{
    RtaMngGetRtaMng()->buf_id = buf_type;
}
