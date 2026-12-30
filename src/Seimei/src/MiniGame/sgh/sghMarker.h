/*
 * sghMarker.h
 *
 * The markers of the squares a piece can go to. The image does not name its headers: this one's name is
 * derived from the source it declares for (sghMarker.c).
 */
#ifndef SEIMEI_SGHMARKER_H
#define SEIMEI_SGHMARKER_H

void sghMarker_SetTgtPos(unsigned char komaID_, unsigned char tgtID_, unsigned char playerID_);
void sghMarker_SetActPossible(unsigned char mkrID_, unsigned char komaID_, unsigned char dice_,
                              unsigned char playerID_);
int sghMarker_GetTgtPosNum(void);
void sghMarker_MarkerClear(void);

#endif /* SEIMEI_SGHMARKER_H */
