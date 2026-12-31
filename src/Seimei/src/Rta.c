#include "Rta.h"
#include "rta_util.h"
#include "Binder.h"
#include "Blast.h"
#include "File.h"
#include "KnMenuWind.h"
#include "Main.h"
#include "Memory.h"
#include "Model.h"
#include "fslibvu0.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/stdio.h"

/* Copies a direction and makes it a vector of w 1. */
#define COPY_VECTOR_W1(v0, v1)                                                                     \
    sceVu0CopyVector(v0, v1);                                                                      \
    (v0)[3] = 1.0f /* derived name */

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

static struct _RTA_MNG_ST s_RtaMng;
static int s_stabilize_on = 0;
int g_RtaNoUpdate = 1;

static int RtaMngUpdate_CalcRta(unsigned char *pRtaFileBuf, struct _RTA_TABLE_ST *pRtaTable,
                                struct _RTA_TABLE_ST *pRtaTable_parent,
                                struct _RTA_DATA_ST *pRtaData_root);
static int RtaMngSetMat(unsigned char *pRtaFileBuf, struct _RTA_TABLE_ST *pRtaTable,
                        struct _RTA_TABLE_ST *pRtaTable_parent, struct _RTA_DATA_ST *pRtaData_root,
                        sceVu0FMATRIX mat, enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type);

inline void *RtaMemAlloc(unsigned int size)
{
    return MemAllocReal(size, (char *)__FUNCTION__, "");
}

void RtaMngSetstabilizeOnOff(int on_off)
{
    s_stabilize_on = on_off;
}

struct _RTA_MNG_ST *RtaMngGetRtaMng(void)
{
    return &s_RtaMng;
}

/* Never emitted: expanded in RtaMngInit. */
static void RtaMngReadBnd(void) /* derived name */
{
    if (s_RtaMng.pRtaBndBuf) {
        MEM_FREE(s_RtaMng.pRtaBndBuf);
    }
    if (FileRead("rta\\rta.bnd", -1, &s_RtaMng.pRtaBndBuf, 0, -1, 13, 0) <= 0) {
        s_RtaMng.pRtaBndBuf = NULL;
    }
}

int RtaMngInitialize(void)
{
    int i;

    s_RtaMng.mdl_handle = 0;
    s_RtaMng.buf_id = 0;
    s_RtaMng.pRtaBndBuf = NULL;
    for (i = 0; i < 35; i++) {
        s_RtaMng.pRtaFileBuf[i] = NULL;
        s_RtaMng.pRhrFileBuf[i] = NULL;
    }
    for (i = 769; i >= 0; i--) {
        s_RtaMng.pRtaDataBuf[i] = NULL;
    }

    return 1;
}

int RtaMngInit(void)
{
    unsigned int i;

    MngState_Init(&s_RtaMng.mng_state);
    s_RtaMng.mdl_handle = 0;
    s_RtaMng.buf_id = 0;
    s_RtaMng.pRtaBndBuf = NULL;

    for (i = 0; i < 770; i++) {
        MEM_FREE(s_RtaMng.pRtaDataBuf[i]);
    }

    RtaMngReadBnd();

    MngState_ResetTime(&s_RtaMng.mng_state);

    s_RtaMng.mng_state.state = 2;

    return 1;
}

int RtaMngMakeRtaData(unsigned int data_id, unsigned int rta_id)
{
    unsigned int data_num;
    int i;

    if (data_id >= 770) {
        return 0;
    }
    if (rta_id >= 35) {
        return 0;
    }
    if (s_RtaMng.pRtaFileBuf[rta_id] == NULL) {
        return 0;
    }
    data_num = ((struct _RTA_FILE_HEADER_ST *)s_RtaMng.pRtaFileBuf[rta_id])->obj_num;

    RtaMngDeleteRtaData(data_id);
    if ((s_RtaMng.pRtaDataBuf[data_id] = RtaMemAlloc(data_num * sizeof(struct _RTA_DATA_ST))) ==
        NULL) {
        return 0;
    }

    for (i = 0; i < data_num; i++) {
        s_RtaMng.pRtaDataBuf[data_id][i].rta_id = rta_id;
        sceVu0UnitMatrix(s_RtaMng.pRtaDataBuf[data_id][i].mat);
        fsvu0_CopyVectorF(s_RtaMng.pRtaDataBuf[data_id][i].vec, g_ZeroVec);
        fsvu0_CopyVectorF(s_RtaMng.pRtaDataBuf[data_id][i].air_move_vec, g_ZeroVec);
        fsvu0_CopyVectorF(s_RtaMng.pRtaDataBuf[data_id][i].tmp_fp_pos, g_ZeroVec);
    }

    return 1;
}

int RtaMngDeleteRtaData(unsigned int data_id)
{
    if (data_id >= 770)
        return 0;
    MEM_FREE(s_RtaMng.pRtaDataBuf[data_id]);
    return 1;
}

int RtaMngUpdate(void)
{
    if (MngState_UpdateExeCheck(&s_RtaMng.mng_state) != 1) {
        return 0;
    }
    MngState_ResetTime(&s_RtaMng.mng_state);

    return 1;
}

int RtaMngRtaUpdate(unsigned int data_id, unsigned int mdl_handle)
{
    struct _RTA_FILE_HEADER_ST *pRtaFileHeader;
    struct _RTA_DATA_ST *pRtaData;

    if (MngState_UpdateExeCheck(&s_RtaMng.mng_state) != 1) {
        return 0;
    }
    if (data_id >= 770) {
        return 0;
    }

    MngState_GetStartTime(&s_RtaMng.mng_state);

    s_RtaMng.mdl_handle = mdl_handle;

    pRtaData = s_RtaMng.pRtaDataBuf[data_id];
    if (pRtaData) {
        pRtaFileHeader = (struct _RTA_FILE_HEADER_ST *)s_RtaMng.pRtaFileBuf[pRtaData->rta_id];
        if (pRtaFileHeader) {
            if (pRtaFileHeader->header_data_flag.no_update != 1) {
                RtaMngUpdate_CalcRta((unsigned char *)pRtaFileHeader,
                                     (struct _RTA_TABLE_ST *)(pRtaFileHeader + 1), NULL, pRtaData);
            }
        }
    }

    MngState_GetEndTime(&s_RtaMng.mng_state);

    return 1;
}

int RtaMngRtaSetMat(unsigned int data_id, unsigned int mdl_handle, sceVu0FMATRIX mat,
                    enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type)
{
    struct _RTA_FILE_HEADER_ST *pRtaFileHeader;
    struct _RTA_DATA_ST *pRtaData;

    if (MngState_DrawExeCheck(&s_RtaMng.mng_state) != 1) {
        return 1;
    }
    if (data_id >= 770) {
        return 0;
    }
    s_RtaMng.mdl_handle = mdl_handle;

    pRtaData = s_RtaMng.pRtaDataBuf[data_id];
    if (pRtaData) {
        pRtaFileHeader = (struct _RTA_FILE_HEADER_ST *)s_RtaMng.pRtaFileBuf[pRtaData->rta_id];
        if (pRtaFileHeader) {
            if (pRtaFileHeader->header_data_flag.no_update != 1) {
                RtaMngSetMat((unsigned char *)pRtaFileHeader,
                             (struct _RTA_TABLE_ST *)(pRtaFileHeader + 1), NULL, pRtaData, mat,
                             set_mat_type);
            }
        }
    }

    return 1;
}

/*
 * Never emitted: the four are expanded in RtaMngUpdate_CalcRta, SetMdlObjWMat in RtaMngSetMat too.
 * Open: the locals lpMdlMng and lpBlast add struct _mdlmng and BLAST_MNG to .debug, which lists
 * neither for this file.
 */
static void SetMdlObjWMat(unsigned int mdl_handle, unsigned int object_id, unsigned int buf_id,
                          sceVu0FMATRIX mat) /* derived name */
{
    struct _mdlmng *lpMdlMng = (struct _mdlmng *)mdl_handle;

    if (lpMdlMng == NULL) {
        return;
    }
    switch (buf_id) {
    case 0:
        sceVu0CopyMatrix(lpMdlMng->lpObjMat[object_id], mat);
        break;
    case 1:
        sceVu0CopyMatrix(lpMdlMng->lpShadowMat[object_id], mat);
        break;
    default:
        sceVu0CopyMatrix(lpMdlMng->lpObjMat[object_id], mat);
        break;
    }
}

static float InnerProduct(const float *v0, const float *v1) /* derived name */
{
    return v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
}

static void GetFpPos(float *pos, sceVu0FMATRIX mat, float len) /* derived name */
{
    pos[0] = mat[2][0];
    pos[1] = mat[2][1];
    pos[2] = mat[2][2];
    pos[3] = 1.0f;
    fsvu0_ScaleVector(pos, pos, len);
    fsvu0_AddVector(pos, pos, mat[3]);
}

static void GetWindVec(float *wind_vec, float *pos, int id) /* derived name */
{
    BLAST_MNG *lpBlast;

    wind_vec[0] = 0.0f;
    wind_vec[1] = 0.0f;
    wind_vec[2] = 0.0f;
    wind_vec[3] = 1.01f;
    if (GameSt.GameMode == 2) {
        KnMenuWindMng_GetWindVec(wind_vec, pos, id);
    }
    if (GameSt.GameMode == 0 || GameSt.GameMode == 1) {
        lpBlast = GetFirstBlastDir();
        if (lpBlast) {
            fsvu0_CopyVectorF(wind_vec, lpBlast->Dir);
        }
    }
}

/* The rotation about an axis, by rows. */
#define MAKE_AXIS_ROT_MATRIX(mat, axis, rad) /* derived name */                                    \
    {                                                                                              \
        float _sc[2];                                                                              \
                                                                                                   \
        _sc[1] = cosf(rad);                                                                        \
        _sc[0] = sinf(rad);                                                                        \
        mat[0][0] = _sc[1] + (1.0f - _sc[1]) * (axis[0] * axis[0]);                                \
        mat[0][1] = axis[2] * _sc[0] + (1.0f - _sc[1]) * (axis[0] * axis[1]);                      \
        mat[0][2] = -axis[1] * _sc[0] + (1.0f - _sc[1]) * (axis[0] * axis[2]);                     \
        mat[0][3] = 0.0f;                                                                          \
        mat[1][0] = -axis[2] * _sc[0] + (1.0f - _sc[1]) * (axis[0] * axis[1]);                     \
        mat[1][1] = _sc[1] + (1.0f - _sc[1]) * (axis[1] * axis[1]);                                \
        mat[1][2] = axis[0] * _sc[0] + (1.0f - _sc[1]) * (axis[1] * axis[2]);                      \
        mat[1][3] = 0.0f;                                                                          \
        mat[2][0] = axis[1] * _sc[0] + (1.0f - _sc[1]) * (axis[0] * axis[2]);                      \
        mat[2][1] = -axis[0] * _sc[0] + (1.0f - _sc[1]) * (axis[1] * axis[2]);                     \
        mat[2][2] = _sc[1] + (1.0f - _sc[1]) * (axis[2] * axis[2]);                                \
        mat[2][3] = 0.0f;                                                                          \
        mat[3][0] = 0.0f;                                                                          \
        mat[3][1] = 0.0f;                                                                          \
        mat[3][2] = 0.0f;                                                                          \
        mat[3][3] = 1.0f;                                                                          \
    }

static int RtaMngUpdate_CalcRta(unsigned char *pRtaFileBuf, struct _RTA_TABLE_ST *pRtaTable,
                                struct _RTA_TABLE_ST *pRtaTable_parent,
                                struct _RTA_DATA_ST *pRtaData_root)
{
    struct _RTA_FILE_HEADER_ST *pRtaFileHeader;
    struct _RTA_TABLE_ST *pRtaTable_child;
    struct _RTA_TABLE_ST *pRtaTable_sibling;
    struct _RTA_DATA_ST *pRtaData;
    struct _RTA_TABLE_ST *pRtaTable_A;
    struct _RTA_TABLE_ST *pRtaTable_B;
    sceVu0FMATRIX old_mat;
    unsigned int check_hit;

    if (pRtaFileBuf == NULL) {
        return 0;
    }
    if (pRtaTable == NULL)
        return 0;
    if (pRtaData_root == NULL) {
        return 0;
    }

    pRtaFileHeader = (struct _RTA_FILE_HEADER_ST *)pRtaFileBuf;
    pRtaData = &pRtaData_root[pRtaTable->id];

    sceVu0CopyMatrix(old_mat, pRtaData->mat);

    if (g_RtaNoUpdate == 1) {
        if (!pRtaTable->table_data_flag.no_use) {
            switch (pRtaTable->proc_id) {
            case 3: {
                sceVu0FMATRIX old_mat;
                sceVu0FMATRIX old_fp_mat;
                sceVu0FMATRIX parent_mat;
                sceVu0FMATRIX new_fp_mat;
                sceVu0FMATRIX new_mat;
                sceVu0FVECTOR tmp_vec;
                sceVu0FVECTOR tmp_z_vec;
                float tmp_dist;
                float tmp_dot;

                sceVu0CopyMatrix(old_mat, pRtaData->mat);
                tmp_z_vec[0] = old_mat[2][0];
                tmp_z_vec[1] = old_mat[2][1];
                tmp_z_vec[2] = old_mat[2][2];
                tmp_z_vec[3] = 1.0f;
                fsvu0_ScaleVector(tmp_vec, tmp_z_vec, pRtaTable->rta_param.obj_len);
                sceVu0CopyMatrix(old_fp_mat, old_mat);
                fsvu0_AddVector(old_fp_mat[3], old_fp_mat[3], tmp_vec);
                sceVu0CopyMatrix(new_fp_mat, old_fp_mat);

                if (pRtaTable->follow_mdl_or_anm == 0) {
                    sceVu0CopyMatrix(parent_mat,
                                     *GetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id,
                                                    s_RtaMng.buf_id));
                }
                if (pRtaTable->follow_mdl_or_anm == 1) {
                    if (pRtaTable_parent == NULL) {
                        sceVu0CopyMatrix(parent_mat, pRtaData->mat);
                    } else if (pRtaTable_parent != NULL) {
                        sceVu0CopyMatrix(parent_mat, pRtaData_root[pRtaTable_parent->id].mat);
                        sceVu0CopyVector(tmp_z_vec, pRtaData_root[pRtaTable_parent->id].mat[2]);
                        tmp_z_vec[3] = 1.0f;
                        fsvu0_ScaleVector(tmp_vec, tmp_z_vec, pRtaTable_parent->rta_param.obj_len);
                        fsvu0_AddVector(parent_mat[3], parent_mat[3], tmp_vec);
                    }
                }

                {
                    sceVu0FVECTOR gravity = {0.0f, pRtaTable->rta_param.gravity, 0.0f, 1.0f};
                    sceVu0FVECTOR move_vec = {0.0f, 0.0f, 0.0f, 1.0f};
                    sceVu0FVECTOR air_move_vec;
                    sceVu0FVECTOR wind_vec;
                    sceVu0FVECTOR new_pos;
                    sceVu0FVECTOR new_vec;
                    sceVu0FVECTOR rot_axis;
                    float rad;
                    sceVu0FMATRIX rot;
                    sceVu0FVECTOR tmp_oya_to_new_fp_vec;

                    fsvu0_AddVector(move_vec, move_vec, pRtaData->vec);
                    fsvu0_AddVector(move_vec, move_vec, gravity);

                    GetWindVec(wind_vec, old_mat[3], pRtaFileHeader->rhr_file_id);
                    sceVu0CopyVector(air_move_vec, move_vec);
                    fsvu0_SubVector(air_move_vec, air_move_vec, wind_vec);
                    sceVu0CopyVector(pRtaData->air_move_vec, air_move_vec);

                    tmp_dist = GetDist_(g_ZeroVec, air_move_vec);
                    tmp_dist *= pRtaTable->rta_param.air_decay;
                    fsvu0_Normalize(tmp_vec, air_move_vec);
                    fsvu0_ScaleVector(tmp_vec, tmp_vec, tmp_dist);
                    fsvu0_AddVector(move_vec, move_vec, tmp_vec);

                    sceVu0CopyVector(tmp_vec, pRtaData->mat[1]);
                    tmp_dot = tmp_vec[0] * air_move_vec[0] + tmp_vec[1] * air_move_vec[1] +
                              tmp_vec[2] * air_move_vec[2];
                    tmp_dot *= pRtaTable->rta_param.vertical_air_decay;
                    fsvu0_ScaleVector(tmp_vec, tmp_vec, tmp_dot);

                    fsvu0_AddVector(move_vec, move_vec, tmp_vec);

                    fsvu0_AddVector(new_fp_mat[3], new_fp_mat[3], move_vec);

                    check_hit =
                        RhrCheckHit(&s_RtaMng, pRtaFileHeader->rhr_file_id, new_pos, new_vec,
                                    old_fp_mat[3], move_vec, pRtaTable->rta_param.rebound_k,
                                    s_RtaMng.mdl_handle, pRtaTable->rta_param.rhr_group_id);
                    sceVu0CopyVector(new_fp_mat[3], new_pos);

                    fsvu0_SubVector(tmp_oya_to_new_fp_vec, new_fp_mat[3], parent_mat[3]);
                    fsvu0_Normalize(tmp_oya_to_new_fp_vec, tmp_oya_to_new_fp_vec);
                    COPY_VECTOR_W1(tmp_z_vec, parent_mat[2]);
                    fsvu0_Normalize(tmp_z_vec, tmp_z_vec);
                    tmp_dot = InnerProduct(tmp_z_vec, tmp_oya_to_new_fp_vec);
                    fsvu0_OuterProduct(rot_axis, tmp_z_vec, tmp_oya_to_new_fp_vec);
                    fsvu0_Normalize(rot_axis, rot_axis);
                    if (tmp_dot > -1.0f && tmp_dot < 1.0f)
                        rad = pRtaTable->table_data_flag.wind_type ? Rta_Acosf(tmp_dot)
                                                                   : acosf(tmp_dot);
                    else
                        rad = 0.0f;

                    if (rad > pRtaTable->rta_param.max_rot) {
                        rad = pRtaTable->rta_param.max_rot;
                    }
                    if (rad < -pRtaTable->rta_param.max_rot) {
                        rad = -pRtaTable->rta_param.max_rot;
                    }

                    tmp_dist = GetDist_(g_ZeroVec, rot_axis);
                    if (tmp_dist < 0.99f)
                        sceVu0CopyMatrix(rot, g_UnitMat);
                    else
                        MAKE_AXIS_ROT_MATRIX(rot, rot_axis, rad);

                    sceVu0CopyVector(tmp_vec, parent_mat[3]);
                    fsvu0_MulMatrix(new_mat, rot, parent_mat);
                    sceVu0CopyVector(new_mat[3], tmp_vec);

                    sceVu0CopyMatrix(pRtaData->mat, new_mat);

                    GetFpPos(tmp_z_vec, pRtaData->mat, pRtaTable->rta_param.obj_len);
                    fsvu0_SubVector(tmp_z_vec, tmp_z_vec, old_fp_mat[3]);
                    fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, pRtaTable->rta_param.move_vec_add_rate);

                    tmp_dist = GetDist_(g_ZeroVec, tmp_z_vec);
                    if (tmp_dist > pRtaTable->rta_param.max_vec) {
                        tmp_dist = pRtaTable->rta_param.max_vec;
                    }
                    fsvu0_Normalize(tmp_z_vec, tmp_z_vec);
                    fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, tmp_dist);

                    fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, pRtaTable->rta_param.vec_decay);

                    if (check_hit == 1) {
                        fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, pRtaTable->rta_param.hit_decay);
                    }

                    sceVu0CopyVector(pRtaData->vec, tmp_z_vec);
                }

                pRtaTable_child = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->child_offset);
                pRtaTable_sibling =
                    (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->sibling_offset);
                if (!pRtaTable->table_data_flag.no_use) {
                    if ((unsigned char *)pRtaTable_child != pRtaFileBuf) {
                        RtaMngUpdate_CalcRta(pRtaFileBuf, pRtaTable_child, pRtaTable,
                                             pRtaData_root);
                    }
                }
                if ((unsigned char *)pRtaTable_sibling != pRtaFileBuf) {
                    RtaMngUpdate_CalcRta(pRtaFileBuf, pRtaTable_sibling, pRtaTable_parent,
                                         pRtaData_root);
                }

                if (!pRtaTable->table_data_flag.no_use) {
                    if (pRtaTable->follow_mdl_or_anm != 2) {
                        if (!s_stabilize_on) {
                            SetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id,
                                          s_RtaMng.buf_id, pRtaData->mat);
                        }
                    }
                }
                break;
            }
            case 4: {
                struct _RTA_DATA_ST *pRtaData_A;
                struct _RTA_DATA_ST *pRtaData_B;
                sceVu0FVECTOR tmp_vec;
                float a_b_dist;
                float tmp_f;
                sceVu0FVECTOR tmp_vec_A;
                sceVu0FVECTOR tmp_vec_B;
                float rate;
                float tmp_fb;

                pRtaTable_A =
                    (struct _RTA_TABLE_ST *)(pRtaFileBuf +
                                             pRtaTable->mdl_obj_id * sizeof(struct _RTA_TABLE_ST) +
                                             sizeof(struct _RTA_FILE_HEADER_ST));
                pRtaTable_B =
                    (struct _RTA_TABLE_ST *)(pRtaFileBuf +
                                             pRtaTable->anm_obj_id * sizeof(struct _RTA_TABLE_ST) +
                                             sizeof(struct _RTA_FILE_HEADER_ST));
                pRtaData_A = &pRtaData_root[pRtaTable_A->id];
                pRtaData_B = &pRtaData_root[pRtaTable_B->id];

                GetFpPos(tmp_vec_A, pRtaData_A->mat, pRtaTable_A->rta_param.obj_len);
                GetFpPos(tmp_vec_B, pRtaData_B->mat, pRtaTable_B->rta_param.obj_len);

                fsvu0_SubVector(tmp_vec, tmp_vec_B, tmp_vec_A);
                a_b_dist = GetDist_(g_ZeroVec, tmp_vec);

                rate = 1.0f;

                fsvu0_Normalize(tmp_vec, tmp_vec);
                tmp_f = (1.0f - rate) * (a_b_dist - pRtaTable->rta_param.obj_len);
                tmp_fb = rate * (a_b_dist - pRtaTable->rta_param.obj_len);
                if (a_b_dist < pRtaTable->rta_param.max_length) {
                    if (a_b_dist > pRtaTable->rta_param.min_length)
                        rate = pRtaTable->rta_param.spring_k;
                }
                tmp_f *= rate;
                fsvu0_ScaleVector(tmp_vec_A, tmp_vec, tmp_f);
                tmp_fb *= rate;
                fsvu0_ScaleVector(tmp_vec_B, tmp_vec, -tmp_fb);
                fsvu0_AddVector(pRtaData_A->vec, pRtaData_A->vec, tmp_vec_A);
                fsvu0_AddVector(pRtaData_B->vec, pRtaData_B->vec, tmp_vec_B);

                pRtaTable_child = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->child_offset);
                pRtaTable_sibling =
                    (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->sibling_offset);
                if (!pRtaTable->table_data_flag.no_use) {
                    if ((unsigned char *)pRtaTable_child != pRtaFileBuf) {
                        RtaMngUpdate_CalcRta(pRtaFileBuf, pRtaTable_child, pRtaTable,
                                             pRtaData_root);
                    }
                }
                if ((unsigned char *)pRtaTable_sibling != pRtaFileBuf) {
                    RtaMngUpdate_CalcRta(pRtaFileBuf, pRtaTable_sibling, pRtaTable_parent,
                                         pRtaData_root);
                }

                if (!pRtaTable->table_data_flag.no_use) {
                    if (pRtaTable->follow_mdl_or_anm != 2) {
                        if (!s_stabilize_on)
                            SetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id,
                                          s_RtaMng.buf_id, pRtaData->mat);
                    }
                }
                break;
            }
            case 5: {
                sceVu0FMATRIX old_mat;
                sceVu0FMATRIX old_fp_mat;
                sceVu0FMATRIX parent_mat;
                sceVu0FMATRIX new_fp_mat;
                sceVu0FMATRIX new_mat;
                sceVu0FVECTOR tmp_vec;
                sceVu0FVECTOR tmp_z_vec;
                float tmp_dist;
                float tmp_dot;
                sceVu0FVECTOR move_vec = {0.0f, 0.0f, 0.0f, 1.0f};

                sceVu0CopyMatrix(old_mat, pRtaData->mat);
                COPY_VECTOR_W1(tmp_z_vec, old_mat[2]);
                fsvu0_ScaleVector(tmp_vec, tmp_z_vec, pRtaTable->rta_param.obj_len);
                sceVu0CopyMatrix(old_fp_mat, old_mat);
                fsvu0_AddVector(old_fp_mat[3], old_fp_mat[3], tmp_vec);
                sceVu0CopyMatrix(new_fp_mat, old_fp_mat);

                if (pRtaTable->follow_mdl_or_anm == 1) {
                    if (pRtaTable_parent != NULL) {
                        sceVu0CopyMatrix(parent_mat, pRtaData_root[pRtaTable_parent->id].mat);
                        sceVu0CopyVector(tmp_z_vec, pRtaData_root[pRtaTable_parent->id].mat[2]);
                        tmp_z_vec[3] = 1.0f;
                        fsvu0_ScaleVector(tmp_vec, tmp_z_vec, pRtaTable_parent->rta_param.obj_len);
                        fsvu0_AddVector(parent_mat[3], parent_mat[3], tmp_vec);
                    } else if (pRtaTable_parent == NULL) {
                        sceVu0CopyMatrix(parent_mat, pRtaData->mat);
                    }
                } else if (pRtaTable->follow_mdl_or_anm == 0) {
                    sceVu0CopyMatrix(parent_mat,
                                     *GetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id,
                                                    s_RtaMng.buf_id));
                }

                {
                    sceVu0FVECTOR gravity = {0.0f, pRtaTable->rta_param.gravity, 0.0f, 1.0f};
                    sceVu0FVECTOR air_move_vec;
                    sceVu0FVECTOR wind_vec;
                    sceVu0FVECTOR new_pos;
                    sceVu0FVECTOR new_vec;
                    sceVu0FVECTOR rot_axis;
                    float rad;
                    sceVu0FMATRIX rot;
                    sceVu0FVECTOR tmp_oya_to_new_fp_vec;

                    gravity[0] = 0.0f;
                    gravity[1] = pRtaTable->rta_param.gravity;
                    gravity[2] = 0.0f;
                    gravity[3] = 1.0f;

                    fsvu0_AddVector(tmp_vec, g_ZeroVec, pRtaData->vec);
                    fsvu0_ScaleVector(move_vec, tmp_vec,
                                      1.0f / pRtaTable->rta_param.vec_move_add_rate);
                    fsvu0_AddVector(move_vec, move_vec, gravity);

                    if (pRtaTable->table_data_flag.wind_type) {
                        GetWindVec(tmp_vec, old_mat[3], pRtaFileHeader->rhr_file_id);
                        fsvu0_AddVector(move_vec, move_vec, tmp_vec);
                    } else {
                        GetWindVec(wind_vec, old_mat[3], pRtaFileHeader->rhr_file_id);
                        sceVu0CopyVector(air_move_vec, move_vec);
                        fsvu0_SubVector(air_move_vec, air_move_vec, wind_vec);
                        sceVu0CopyVector(pRtaData->air_move_vec, air_move_vec);

                        tmp_dist = GetDist_(g_ZeroVec, air_move_vec);
                        tmp_dist *= pRtaTable->rta_param.air_decay;
                        fsvu0_Normalize(tmp_vec, air_move_vec);
                        fsvu0_ScaleVector(tmp_vec, tmp_vec, tmp_dist);
                        fsvu0_AddVector(move_vec, move_vec, tmp_vec);

                        sceVu0CopyVector(tmp_vec, pRtaData->mat[1]);
                        tmp_dot = tmp_vec[0] * air_move_vec[0] + tmp_vec[1] * air_move_vec[1] +
                                  tmp_vec[2] * air_move_vec[2];
                        tmp_dot *= pRtaTable->rta_param.vertical_air_decay;
                        fsvu0_ScaleVector(tmp_vec, tmp_vec, tmp_dot);

                        fsvu0_AddVector(move_vec, move_vec, tmp_vec);
                    }

                    fsvu0_AddVector(new_fp_mat[3], new_fp_mat[3], move_vec);
                    fsvu0_CopyVectorF(pRtaData->tmp_fp_pos, new_fp_mat[3]);

                    check_hit =
                        RhrCheckHit(&s_RtaMng, pRtaFileHeader->rhr_file_id, new_pos, new_vec,
                                    old_fp_mat[3], move_vec, pRtaTable->rta_param.rebound_k,
                                    s_RtaMng.mdl_handle, pRtaTable->rta_param.rhr_group_id);
                    sceVu0CopyVector(new_fp_mat[3], new_pos);

                    fsvu0_SubVector(tmp_oya_to_new_fp_vec, new_fp_mat[3], parent_mat[3]);
                    fsvu0_Normalize(tmp_oya_to_new_fp_vec, tmp_oya_to_new_fp_vec);
                    COPY_VECTOR_W1(tmp_z_vec, parent_mat[2]);
                    tmp_dot = InnerProduct(tmp_z_vec, tmp_oya_to_new_fp_vec);
                    fsvu0_OuterProduct(rot_axis, tmp_z_vec, tmp_oya_to_new_fp_vec);
                    fsvu0_Normalize(rot_axis, rot_axis);
                    if (tmp_dot > -1.0f && tmp_dot < 1.0f)
                        rad = pRtaTable->table_data_flag.wind_type ? Rta_Acosf(tmp_dot)
                                                                   : acosf(tmp_dot);
                    else
                        rad = 0.0f;

                    if (rad > pRtaTable->rta_param.max_rot) {
                        rad = pRtaTable->rta_param.max_rot;
                    }
                    if (rad < -pRtaTable->rta_param.max_rot) {
                        rad = -pRtaTable->rta_param.max_rot;
                    }

                    tmp_dist = GetDist_(g_ZeroVec, rot_axis);
                    if (tmp_dist < 0.99f)
                        sceVu0CopyMatrix(rot, g_UnitMat);
                    else
                        MAKE_AXIS_ROT_MATRIX(rot, rot_axis, rad);

                    sceVu0CopyVector(tmp_vec, parent_mat[3]);
                    fsvu0_MulMatrix(new_mat, rot, parent_mat);
                    sceVu0CopyVector(new_mat[3], tmp_vec);

                    sceVu0CopyMatrix(pRtaData->mat, new_mat);

                    GetFpPos(tmp_z_vec, pRtaData->mat, pRtaTable->rta_param.obj_len);
                    fsvu0_SubVector(tmp_z_vec, tmp_z_vec, old_fp_mat[3]);
                    fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, pRtaTable->rta_param.move_vec_add_rate);

                    tmp_dist = GetDist_(g_ZeroVec, tmp_z_vec);
                    if (tmp_dist > pRtaTable->rta_param.max_vec) {
                        tmp_dist = pRtaTable->rta_param.max_vec;
                    }
                    fsvu0_Normalize(tmp_z_vec, tmp_z_vec);
                    fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, tmp_dist);

                    fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, pRtaTable->rta_param.vec_decay);

                    if (check_hit == 1) {
                        fsvu0_ScaleVector(tmp_z_vec, tmp_z_vec, pRtaTable->rta_param.hit_decay);
                    }

                    sceVu0CopyVector(pRtaData->vec, tmp_z_vec);
                }

                pRtaTable_child = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->child_offset);
                pRtaTable_sibling =
                    (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->sibling_offset);
                if (!pRtaTable->table_data_flag.no_use) {
                    if ((unsigned char *)pRtaTable_child != pRtaFileBuf) {
                        RtaMngUpdate_CalcRta(pRtaFileBuf, pRtaTable_child, pRtaTable,
                                             pRtaData_root);
                    }
                }
                if ((unsigned char *)pRtaTable_sibling != pRtaFileBuf) {
                    RtaMngUpdate_CalcRta(pRtaFileBuf, pRtaTable_sibling, pRtaTable_parent,
                                         pRtaData_root);
                }

                if (!pRtaTable->table_data_flag.no_use) {
                    if (pRtaTable->follow_mdl_or_anm != 2) {
                        if (!s_stabilize_on) {
                            SetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id,
                                          s_RtaMng.buf_id, pRtaData->mat);
                        }
                    }
                }
                break;
            }
            }
        }
    }

    return 1;
}

static int RtaMngSetMat(unsigned char *pRtaFileBuf, struct _RTA_TABLE_ST *pRtaTable,
                        struct _RTA_TABLE_ST *pRtaTable_parent, struct _RTA_DATA_ST *pRtaData_root,
                        sceVu0FMATRIX mat, enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type)
{
    struct _RTA_TABLE_ST *pRtaTable_child;
    struct _RTA_TABLE_ST *pRtaTable_sibling;
    struct _RTA_DATA_ST *pRtaData;
    sceVu0FMATRIX old_mat;

    if (pRtaFileBuf == NULL)
        return 0;
    if (pRtaTable == NULL)
        return 0;
    if (pRtaData_root == NULL) {
        return 0;
    }

    pRtaData = &pRtaData_root[pRtaTable->id];

    sceVu0CopyMatrix(old_mat, pRtaData->mat);

    switch (set_mat_type) {
    case RTA_MNG__SET_MAT_TYPE__NOW:
        break;
    case RTA_MNG__SET_MAT_TYPE__INIT: {
        sceVu0FMATRIX tmpMat;

        sceVu0CopyMatrix(pRtaData->mat, pRtaTable->init_mat);

        sceVu0CopyVector(pRtaData->vec, g_ZeroVec);
        sceVu0CopyMatrix(
            tmpMat, *GetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id, s_RtaMng.buf_id));
        fsvu0_MulMatrix(pRtaData->mat, tmpMat, pRtaData->mat);
        break;
    }
    }

    pRtaTable_child = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->child_offset);
    pRtaTable_sibling = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->sibling_offset);
    if ((unsigned char *)pRtaTable_child != pRtaFileBuf) {
        RtaMngSetMat(pRtaFileBuf, pRtaTable_child, pRtaTable, pRtaData_root, mat, set_mat_type);
    }
    if ((unsigned char *)pRtaTable_sibling != pRtaFileBuf) {
        RtaMngSetMat(pRtaFileBuf, pRtaTable_sibling, pRtaTable_parent, pRtaData_root, mat,
                     set_mat_type);
    }

    if (pRtaTable->follow_mdl_or_anm != 2) {
        sceVu0FMATRIX tmpMat;

        switch (set_mat_type) {
        case RTA_MNG__SET_MAT_TYPE__NOW:
            fsvu0_MulMatrix(tmpMat, mat, pRtaData->mat);
            break;
        case RTA_MNG__SET_MAT_TYPE__INIT:
            sceVu0CopyMatrix(tmpMat, pRtaData->mat);
            break;
        }
        if (!s_stabilize_on) {
            SetMdlObjWMat(s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id, s_RtaMng.buf_id, tmpMat);
        }
    }

    return 1;
}

struct _RTA_TABLE_ST *RtaMng_GetRtaParamFromObjectId(unsigned int data_id, unsigned int mdl_handle,
                                                     unsigned int obj_id)
{
    struct _RTA_FILE_HEADER_ST *pRtaFileHeader;
    struct _RTA_DATA_ST *pRtaData;

    if (MngState_DrawExeCheck(&s_RtaMng.mng_state) != 1) {
        return NULL;
    }
    if (data_id >= 770) {
        return NULL;
    }
    s_RtaMng.mdl_handle = mdl_handle;

    pRtaData = s_RtaMng.pRtaDataBuf[data_id];
    if (pRtaData) {
        pRtaFileHeader = (struct _RTA_FILE_HEADER_ST *)s_RtaMng.pRtaFileBuf[pRtaData->rta_id];
        if (pRtaFileHeader) {
            return RtaMng_GetRtaParamFromObjectId_R((unsigned char *)pRtaFileHeader,
                                                    (struct _RTA_TABLE_ST *)(pRtaFileHeader + 1),
                                                    obj_id);
        }
    }

    return NULL;
}

struct _RTA_TABLE_ST *RtaMng_GetRtaParamFromObjectId_R(unsigned char *pRtaFileBuf,
                                                       struct _RTA_TABLE_ST *pRtaTable,
                                                       unsigned int obj_id)
{
    struct _RTA_TABLE_ST *pRtaTable_child;
    struct _RTA_TABLE_ST *pRtaTable_sibling;
    struct _RTA_TABLE_ST *pRtaTable_tmp;

    if (pRtaFileBuf == NULL)
        return NULL;
    if (pRtaTable == NULL) {
        return NULL;
    }

    if (pRtaTable->mdl_obj_id == obj_id) {
        return pRtaTable;
    }

    pRtaTable_child = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->child_offset);
    pRtaTable_sibling = (struct _RTA_TABLE_ST *)(pRtaFileBuf + pRtaTable->sibling_offset);
    if ((unsigned char *)pRtaTable_child != pRtaFileBuf) {
        pRtaTable_tmp = RtaMng_GetRtaParamFromObjectId_R(pRtaFileBuf, pRtaTable_child, obj_id);
        if (pRtaTable_tmp) {
            return pRtaTable_tmp;
        }
    }
    if ((unsigned char *)pRtaTable_sibling != pRtaFileBuf) {
        pRtaTable_tmp = RtaMng_GetRtaParamFromObjectId_R(pRtaFileBuf, pRtaTable_sibling, obj_id);
        if (pRtaTable_tmp) {
            return pRtaTable_tmp;
        }
    }

    return NULL;
}

typedef struct {
    float m[4][4];
} RHR_MATRIX; /* derived name */

/*
 * Never emitted: the three are expanded in RhrCheckHit. .debug lists neither _RHR_PARAM_ST nor
 * RHR_MATRIX, as it would for a parameter or a local of a static function: the parameter block is
 * passed on as the unsigned char * that RhrCheckHit holds, and the locals have the SDK's types.
 */
static void RhrCheckHitGround(float *new_pos, float *old_pos, unsigned int mdl_handle,
                              float rebound_k, int *pHit) /* derived name */
{
    sceVu0FVECTOR pos;
    float pos_y;
    float len;

    sceVu0CopyVector(pos, ((struct _mdlmng *)mdl_handle)->Pos);
    pos_y = pos[1];
    if (old_pos[1] <= pos_y) {
        fsvu0_CopyVectorF(new_pos, old_pos);
    } else {
        len = old_pos[1] - pos_y;
        len *= rebound_k;
        fsvu0_CopyVectorF(new_pos, old_pos);
        new_pos[1] = pos_y - len;
        *pHit = 1;
    }
}

static void RhrCheckHitSphere(float *new_pos, float *old_pos, unsigned char *pRhrParam,
                              unsigned int mdl_handle, unsigned int buf_id, float rebound_k,
                              int *pHit) /* derived name */
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR vec;
    float dist;
    float len;
    float new_dist;

    *(RHR_MATRIX *)mat = *(RHR_MATRIX *)GetMdlObjWMat(
        mdl_handle, ((struct _RHR_PARAM_ST *)pRhrParam)->obj_id, buf_id);
    fsvu0_ApplyMatrix(pos, mat, ((struct _RHR_PARAM_ST *)pRhrParam)->pos);
    fsvu0_SubVector(vec, old_pos, pos);
    dist = GetDist_(g_ZeroVec, vec);
    if (dist < ((struct _RHR_PARAM_ST *)pRhrParam)->radius) {
        len = ((struct _RHR_PARAM_ST *)pRhrParam)->radius;
        len -= dist;
        len *= rebound_k;
        new_dist = dist + ((struct _RHR_PARAM_ST *)pRhrParam)->rebound *
                              (((struct _RHR_PARAM_ST *)pRhrParam)->radius - dist);
        fsvu0_Normalize(vec, vec);
        fsvu0_ScaleVector(vec, vec, new_dist + len);
        fsvu0_AddVector(new_pos, pos, vec);
        *pHit = 1;
    }
}

static int RhrCheckHitParam(float *new_pos, float *old_pos, unsigned char *pRhrParam,
                            unsigned int mdl_handle, unsigned int buf_id,
                            float rebound_k) /* derived name */
{
    int hit = 0;

    switch (((struct _RHR_PARAM_ST *)pRhrParam)->type) {
    case 2:
        RhrCheckHitGround(new_pos, old_pos, mdl_handle, rebound_k, &hit);
        break;
    case 7:
        RhrCheckHitSphere(new_pos, old_pos, pRhrParam, mdl_handle, buf_id, rebound_k, &hit);
        break;
    }
    return hit;
}

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps an
 * array of four ints that no function left owns. The place is one of 174 free lines; the name and
 * the use of the array are derived.
 */
void RhrGetIntPos(float *pos) /* derived name */
{
    int ipos[4];

    sceVu0FTOI0Vector(ipos, pos);
}

unsigned int RhrCheckHit(struct _RTA_MNG_ST *pRtaMng, unsigned int rhr_file_id, float *new_pos,
                         float *new_vec, float *_old_pos, float *_move_vec, float rebound_k,
                         unsigned int mdl_handle, unsigned int check_type_flag)
{
    unsigned int check_hit;
    unsigned int i;
    sceVu0FVECTOR old_pos;
    struct _RHR_FILE_HEADER_ST *pRhrFileHeader;
    unsigned char *pRhrParam;
    unsigned int j;
    int hit;

    pRhrFileHeader = (struct _RHR_FILE_HEADER_ST *)pRtaMng->pRhrFileBuf[rhr_file_id];

    if (pRhrFileHeader == NULL) {
        return 1;
    }

    fsvu0_AddVector(old_pos, _old_pos, _move_vec);
    fsvu0_CopyVectorF(new_pos, old_pos);

    for (i = 0; i < 12; i++) {
        if (check_type_flag & (1 << i))
            if (pRhrFileHeader->param_offset[i].num != 0) {
                pRhrParam =
                    (unsigned char *)pRhrFileHeader + pRhrFileHeader->param_offset[i].offset;
                for (j = 0; j < pRhrFileHeader->param_offset[i].num; j++) {
                    hit = RhrCheckHitParam(new_pos, old_pos, pRhrParam, mdl_handle, s_RtaMng.buf_id,
                                           rebound_k);
                    if (hit == 1)
                        check_hit = 1;
                    fsvu0_CopyVectorF(old_pos, new_pos);
                    pRhrParam += pRhrFileHeader->param_size;
                }
            }
    }

    return check_hit;
}

void Rta_BndReadEndCallBack(void)
{
    int file_num;
    char filename[256];

    for (file_num = 0; file_num < 35; file_num++) {
        sprintf(filename, "rta%04d.rta", file_num);
        s_RtaMng.pRtaFileBuf[file_num] =
            (unsigned char *)GetBindOffsetByName((BINDHEAD *)s_RtaMng.pRtaBndBuf, filename);

        sprintf(filename, "rhr%04d.rhr", file_num);
        s_RtaMng.pRhrFileBuf[file_num] =
            (unsigned char *)GetBindOffsetByName((BINDHEAD *)s_RtaMng.pRtaBndBuf, filename);
    }
}
