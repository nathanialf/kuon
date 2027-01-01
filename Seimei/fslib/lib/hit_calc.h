/*
 * hit_calc.h: declarations of hit_calc.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef HIT_CALC_H
#define HIT_CALC_H

float InnerProduct(float *fv1, float *fv2);
void SubVector(float *ans, float *fv1, float *fv2);
void OuterProduct(float *ans, float *fv1, float *fv2);

#endif /* HIT_CALC_H */
