/*
 * VagStm.h (header name derived: the image names only VagStm.c)
 */
#pragma once

int SetVagStmFade(unsigned char track, unsigned char type, int timer);
int PlayVoiceVagStm(int id);
void StopVagStm(unsigned char track);
void SetVagMasterVolume(unsigned char Type, unsigned short Vol);
unsigned short GetVagMasterVolume(unsigned char Type);
