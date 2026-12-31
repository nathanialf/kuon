/*
 * Rta.h (header name derived: the image names only Rta.c)
 *
 * The swinging parts of a model (hair, cloth, chains): the RTA files, their run time records and
 * the RHR hit files.
 */
#ifndef SEIMEI_RTA_H
#define SEIMEI_RTA_H

#include "sce/libvu0.h"
#include "util.h"

struct _RTA_DATA_ST {
    unsigned int rta_id;
    unsigned char reserve1[60];
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR air_move_vec;
    sceVu0FVECTOR tmp_fp_pos;
    unsigned char reserve4[16];
    sceVu0FMATRIX tmp_mat;
    sceVu0FVECTOR pulled_by_parent_vec;
    sceVu0FVECTOR pulled_by_child_vec;
    unsigned char reserve3[224];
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

struct rta_table_flag_tag {
    unsigned int no_use : 1;
    unsigned int wind_type : 1;
    unsigned int acosf_table : 1;
    unsigned int reserve : 29;
};

struct _RTA_PARAM_ST {
    unsigned int id;
    float max_length;
    float min_length;
    float spring_k;
    float obj_len;
    float move_vec_add_rate;
    float vec_decay;
    float gravity;
    float max_rot;
    float max_vec;
    float air_decay;
    float vertical_air_decay;
    float rebound_k;
    unsigned int rhr_group_id;
    float hit_decay;
    float vec_move_add_rate;
    unsigned char proc_param[64];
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
    sceVu0FMATRIX init_mat;
    struct _RTA_PARAM_ST rta_param;
};

struct file_header_flag_tag {
    unsigned int no_update : 1;
    unsigned int reserve : 31;
};

struct _RTA_FILE_HEADER_ST {
    unsigned long magic_code;
    unsigned long file_size;
    unsigned short version_id;
    unsigned short rhr_file_id;
    unsigned int obj_num;
    unsigned int data_offset;
    struct file_header_flag_tag header_data_flag;
};

struct rhr_param_offset_tag {
    unsigned int offset;
    unsigned int num;
};

struct _RHR_FILE_HEADER_ST {
    unsigned long magic_code;
    unsigned long file_size;
    unsigned int version_id;
    unsigned int param_num;
    unsigned int param_size;
    unsigned char dmy[4];
    struct rhr_param_offset_tag param_offset[12];
};

/* The shapes of an RHR file. */
struct _RHR_PARAM_ST { /* derived name, and those of its members */
    unsigned int type;
    unsigned int obj_id;
    unsigned int dmy[2];
    float pos[4];
    unsigned char dmy2[16];
    float radius;
    float rebound;
};

enum _RTA_MNG__SET_MAT_TYPE_EN { RTA_MNG__SET_MAT_TYPE__NOW, RTA_MNG__SET_MAT_TYPE__INIT };

extern int g_RtaNoUpdate;

void RtaMngSetstabilizeOnOff(int on_off);
struct _RTA_MNG_ST *RtaMngGetRtaMng(void);
#ifndef VERSION_JPN
int RtaMngInitialize(void);
#endif
int RtaMngInit(void);
int RtaMngMakeRtaData(unsigned int data_id, unsigned int rta_id);
int RtaMngDeleteRtaData(unsigned int data_id);
int RtaMngUpdate(void);
int RtaMngRtaUpdate(unsigned int data_id, unsigned int mdl_handle);
int RtaMngRtaSetMat(unsigned int data_id, unsigned int mdl_handle, sceVu0FMATRIX mat,
                    enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type);
struct _RTA_TABLE_ST *RtaMng_GetRtaParamFromObjectId(unsigned int data_id, unsigned int mdl_handle,
                                                     unsigned int obj_id);
struct _RTA_TABLE_ST *RtaMng_GetRtaParamFromObjectId_R(unsigned char *pRtaFileBuf,
                                                       struct _RTA_TABLE_ST *pRtaTable,
                                                       unsigned int obj_id);
unsigned int RhrCheckHit(struct _RTA_MNG_ST *pRtaMng, unsigned int rhr_file_id, float *new_pos,
                         float *new_vec, float *_old_pos, float *_move_vec, float rebound_k,
                         unsigned int mdl_handle, unsigned int check_type_flag);
void Rta_BndReadEndCallBack(void);

#endif /* SEIMEI_RTA_H */
