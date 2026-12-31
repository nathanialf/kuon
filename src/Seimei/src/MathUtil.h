/*
 * MathUtil.h (header name derived: the image names only MathUtil.c)
 *
 * Distances, angles and stepping toward a target.
 */
#pragma once

float Math_GetPosToAngle(float *pos1, float *pos2);
unsigned int Math_GotoVector2(float *now, float *end, float per, float min, float max);
unsigned int Math_GotoVector(float *now, float *end, float add);
unsigned int Math_GotoVectorXZ(float *now, float *end, float add);
float Math_GetAngleDist(float ang1, float ang2);
float Math_GetAngle360(float ang);
float Math_GetDistXZ(float *v1, float *v2);
float Math_GetDist2(float *v1, float *v2);
float Math_GetDist(float *v1, float *v2);
float Math_GotoAngle(float FromAngle, float ToAngle, float Rate);
void Math_VectorToAngleXY(float *Ang, float *Vec);
float Math_VectorToAngle(float xx, float zz);
