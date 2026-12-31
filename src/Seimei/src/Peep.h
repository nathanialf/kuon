/*
 * Peep.h
 *
 * Looking through a hole: the camera is held to a range of angles, and what stands behind the
 * hole acts on being looked at. The image does not name its headers: this one's name is derived
 * from the source's.
 */
#ifndef SEIMEI_PEEP_H
#define SEIMEI_PEEP_H

void SetPeepCamera(int PeepNo);
int StopPeepCamera(void);
int CheckPeepManual(void);
void UpdatePeepCamera(void);
void DrawPeepHole(void);

#endif /* SEIMEI_PEEP_H */
