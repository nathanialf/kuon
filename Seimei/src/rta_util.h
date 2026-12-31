/*
 * rta_util.h
 *
 * The arc cosine from a table, and the matrix of an object of a model. The image does not name
 * its headers: this one's name is derived from the source's.
 */
#ifndef SEIMEI_RTA_UTIL_H
#define SEIMEI_RTA_UTIL_H

#include "sce/libvu0.h"

float Rta_Acosf(float _arg);
#ifndef VERSION_JPN
sceVu0FMATRIX *GetMdlObjWMat(unsigned int mdl_handle, unsigned int object_id, unsigned int buf_id);
#endif

#endif /* SEIMEI_RTA_UTIL_H */
