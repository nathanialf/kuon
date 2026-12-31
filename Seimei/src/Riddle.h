/*
 * Riddle.h
 *
 * The three riddles: the discs of the compass, the wooden boards of the Buddhist altar and the
 * boxes of the household shrine. The image does not name its headers: this one's name is derived
 * from the source's.
 */
#ifndef SEIMEI_RIDDLE_H
#define SEIMEI_RIDDLE_H

void SetRiddleMode(int RiddleNo);
void SetRiddleData(void);
void CheckRiddleFree(void);
void CheckFreeRiddleData(void);
int GetRiddleFreeState(void);
int GetRiddleResult(void);
void PlayRiddle(void);
int CheckRiddleMode(void);

#endif /* SEIMEI_RIDDLE_H */
