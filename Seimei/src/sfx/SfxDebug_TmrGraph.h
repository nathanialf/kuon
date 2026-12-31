/*
 * SfxDebug_TmrGraph.h
 *
 * CPU time counters. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxDebug_TmrGraph.c).
 */
#ifndef SEIMEI_SFXDEBUG_TMRGRAPH_H
#define SEIMEI_SFXDEBUG_TMRGRAPH_H

int SfxDebug_TmrGraph_Start(unsigned short id_);
int SfxDebug_TmrGraph_End(unsigned short id_);
void SfxDebug_TmrGraph_Clear(void);

#endif /* SEIMEI_SFXDEBUG_TMRGRAPH_H */
