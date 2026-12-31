/*
 * rta_util.h
 *
 * The arc cosine from a table, and the matrix of an object of a model. The image does not name
 * its headers: this one's name is derived from the source's.
 */
#ifndef SEIMEI_RTA_UTIL_H
#define SEIMEI_RTA_UTIL_H

float Rta_Acosf(float _arg);
float (*GetMdlObjWMat(unsigned int mdl_handle, unsigned int object_id, unsigned int buf_id))[4][4];

#endif /* SEIMEI_RTA_UTIL_H */
