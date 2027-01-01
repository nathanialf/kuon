/*
 * ClothSimulator.h (header name derived: the image names only ClothSimulator.c)
 *
 * The cloth of the models, by the address of their record in MdlMng: a layer over Rta.c.
 */
#ifndef SEIMEI_CLOTHSIMULATOR_H
#define SEIMEI_CLOTHSIMULATOR_H

#include "Rta.h"

int CsMngInitialize(void);
int CsMngInit(void);
int CsMngMakeRtaData(unsigned int mdl_handle);
int CsMngFreeRtaData(unsigned int mdl_handle);
int CsMngUpdate(void);
int CsMngRtaUpdate(unsigned int mdl_handle);
int CsMngRtaSetMat(unsigned int mdl_handle, sceVu0FMATRIX mat,
                   enum _RTA_MNG__SET_MAT_TYPE_EN set_mat_type);
int CsMngStabilize(unsigned int mdl_handle, unsigned int repeat_num);
int CsMngDraw(void);
int CsMngCheckClothJoint(unsigned int mdl_handle, unsigned int obj_id);
void CsMngSetBufType(unsigned int buf_type);

#endif /* SEIMEI_CLOTHSIMULATOR_H */
