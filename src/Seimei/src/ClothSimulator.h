/*
 * ClothSimulator.h (header name derived: the image names only ClothSimulator.c)
 *
 * The cloth of the models, by the address of their record in MdlMng: a layer over Rta.c.
 */
#ifndef SEIMEI_CLOTHSIMULATOR_H
#define SEIMEI_CLOTHSIMULATOR_H

#include "util.h"

enum _RTA_MNG__SET_MAT_TYPE_EN {
    _MNG__SET_MAT_TYPE__NOW = 0x41544D00,
    _MNG__SET_MAT_TYPE__INIT = 0x41544D01,
};

int CsMngInitialize(void);
int CsMngInit(void);
int CsMngMakeRtaData(unsigned int mdl_handle);
int CsMngFreeRtaData(unsigned int mdl_handle);
int CsMngUpdate(void);
int CsMngRtaUpdate(unsigned int mdl_handle);
int CsMngRtaSetMat(unsigned int mdl_handle, float (*mat)[4],
                   enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type);
int CsMngStabilize(unsigned int mdl_handle, unsigned int repeat_num);
int CsMngDraw(void);
int CsMngCheckClothJoint(unsigned int mdl_handle, unsigned int obj_id);
void CsMngSetBufType(unsigned int buf_type);

/* Defined in Rta.c. */
struct _RTA_DATA_ST;

struct rta_table_flag_tag {
    unsigned int no_use : 1;
    unsigned int wind_type : 1;
    unsigned int acosf_table : 1;
    unsigned int reserve : 29;
};

struct _RTA_TABLE_ST {
    unsigned int id;
    unsigned short mdl_obj_id;
    unsigned short anm_obj_id;
    struct rta_table_flag_tag table_data_flag;
    unsigned char follow_mdl_or_anm;
    unsigned char proc_id;
    unsigned char dmy1[2];
    float init_rot[4];
    float init_trans[4];
    unsigned int rta_data_offset;
    unsigned int child_offset;
    unsigned int sibling_offset;
    unsigned char dmy[4];
    float init_mat[4][4];
    unsigned char rta_param[128]; /* a struct _RTA_PARAM_ST */
};

struct _RTA_MNG_ST {
    struct _MNG_STATE_ST mng_state;
    unsigned char *pRtaFileBuf[35];
    unsigned char *pRhrFileBuf[35];
    struct _RTA_DATA_ST *pRtaDataBuf[770];
    unsigned char *pRtaBndBuf;
    unsigned int mdl_handle;
    unsigned int buf_id;
    unsigned int dmy[2];
};

int RtaMngInitialize(void);
int RtaMngInit(void);
int RtaMngMakeRtaData(unsigned int data_id, unsigned int rta_id);
int RtaMngDeleteRtaData(unsigned int data_id);
int RtaMngUpdate(void);
int RtaMngRtaUpdate(unsigned int data_id, unsigned int mdl_handle);
int RtaMngRtaSetMat(unsigned int data_id, unsigned int mdl_handle, float (*mat)[4],
                    enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type);
void RtaMngSetstabilizeOnOff(int on_off);
struct _RTA_TABLE_ST *RtaMng_GetRtaParamFromObjectId(unsigned int data_id, unsigned int mdl_handle,
                                                     unsigned int obj_id);
struct _RTA_MNG_ST *RtaMngGetRtaMng(void);

#endif /* SEIMEI_CLOTHSIMULATOR_H */
