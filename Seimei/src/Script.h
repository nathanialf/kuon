/*
 * Script.h
 *
 * The scene scripts and the event flags. The image does not name its headers: this one's name
 * is derived from the source's.
 */
#ifndef SEIMEI_SCRIPT_H
#define SEIMEI_SCRIPT_H

extern unsigned char GameEventFlag[256];

int InitScript(unsigned char *FileName);
int SetScript(int size, void *lpScrBuf);
void FreeScript(void);
void ScriptProc(void);
int CheckEventFlag(int EventFlag);
void SetEventFlag(int EventFlag);
void ResetEventFlag(int EventFlag);
unsigned char CheckEventFlag8(int EventFlag);
void SetEventFlag8(int EventFlag, unsigned char Flag);
void ClearEventFlag(void);
void SetScriptDirect(unsigned int ScripdId);

#endif /* SEIMEI_SCRIPT_H */
